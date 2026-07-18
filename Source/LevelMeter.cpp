#include "LevelMeter.h"

namespace
{
    float linearToDb (float linear, float floorDb)
    {
        if (linear <= 0.0f)
            return floorDb;
        return juce::jmax (floorDb, 20.0f * std::log10 (linear));
    }
}

void LevelMeter::updateLevel (float linearPeak)
{
    const auto db = linearToDb (linearPeak, minDb);

    if (db > displayLevelDb)
        displayLevelDb = db;
    else
        displayLevelDb = juce::jmax (db, displayLevelDb - releaseDbPerFrame);

    repaint();
}

void LevelMeter::setClipped (bool shouldBeLit)
{
    if (clipLit != shouldBeLit)
    {
        clipLit = shouldBeLit;
        repaint();
    }
}

void LevelMeter::paint (juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    auto clipArea = bounds.removeFromTop (bounds.getWidth());
    bounds.removeFromTop (6.0f);

    g.setColour (clipLit ? juce::Colour (0xffff3030) : juce::Colour (0xff3a1414));
    g.fillEllipse (clipArea.reduced (clipArea.getWidth() * 0.2f));

    const float segGap = 2.0f;
    const float segHeight = (bounds.getHeight() - segGap * (float) (numSegments - 1)) / (float) numSegments;

    for (int i = 0; i < numSegments; ++i)
    {
        const float segDbLow  = minDb + (maxDb - minDb) * (float) i       / (float) numSegments;
        const float segDbHigh = minDb + (maxDb - minDb) * (float) (i + 1) / (float) numSegments;

        juce::Colour baseColour;
        if (segDbHigh <= -6.0f)      baseColour = juce::Colour (0xff30d040);
        else if (segDbHigh <= -3.0f) baseColour = juce::Colour (0xffe0c020);
        else                          baseColour = juce::Colour (0xffe03030);

        const bool lit = displayLevelDb >= segDbLow;

        const float y = bounds.getBottom() - (float) (i + 1) * segHeight - (float) i * segGap;
        juce::Rectangle<float> segRect (bounds.getX(), y, bounds.getWidth(), segHeight);

        g.setColour (lit ? baseColour : baseColour.withAlpha (0.18f));
        g.fillRoundedRectangle (segRect, 1.5f);
    }
}
