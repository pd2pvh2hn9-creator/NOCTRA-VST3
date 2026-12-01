#pragma once
#include "NoctraPanel.h"
#include "../Components/PianoRoll.h"
#include <array>

// ─── HomePanel ───────────────────────────────────────────────────────────────
// Main Beat Maker view.
// Contains: TabBar | Beat DNA | Waveform | Generador Inteligente |
//           Drum Sequencer (6×16) | Melody Studio | Mixer

class HomePanel : public NoctraPanel
{
public:
    static constexpr int kNumTracks = 6;
    static constexpr int kNumSteps  = 16;
    static constexpr int kTabH      = 42;

    explicit HomePanel(NoctraProcessor& proc);
    ~HomePanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void mouseDown(const juce::MouseEvent& e) override;
    void onShow() override;

private:
    // ── Tab bar ─────────────────────────────────────────────────────────
    int selectedTab_{ 0 };
    std::array<juce::String, 6> tabNames_{{ "Beat Maker", "Synth", "Sampler",
                                            "Piano Roll", "Mixer", "Effects" }};

    // ── Drum sequencer state ─────────────────────────────────────────────
    bool padState_[kNumTracks][kNumSteps]{};

    // ── Generator buttons ────────────────────────────────────────────────
    juce::TextButton generateBtn_;
    juce::TextButton mutateBtn_;
    juce::TextButton randomBtn_;

    // ── Computed layout rects (set in resized) ────────────────────────────
    juce::Rectangle<int> tabBarRect_;
    juce::Rectangle<int> beatDnaRect_;
    juce::Rectangle<int> waveformRect_;
    juce::Rectangle<int> generadorRect_;
    juce::Rectangle<int> drumHeaderRect_;
    juce::Rectangle<int> drumTracksRect_;
    juce::Rectangle<int> melodyRect_;
    juce::Rectangle<int> mixerRect_;

    // Pad rectangles [track][step] in component coords
    juce::Rectangle<int> padRects_[kNumTracks][kNumSteps];

    // ── PianoRoll component (live note editor) ────────────────────────────
    PianoRoll pianoRoll_;

    // ── Sequencer sync + beat generation ────────────────────────────────
    void syncPatternToSequencer();
    void generateBeatFromDNA();

    // ── Painting helpers ─────────────────────────────────────────────────
    void paintTabBar(juce::Graphics& g);
    void paintBeatDNA(juce::Graphics& g);
    void paintWaveform(juce::Graphics& g);
    void paintGenerador(juce::Graphics& g);
    void paintDrumSequencer(juce::Graphics& g);
    void paintMelodyStudio(juce::Graphics& g);
    void paintMixer(juce::Graphics& g);

    // helper: dark card with rounded border
    static void paintCard(juce::Graphics& g, juce::Rectangle<int> r,
                          juce::Colour bgCol = juce::Colour(0xFF160830));

    // track accent colours
    static juce::Colour trackColour(int track) noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HomePanel)
};
