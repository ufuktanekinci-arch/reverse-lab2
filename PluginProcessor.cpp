#include "PluginProcessor.h"
#include "PluginEditor.h"
ReverseLabAudioProcessor::ReverseLabAudioProcessor():AudioProcessor(BusesProperties().withInput("Input",juce::AudioChannelSet::stereo(),true).withOutput("Output",juce::AudioChannelSet::stereo(),true)){}
void ReverseLabAudioProcessor::prepareToPlay(double,int){}
void ReverseLabAudioProcessor::processBlock(juce::AudioBuffer<float>& b,juce::MidiBuffer&){juce::ScopedNoDenormals n; juce::ignoreUnused(b);}
juce::AudioProcessorEditor* ReverseLabAudioProcessor::createEditor(){return new juce::GenericAudioProcessorEditor(*this);}
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter(){return new ReverseLabAudioProcessor();}
