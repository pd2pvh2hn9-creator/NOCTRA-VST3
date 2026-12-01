#pragma once
#include <JuceHeader.h>

// ─── PianoRoll ────────────────────────────────────────────────────────────────
// Phase 1: displays a fixed 2-octave keyboard on the left; note grid on the right.
// Phase 2: full MIDI note editing, quantise, velocity lanes, looping.

class PianoRoll : public juce::Component
{
public:
    static constexpr int kKeyboardWidth = 56;
    static constexpr int kNumOctaves    = 2;
    static constexpr int kNumSemitones  = kNumOctaves * 12;

    PianoRoll();
    ~PianoRoll() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;

    // Phase 2 API (stubs)
    void setPlayheadPosition(double beats) { playhead_ = beats; repaint(); }
    void setNoteLength(double beats)       { noteLength_ = beats; }
    void setQuantise(int division)         { quantise_ = division; }

private:
    void drawKeyboard(juce::Graphics& g, juce::Rectangle<int> area);
    void drawGrid(juce::Graphics& g, juce::Rectangle<int> area);

    double playhead_  { 0.0  };
    double noteLength_{ 0.25 };   // in beats (1/16 note)
    int    quantise_  { 16   };   // 16 = 16th note

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PianoRoll)
};
