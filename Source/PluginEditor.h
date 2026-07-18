#pragma once
#include "PluginProcessor.h"
#include "KnobLookAndFeel.h"

class DriveTrimEditor : public juce::AudioProcessorEditor
{
public:
    explicit DriveTrimEditor (DriveTrimProcessor&);
    ~DriveTrimEditor() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    DriveTrimProcessor& proc;
    KnobLookAndFeel knobLookAndFeel;
    juce::Slider knob;
    juce::Label  label;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attach;
};
