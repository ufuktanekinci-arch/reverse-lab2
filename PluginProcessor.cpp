#include "PluginProcessor.h"
#include "PluginEditor.h"

ReverseLabAudioProcessor::ReverseLabAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor (BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
        .withInput ("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
#endif
    )
#endif
{
}

ReverseLabAudioProcessor::~ReverseLabAudioProcessor() {}

const juce::String ReverseLabAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool ReverseLabAudioProcessor::acceptsMidi() const { return false; }
bool ReverseLabAudioProcessor::producesMidi() const { return false; }
bool ReverseLabAudioProcessor::isMidiEffect() const { return false; }

double ReverseLabAudioProcessor::getTailLengthSeconds() const
{
    return 2.0;
}

int ReverseLabAudioProcessor::getNumPrograms() { return 1; }
int ReverseLabAudioProcessor::getCurrentProgram() { return 0; }
void ReverseLabAudioProcessor::setCurrentProgram(int) {}
const juce::String ReverseLabAudioProcessor::getProgramName(int) { return {}; }
void ReverseLabAudioProcessor::changeProgramName(int, const juce::String&) {}

void ReverseLabAudioProcessor::prepareToPlay(double, int) {}
void ReverseLabAudioProcessor::releaseResources() {}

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

    // Erste Testverarbeitung: unverändertes Audiosignal.
}

bool ReverseLabAudioProcessor::hasEditor() const { return true; }

juce::AudioProcessorEditor* ReverseLabAudioProcessor::createEditor()
{
    return new ReverseLabAudioProcessorEditor(*this);
}

void ReverseLabAudioProcessor::getStateInformation(juce::MemoryBlock&) {}
void ReverseLabAudioProcessor::setStateInformation(const void*, int) {}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ReverseLabAudioProcessor();
}
