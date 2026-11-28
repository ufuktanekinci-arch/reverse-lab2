#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class ReverseLabAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit ReverseLabAudioProcessorEditor(ReverseLabAudioProcessor&);
    ~ReverseLabAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    ReverseLabAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::Label modeLabel;
    juce::Label intensityLabel;

    juce::ComboBox modeBox;
    juce::Slider intensitySlider;
    juce::TextButton renderButton { "RENDER + DRAG TO FL" };
    juce::Label statusLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        modeAttachment;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        intensityAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ReverseLabAudioProcessorEditor)
};
