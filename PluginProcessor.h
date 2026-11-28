#pragma once
#include <JuceHeader.h>

class ReverseLabAudioProcessor : public juce::AudioProcessor
{
public:
    ReverseLabAudioProcessor();
    ~ReverseLabAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
#endif

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "ReverseLab"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }

    double getTailLengthSeconds() const override { return 3.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock&) override;
    void setStateInformation(const void*, int) override;

    juce::AudioProcessorValueTreeState parameters;

    // Captures the latest vocal audio and renders a reverse-reverb WAV.
    bool renderCapturedAudioToFile(juce::File& outputFile);

    static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();

private:
    juce::Reverb reverb;
    juce::AudioBuffer<float> delayBuffer;
    juce::AudioBuffer<float> captureBuffer;
    juce::CriticalSection captureLock;
    int captureWritePosition = 0;
    int captureSamplesWritten = 0;

    int delayPosition = 0;
    double currentSampleRate = 44100.0;
    double lfoPhase = 0.0;

    float lowState[2] = { 0.0f, 0.0f };
    float highState[2] = { 0.0f, 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverseLabAudioProcessor)
};
