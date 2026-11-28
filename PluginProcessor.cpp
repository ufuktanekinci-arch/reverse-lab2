
#include "PluginProcessor.h"
#include "PluginEditor.h"

ReverseLabAudioProcessor::ReverseLabAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
    ),
    parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
#else
    : parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
#endif
{
}

juce::AudioProcessorValueTreeState::ParameterLayout
ReverseLabAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterChoice>(
        "MODE", "Mode",
        juce::StringArray{
            "Reverse Swell",
            "Phone",
            "Chorus",
            "Tremolo 1/8",
            "Tremolo 1/16",
            "Tremolo 1/36"
        }, 0));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "INTENSITY", "Intensity",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f),
        0.65f));

    return layout;
}

void ReverseLabAudioProcessor::prepareToPlay(double sampleRate, int)
{
    currentSampleRate = sampleRate;

    {
        const juce::ScopedLock lock(captureLock);
        captureBuffer.setSize(2, juce::jmax(1, (int) (sampleRate * 2.0)));
        captureBuffer.clear();
        captureWritePosition = 0;
        captureSamplesWritten = 0;
    }

    delayBuffer.setSize(2, juce::jmax(1, (int)(sampleRate * 0.25)));
    delayBuffer.clear();

    delayPosition = 0;
    lfoPhase = 0.0;

    reverb.reset();

    juce::Reverb::Parameters rp;
    rp.roomSize = 0.9f;
    rp.damping = 0.35f;
    rp.wetLevel = 0.8f;
    rp.dryLevel = 0.0f;
    rp.width = 1.0f;
    rp.freezeMode = 0.0f;

    reverb.setParameters(rp);
}

void ReverseLabAudioProcessor::releaseResources()
{
    delayBuffer.setSize(0, 0);
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool ReverseLabAudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == layouts.getMainOutputChannelSet();
}
#endif

void ReverseLabAudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused(midiMessages);

    const int channels = juce::jmin(buffer.getNumChannels(), 2);
    const int samples = buffer.getNumSamples();

    // Keep a rolling two-second copy of the incoming vocal signal.
    {
        const juce::ScopedLock lock(captureLock);
        const int capacity = captureBuffer.getNumSamples();
        if (capacity > 0)
        {
            for (int i = 0; i < samples; ++i)
            {
                const float left = buffer.getSample(0, i);
                const float right = buffer.getNumChannels() > 1
                    ? buffer.getSample(1, i) : left;
                captureBuffer.setSample(0, captureWritePosition, left);
                captureBuffer.setSample(1, captureWritePosition, right);
                captureWritePosition = (captureWritePosition + 1) % capacity;
                captureSamplesWritten = juce::jmin(capacity, captureSamplesWritten + 1);
            }
        }
    }

    const int mode = (int)parameters.getRawParameterValue("MODE")->load();
    const float intensity =
        parameters.getRawParameterValue("INTENSITY")->load();

    double bpm = 120.0;

    if (auto* playHead = getPlayHead())
    {
        if (auto position = playHead->getPosition())
        {
            if (auto hostBpm = position->getBpm())
                bpm = *hostBpm;
        }
    }

    float tremoloRate = 0.0f;

    if (mode == 3) tremoloRate = (float)(bpm / 60.0 * 2.0);
    if (mode == 4) tremoloRate = (float)(bpm / 60.0 * 4.0);
    if (mode == 5) tremoloRate = (float)(bpm / 60.0 * 9.0);

    const float phoneLow = 300.0f;
    const float phoneHigh = 3000.0f;

    const float lowAlpha =
        1.0f - std::exp(-2.0f * juce::MathConstants<float>::pi
        * phoneHigh / (float)currentSampleRate);

    const float highAlpha =
        1.0f - std::exp(-2.0f * juce::MathConstants<float>::pi
        * phoneLow / (float)currentSampleRate);

    const int delayLength = delayBuffer.getNumSamples();

    for (int i = 0; i < samples; ++i)
    {
        float lfo = 1.0f;

        if (tremoloRate > 0.0f)
        {
            lfo = 1.0f - intensity * 0.85f
                * (0.5f + 0.5f * std::sin((float)lfoPhase));

            lfoPhase += juce::MathConstants<double>::twoPi
                * tremoloRate / currentSampleRate;

            if (lfoPhase >= juce::MathConstants<double>::twoPi)
                lfoPhase -= juce::MathConstants<double>::twoPi;
        }

        for (int ch = 0; ch < channels; ++ch)
        {
            float input = buffer.getSample(ch, i);
            float output = input;

            if (mode == 0)
            {
                // Reverse-style swell prototype, not yet true rendered reverse audio.
                const float delayed = delayBuffer.getSample(ch, delayPosition);
                output = input * (1.0f - intensity * 0.35f)
                    + delayed * intensity * 0.65f;
            }
            else if (mode == 1)
            {
                // Telephone-style band limitation.
                lowState[ch] += lowAlpha * (input - lowState[ch]);
                highState[ch] += highAlpha * (input - highState[ch]);

                const float band = lowState[ch] - highState[ch];
                output = input * (1.0f - intensity)
                    + band * intensity * 2.0f;
            }
            else if (mode == 2)
            {
                // Simple modulated delay chorus.
                const float modulation =
                    0.5f + 0.5f * std::sin((float)lfoPhase);

                const int delaySamples = juce::jlimit(
                    1, delayLength - 1,
                    (int)(currentSampleRate
                    * (0.012f + modulation * 0.018f)));

                int readPosition = delayPosition - delaySamples;

                while (readPosition < 0)
                    readPosition += delayLength;

                const float delayed =
                    delayBuffer.getSample(ch, readPosition);

                output = input * (1.0f - intensity * 0.5f)
                    + delayed * intensity * 0.5f;
            }
            else if (mode >= 3)
            {
                output = input * lfo;
            }

            delayBuffer.setSample(ch, delayPosition, input);
            buffer.setSample(ch, i, output);
        }

        delayPosition++;

        if (delayPosition >= delayLength)
            delayPosition = 0;

        if (mode == 2)
        {
            lfoPhase += juce::MathConstants<double>::twoPi
                * 0.8 / currentSampleRate;

            if (lfoPhase >= juce::MathConstants<double>::twoPi)
                lfoPhase -= juce::MathConstants<double>::twoPi;
        }
    }

    // Add reverb to the Reverse Swell mode.
    if (mode == 0 && channels >= 2 && intensity > 0.001f)
    {
        juce::AudioBuffer<float> dry;
        dry.makeCopyOf(buffer);

        reverb.processStereo(
            buffer.getWritePointer(0),
            buffer.getWritePointer(1),
            samples);

        for (int ch = 0; ch < 2; ++ch)
        {
            for (int i = 0; i < samples; ++i)
            {
                const float drySample = dry.getSample(ch, i);
                const float wetSample = buffer.getSample(ch, i);

                buffer.setSample(ch, i,
                    drySample * (1.0f - intensity * 0.65f)
                    + wetSample * intensity * 0.65f);
            }
        }
    }

    for (int ch = channels; ch < buffer.getNumChannels(); ++ch)
        buffer.clear(ch, 0, samples);
}


bool ReverseLabAudioProcessor::renderCapturedAudioToFile(juce::File& outputFile)
{
    juce::AudioBuffer<float> rendered;
    int numSamples = 0;

    {
        const juce::ScopedLock lock(captureLock);
        numSamples = captureSamplesWritten;
        if (numSamples < (int) (currentSampleRate * 0.20))
            return false;

        rendered.setSize(2, numSamples);
        const int capacity = captureBuffer.getNumSamples();
        const int start = (captureWritePosition - numSamples + capacity) % capacity;

        for (int i = 0; i < numSamples; ++i)
        {
            const int sourceIndex = (start + i) % capacity;
            rendered.setSample(0, i, captureBuffer.getSample(0, sourceIndex));
            rendered.setSample(1, i, captureBuffer.getSample(1, sourceIndex));
        }
    }

    // Reverse the captured phrase, add reverb, then reverse it back.
    for (int channel = 0; channel < 2; ++channel)
        rendered.reverse(channel, 0, numSamples);

    juce::Reverb reverseReverb;
    juce::Reverb::Parameters reverbParameters;
    const float intensity = parameters.getRawParameterValue("INTENSITY")->load();
    reverbParameters.roomSize = 0.88f;
    reverbParameters.damping = 0.22f;
    reverbParameters.wetLevel = 0.9f;
    reverbParameters.dryLevel = 0.12f;
    reverbParameters.width = 1.0f;
    reverbParameters.freezeMode = 0.0f;
    reverseReverb.setParameters(reverbParameters);

    reverseReverb.processStereo(
        rendered.getWritePointer(0),
        rendered.getWritePointer(1),
        numSamples);

    for (int channel = 0; channel < 2; ++channel)
    {
        rendered.reverse(channel, 0, numSamples);
        for (int i = 0; i < numSamples; ++i)
            rendered.setSample(channel, i,
                rendered.getSample(channel, i) * (0.35f + intensity * 0.65f));
    }

    outputFile = juce::File::getSpecialLocation(juce::File::tempDirectory)
        .getChildFile("ReverseLab_" + juce::Uuid().toString() + ".wav");

    juce::WavAudioFormat wavFormat;
    auto outputStream = outputFile.createOutputStream();
    if (outputStream == nullptr)
        return false;

    std::unique_ptr<juce::AudioFormatWriter> writer(
        wavFormat.createWriterFor(outputStream.get(), currentSampleRate,
                                  2, 24, {}, 0));
    if (writer == nullptr)
        return false;

    outputStream.release();
    return writer->writeFromAudioSampleBuffer(rendered, 0, numSamples);
}

juce::AudioProcessorEditor* ReverseLabAudioProcessor::createEditor()
{
    return new ReverseLabAudioProcessorEditor(*this);
}

void ReverseLabAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void ReverseLabAudioProcessor::setStateInformation(
    const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(
        getXmlFromBinary(data, sizeInBytes));

    if (xml != nullptr)
    {
        if (xml->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xml));
    }
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ReverseLabAudioProcessor();
}
