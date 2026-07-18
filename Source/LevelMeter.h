#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

class LevelMeter : public juce::Component
{
public:
    void updateLevel (float linearPeak);
    void setClipped (bool shouldBeLit);

    void paint (juce::Graphics&) override;

private:
    static constexpr float minDb = -60.0f;
    static constexpr float maxDb = 0.0f;
    static constexpr int   numSegments = 20;
    static constexpr float releaseDbPerFrame = 1.2f;

    float displayLevelDb = minDb;
    bool  clipLit = false;
};
