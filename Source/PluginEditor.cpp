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

    addAndMakeVisible (inputMeter);
    addAndMakeVisible (outputMeter);

    setSize (300, 260);
    startTimerHz (30);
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

    auto leftMeterArea = r.removeFromLeft (28);
    r.removeFromLeft (12);
    auto rightMeterArea = r.removeFromRight (28);
    r.removeFromRight (12);

    inputMeter.setBounds (leftMeterArea);
    outputMeter.setBounds (rightMeterArea);

    label.setBounds (r.removeFromTop (24));
    knob.setBounds (r);
}

void DriveTrimEditor::timerCallback()
{
    inputMeter.updateLevel  (proc.getAndResetInputPeak());
    outputMeter.updateLevel (proc.getAndResetOutputPeak());

    constexpr int clipHoldFrames = 45; // ~1.5s at 30Hz

    if (proc.getAndResetInputClip())
        inputClipHoldFrames = clipHoldFrames;
    if (proc.getAndResetOutputClip())
        outputClipHoldFrames = clipHoldFrames;

    inputMeter.setClipped  (inputClipHoldFrames  > 0);
    outputMeter.setClipped (outputClipHoldFrames > 0);

    if (inputClipHoldFrames  > 0) --inputClipHoldFrames;
    if (outputClipHoldFrames > 0) --outputClipHoldFrames;
}
