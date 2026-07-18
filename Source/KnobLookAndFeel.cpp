#include "KnobLookAndFeel.h"
#include <BinaryData.h>

KnobLookAndFeel::KnobLookAndFeel()
{
    knobDrawable = juce::Drawable::createFromImageData (BinaryData::knob_svg, BinaryData::knob_svgSize);
}

void KnobLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPosProportional, float rotaryStartAngle,
                                         float rotaryEndAngle, juce::Slider&)
{
    if (knobDrawable == nullptr)
        return;

    auto bounds = juce::Rectangle<int> (x, y, width, height).toFloat().reduced (4.0f);
    auto diameter = juce::jmin (bounds.getWidth(), bounds.getHeight());
    auto knobBounds = juce::Rectangle<float> (diameter, diameter).withCentre (bounds.getCentre());

    auto angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    auto fitTransform = juce::RectanglePlacement (juce::RectanglePlacement::centred)
                             .getTransformToFit (knobDrawable->getDrawableBounds(), knobBounds);

    auto transform = fitTransform.followedBy (
        juce::AffineTransform::rotation (angle, knobBounds.getCentreX(), knobBounds.getCentreY()));

    knobDrawable->draw (g, 1.0f, transform);
}
