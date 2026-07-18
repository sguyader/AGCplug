#pragma once
#include "PluginProcessor.h"
#include "KnobLookAndFeel.h"
#include "LevelMeter.h"

class DriveTrimEditor : public juce::AudioProcessorEditor,
                         private juce::Timer
{
public:
    explicit DriveTrimEditor (DriveTrimProcessor&);
    ~DriveTrimEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    DriveTrimProcessor& proc;
    KnobLookAndFeel knobLookAndFeel;
    juce::Slider knob;
    juce::Label  label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attach;

    LevelMeter inputMeter, outputMeter;
    int inputClipHoldFrames = 0, outputClipHoldFrames = 0;
};
