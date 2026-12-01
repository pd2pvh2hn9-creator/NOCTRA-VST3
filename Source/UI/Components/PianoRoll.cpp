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

    drawKeyboard(g, keyArea);
    drawGrid(g, gridArea_);
    drawNotes(g, gridArea_);  // ERROR 5 FIX: draw real notes

    // Playhead
    if (gridArea_.getWidth() > 0)
    {
        const float x = gridArea_.getX()
                      + (float)(playhead_ / kTotalBeats) * (float)gridArea_.getWidth();
        g.setColour(juce::Colours::orange.withAlpha(0.8f));
        g.drawVerticalLine((int)x, (float)gridArea_.getY(), (float)gridArea_.getBottom());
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

void PianoRoll::resized()
{
    auto area = getLocalBounds();
    area.removeFromLeft(kKeyboardWidth);
    gridArea_ = area;
}

// ─────────────────────────────────────────────────────────────────────────────
//  ERROR 5 FIX — coordinate converters
// ─────────────────────────────────────────────────────────────────────────────

int PianoRoll::pixelToPitch(int y, juce::Rectangle<int> ga) const noexcept
{
    // Top of grid = highest pitch (kNumSemitones - 1 relative to base)
    const int noteH = ga.getHeight() / kNumSemitones;
    if (noteH <= 0) return 60;
    const int row = (y - ga.getY()) / noteH;
    return juce::jlimit(0, 127, 60 + (kNumSemitones - 1 - row));
}

double PianoRoll::pixelToBeat(int x, juce::Rectangle<int> ga) const noexcept
{
    if (ga.getWidth() <= 0) return 0.0;
    const double raw = ((double)(x - ga.getX()) / (double)ga.getWidth()) * kTotalBeats;
    return juce::jlimit(0.0, kTotalBeats - noteLength_, raw);
}

double PianoRoll::quantiseBeat(double rawBeat) const noexcept
{
    if (quantise_ <= 0) return rawBeat;
    const double grid = 4.0 / (double)quantise_;  // e.g. 4/16 = 0.25 beats per 16th
    return std::round(rawBeat / grid) * grid;
}

// ─────────────────────────────────────────────────────────────────────────────
//  ERROR 5 FIX — mouse interaction
// ─────────────────────────────────────────────────────────────────────────────

void PianoRoll::mouseDown(const juce::MouseEvent& e)
{
    if (!gridArea_.contains(e.getPosition())) return;

    const int    pitch = pixelToPitch(e.y, gridArea_);
    const double beat  = quantiseBeat(pixelToBeat(e.x, gridArea_));

    // Right-click: delete note under cursor
    if (e.mods.isRightButtonDown())
    {
        const int noteH = gridArea_.getHeight() / kNumSemitones;
        const float beatW = (noteH > 0)
            ? (float)gridArea_.getWidth() / (float)kTotalBeats : 0.0f;

        notes_.erase(
            std::remove_if(notes_.begin(), notes_.end(),
                [&](const NoteEvent& n) {
                    return n.pitch == pitch
                        && beat >= n.startBeat
                        && beat <  n.startBeat + n.lengthBeats;
                }),
            notes_.end());
        repaint();
        return;
    }

    // Left-click: start drawing a new note
    dragPitch_     = pitch;
    dragStartBeat_ = beat;
    dragNoteIdx_   = (int)notes_.size();
    notes_.push_back({ pitch, beat, noteLength_, 100 });
    repaint();
}

void PianoRoll::mouseDrag(const juce::MouseEvent& e)
{
    if (dragNoteIdx_ < 0 || dragNoteIdx_ >= (int)notes_.size()) return;

    const double curBeat = quantiseBeat(pixelToBeat(e.x, gridArea_));
    double len = curBeat - dragStartBeat_;
    if (len < noteLength_) len = noteLength_;
    notes_[(size_t)dragNoteIdx_].lengthBeats = len;
    repaint();
}

void PianoRoll::mouseUp(const juce::MouseEvent&)
{
    dragPitch_   = -1;
    dragNoteIdx_ = -1;

    // Notify owner that the note list has changed (after right-click delete or draw)
    if (onChange)
        onChange();
}

// ─────────────────────────────────────────────────────────────────────────────
//  ERROR 5 FIX — render notes
// ─────────────────────────────────────────────────────────────────────────────

void PianoRoll::drawNotes(juce::Graphics& g, juce::Rectangle<int> ga)
{
    if (notes_.empty() || ga.getWidth() <= 0) return;

    const int    noteH = ga.getHeight() / kNumSemitones;
    const float  beatW = (float)ga.getWidth() / (float)kTotalBeats;
    using C = NoctraLookAndFeel::Colours;

    for (const auto& n : notes_)
    {
        const int row = (kNumSemitones - 1) - (n.pitch - 60);
        if (row < 0 || row >= kNumSemitones) continue;

        const int   nx = ga.getX() + (int)(n.startBeat   * beatW);
        const int   ny = ga.getY() + row * noteH;
        const int   nw = juce::jmax(2, (int)(n.lengthBeats * beatW) - 1);
        const int   nh = juce::jmax(2, noteH - 1);

        g.setColour(C::accent);
        g.fillRoundedRectangle((float)nx, (float)ny, (float)nw, (float)nh, 2.0f);
        g.setColour(C::accent.brighter(0.4f));
        g.drawRoundedRectangle((float)nx, (float)ny, (float)nw, (float)nh, 2.0f, 1.0f);
    }
}
