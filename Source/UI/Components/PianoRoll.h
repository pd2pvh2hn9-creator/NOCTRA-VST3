#pragma once
#include <JuceHeader.h>
#include <vector>

// ─── PianoRoll ────────────────────────────────────────────────────────────────
// ERROR 5 FIX: interactive MIDI note editor.
// Left side: piano keyboard. Right side: note grid with mouse-drawn notes.

class PianoRoll : public juce::Component
{
public:
    static constexpr int kKeyboardWidth = 56;
    static constexpr int kNumOctaves    = 2;
    static constexpr int kNumSemitones  = kNumOctaves * 12;

    // ── ERROR 5 FIX: note data model ─────────────────────────────────────────
    struct NoteEvent
    {
        int    pitch;       // MIDI note number (0–127)
        double startBeat;   // position in beats
        double lengthBeats; // duration in beats
        int    velocity;    // 0–127
    };

    PianoRoll();
    ~PianoRoll() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

    // ERROR 5 FIX: mouse interaction
    void mouseDown (const juce::MouseEvent& e) override;
    void mouseDrag (const juce::MouseEvent& e) override;
    void mouseUp   (const juce::MouseEvent& e) override;

    void setPlayheadPosition(double beats) { playhead_ = beats; repaint(); }
    void setNoteLength(double beats)       { noteLength_ = beats; }
    void setQuantise(int division)         { quantise_ = division; }

    const std::vector<NoteEvent>& getNotes() const noexcept { return notes_; }

    /** Called on the message thread whenever the user finishes editing (mouse-up). */
    std::function<void()> onChange;

private:
    void drawKeyboard(juce::Graphics& g, juce::Rectangle<int> area);
    void drawGrid    (juce::Graphics& g, juce::Rectangle<int> area);
    void drawNotes   (juce::Graphics& g, juce::Rectangle<int> area);

    // Convert pixel coords within the grid area to pitch / beat
    int    pixelToPitch(int y, juce::Rectangle<int> gridArea) const noexcept;
    double pixelToBeat (int x, juce::Rectangle<int> gridArea) const noexcept;

    // Snap a beat value to the current quantise grid
    double quantiseBeat(double rawBeat) const noexcept;

    juce::Rectangle<int>  gridArea_;    // set in resized()
    std::vector<NoteEvent> notes_;

    double playhead_  { 0.0  };
    double noteLength_{ 0.25 };   // in beats (1/16 note by default)
    int    quantise_  { 16   };   // 1/N note grid

    // Drag state
    int    dragPitch_    { -1 };
    double dragStartBeat_{  0.0 };
    int    dragNoteIdx_  { -1 };  // index into notes_, or -1 if new note

    static constexpr double kTotalBeats = 16.0; // visible timeline (4 bars)

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PianoRoll)
};
