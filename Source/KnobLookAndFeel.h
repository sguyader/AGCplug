#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class KnobLookAndFeel : public juce::LookAndFeel_V4
{
public:
    KnobLookAndFeel();

    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                            float sliderPosProportional, float rotaryStartAngle,
                            float rotaryEndAngle, juce::Slider&) override;

private:
    std::unique_ptr<juce::Drawable> knobDrawable;
};
