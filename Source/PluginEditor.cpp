#include "PluginEditor.h"

DriveTrimEditor::DriveTrimEditor (DriveTrimProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    knob.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    knob.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 80, 20);
    knob.setTextValueSuffix (" dB");
    knob.setLookAndFeel (&knobLookAndFeel);
    addAndMakeVisible (knob);

    label.setText ("DRIVE", juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (label);

    attach = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(
        proc.apvts, "drive", knob);

    setSize (220, 260);
}

DriveTrimEditor::~DriveTrimEditor()
{
    knob.setLookAndFeel (nullptr);
}

void DriveTrimEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff1a1a1a));
}

void DriveTrimEditor::resized()
{
    auto r = getLocalBounds().reduced (20);
    label.setBounds (r.removeFromTop (24));
    knob.setBounds (r);
}
