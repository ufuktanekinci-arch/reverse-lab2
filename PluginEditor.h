#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class ReverseLabAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit ReverseLabAudioProcessorEditor(ReverseLabAudioProcessor&);
    ~ReverseLabAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ReverseLabAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverseLabAudioProcessorEditor)
};
