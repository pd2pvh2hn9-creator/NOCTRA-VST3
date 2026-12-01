#include "PianoRoll.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

PianoRoll::PianoRoll()
{
    setOpaque(true);
}

void PianoRoll::paint(juce::Graphics& g)
{
    g.fillAll(NoctraLookAndFeel::Colours::background);

    auto area = getLocalBounds();
    auto keyArea  = area.removeFromLeft(kKeyboardWidth);
    auto gridArea = area;

    drawKeyboard(g, keyArea);
    drawGrid(g, gridArea);

    // Playhead
    if (gridArea.getWidth() > 0)
    {
        const double beatsVisible = 4.0;   // Phase 1: show 1 bar (4 beats)
        const float x = gridArea.getX()
                      + (float)(playhead_ / beatsVisible) * (float)gridArea.getWidth();
        g.setColour(juce::Colours::orange.withAlpha(0.8f));
        g.drawVerticalLine((int)x, (float)gridArea.getY(), (float)gridArea.getBottom());
    }
}

void PianoRoll::drawKeyboard(juce::Graphics& g, juce::Rectangle<int> area)
{
    const int noteH = area.getHeight() / kNumSemitones;
    static const bool isBlack[] = { false,true,false,true,false,false,true,false,true,false,true,false };

    for (int i = kNumSemitones - 1; i >= 0; --i)
    {
        const int y = area.getY() + (kNumSemitones - 1 - i) * noteH;
        const bool black = isBlack[i % 12];

        g.setColour(black ? juce::Colour(0xff1a1a2e) : juce::Colour(0xffe8e0f0));
        g.fillRect(area.getX(), y, area.getWidth() - (black ? area.getWidth() / 4 : 0), noteH);
        g.setColour(juce::Colours::black.withAlpha(0.3f));
        g.drawHorizontalLine(y + noteH - 1, (float)area.getX(), (float)area.getRight());
    }

    // Border
    g.setColour(NoctraLookAndFeel::Colours::accent.withAlpha(0.5f));
    g.drawRect(area, 1);
}

void PianoRoll::drawGrid(juce::Graphics& g, juce::Rectangle<int> area)
{
    const int noteH = area.getHeight() / kNumSemitones;
    const int beatsInView = 4;
    const float beatW = (float)area.getWidth() / (float)beatsInView;
    const int subdivisions = 4;  // 16th notes

    // Row backgrounds
    static const bool isBlack[] = { false,true,false,true,false,false,true,false,true,false,true,false };
    for (int i = kNumSemitones - 1; i >= 0; --i)
    {
        const int y = area.getY() + (kNumSemitones - 1 - i) * noteH;
        const bool black = isBlack[i % 12];
        g.setColour(black ? juce::Colour(0x22ffffff) : juce::Colour(0x11ffffff));
        g.fillRect(area.getX(), y, area.getWidth(), noteH);
    }

    // Vertical grid (beat and sub-beat lines)
    for (int b = 0; b <= beatsInView * subdivisions; ++b)
    {
        const float x = area.getX() + b * (beatW / (float)subdivisions);
        const bool isBeat = (b % subdivisions == 0);
        g.setColour(isBeat ? NoctraLookAndFeel::Colours::accent.withAlpha(0.4f)
                           : juce::Colour(0x18ffffff));
        g.drawVerticalLine((int)x, (float)area.getY(), (float)area.getBottom());
    }

    // Horizontal lines (note separators)
    for (int i = 0; i <= kNumSemitones; ++i)
    {
        const int y = area.getY() + i * noteH;
        g.setColour(juce::Colour(0x22ffffff));
        g.drawHorizontalLine(y, (float)area.getX(), (float)area.getRight());
    }
}

void PianoRoll::resized() {}
