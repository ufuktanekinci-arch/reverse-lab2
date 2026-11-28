#include "PluginProcessor.h"
#include "PluginEditor.h"

ReverseLabAudioProcessorEditor::ReverseLabAudioProcessorEditor(
    ReverseLabAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(420, 300);
}

ReverseLabAudioProcessorEditor::~ReverseLabAudioProcessorEditor() {}

void ReverseLabAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(20, 17, 29));

    g.setColour(juce::Colour(190, 130, 255));
    g.setFont(28.0f);
    g.drawText("REVERSE LAB", 20, 25, 380, 40,
               juce::Justification::centred);

    g.setColour(juce::Colours::white);
    g.setFont(14.0f);
    g.drawText("VOCAL EFFECTS", 20, 65, 380, 25,
               juce::Justification::centred);
}

void ReverseLabAudioProcessorEditor::resized() {}
