#include "PluginEditor.h"

ReverseLabAudioProcessorEditor::ReverseLabAudioProcessorEditor(
    ReverseLabAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(520, 360);

    titleLabel.setText("REVERSE LAB", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(30.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId,
                         juce::Colour(0xfff4f0ff));
    addAndMakeVisible(titleLabel);

    subtitleLabel.setText("VOCAL EFFECTS", juce::dontSendNotification);
    subtitleLabel.setFont(juce::Font(11.0f, juce::Font::bold));
    subtitleLabel.setColour(juce::Label::textColourId,
                            juce::Colour(0xffa99bc9));
    addAndMakeVisible(subtitleLabel);

    modeLabel.setText("EFFECT MODE", juce::dontSendNotification);
    modeLabel.setFont(juce::Font(12.0f, juce::Font::bold));
    modeLabel.setColour(juce::Label::textColourId,
                        juce::Colour(0xffc7b7e8));
    addAndMakeVisible(modeLabel);

    modeBox.addItem("REVERSE SWELL", 1);
    modeBox.addItem("PHONE", 2);
    modeBox.addItem("CHORUS", 3);
    modeBox.addItem("TREMOLO 1/8", 4);
    modeBox.addItem("TREMOLO 1/16", 5);
    modeBox.addItem("TREMOLO 1/36", 6);

    modeBox.setColour(juce::ComboBox::backgroundColourId,
                      juce::Colour(0xff211b30));
    modeBox.setColour(juce::ComboBox::textColourId,
                      juce::Colours::white);
    modeBox.setColour(juce::ComboBox::outlineColourId,
                      juce::Colour(0xff7252a8));
    addAndMakeVisible(modeBox);

    intensityLabel.setText("INTENSITY", juce::dontSendNotification);
    intensityLabel.setFont(juce::Font(12.0f, juce::Font::bold));
    intensityLabel.setColour(juce::Label::textColourId,
                             juce::Colour(0xffc7b7e8));
    addAndMakeVisible(intensityLabel);

    intensitySlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    intensitySlider.setTextBoxStyle(
        juce::Slider::TextBoxBelow, false, 75, 24);
    intensitySlider.setRange(0.0, 1.0, 0.01);
    intensitySlider.setValue(0.65);

    intensitySlider.setColour(
        juce::Slider::rotarySliderFillColourId,
        juce::Colour(0xffa879ff));
    intensitySlider.setColour(
        juce::Slider::rotarySliderOutlineColourId,
        juce::Colour(0xff393047));
    intensitySlider.setColour(
        juce::Slider::thumbColourId,
        juce::Colour(0xffe6d9ff));
    intensitySlider.setColour(
        juce::Slider::textBoxTextColourId,
        juce::Colours::white);
    intensitySlider.setColour(
        juce::Slider::textBoxBackgroundColourId,
        juce::Colour(0xff211b30));
    addAndMakeVisible(intensitySlider);

    modeAttachment =
        std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>(
            audioProcessor.parameters, "MODE", modeBox);

    intensityAttachment =
        std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
            audioProcessor.parameters, "INTENSITY", intensitySlider);

    renderButton.setColour(juce::TextButton::buttonColourId,
                           juce::Colour(0xff8e61d5));
    renderButton.setColour(juce::TextButton::textColourOffId,
                           juce::Colours::white);
    renderButton.setColour(juce::TextButton::buttonOnColourId,
                           juce::Colour(0xffa879ff));
    renderButton.onClick = [this]
    {
        juce::File renderedFile;
        if (!audioProcessor.renderCapturedAudioToFile(renderedFile))
        {
            statusLabel.setText("PLAY VOCALS FIRST - THEN RENDER",
                                juce::dontSendNotification);
            return;
        }

        juce::StringArray filesToDrag;
        filesToDrag.add(renderedFile.getFullPathName());

        const bool dragStarted = juce::DragAndDropContainer::performExternalDragDropOfFiles(filesToDrag, false, this);
        statusLabel.setText(dragStarted
            ? "DRAG THE WAV INTO THE FL STUDIO PLAYLIST"
            : "RENDERED - TRY DRAGGING AGAIN",
            juce::dontSendNotification);
    };
    addAndMakeVisible(renderButton);

    statusLabel.setText("CAPTURES THE LAST 2 SECONDS OF VOCALS",
                        juce::dontSendNotification);
    statusLabel.setFont(juce::Font(10.0f));
    statusLabel.setColour(juce::Label::textColourId,
                          juce::Colour(0xffc7b7e8));
    addAndMakeVisible(statusLabel);
}

void ReverseLabAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff100d18));

    g.setColour(juce::Colour(0xff21182f));
    g.fillRoundedRectangle(getLocalBounds().toFloat().reduced(15.0f), 18.0f);

    g.setColour(juce::Colour(0xff8e61d5));
    g.drawRoundedRectangle(getLocalBounds().toFloat().reduced(15.0f), 18.0f, 1.5f);

    g.setColour(juce::Colour(0xffa879ff));
    g.fillRoundedRectangle(juce::Rectangle<float>(35.0f, 91.0f, 55.0f, 3.0f), 2.0f);

    g.setColour(juce::Colour(0xffa99bc9));
    g.setFont(11.0f);
    g.drawText("CAPTURE  /  REVERSE REVERB  /  DRAG", 35, 330, 300, 18,
               juce::Justification::left);
}

void ReverseLabAudioProcessorEditor::resized()
{
    titleLabel.setBounds(35, 28, 350, 42);
    subtitleLabel.setBounds(37, 67, 200, 20);
    modeLabel.setBounds(40, 125, 180, 22);
    modeBox.setBounds(40, 153, 230, 42);
    intensityLabel.setBounds(330, 125, 150, 22);
    intensitySlider.setBounds(315, 145, 160, 155);
    renderButton.setBounds(40, 225, 230, 48);
    statusLabel.setBounds(40, 280, 430, 24);
}
