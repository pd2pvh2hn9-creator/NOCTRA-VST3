#pragma once
#include <JuceHeader.h>

// ─── GrooveLab ────────────────────────────────────────────────────────────────
// Applies human-feel micro-timing and velocity variation to a step sequencer.
// Runs on the audio thread — no allocations once prepared.

class GrooveLab
{
public:
    // A groove template: per-step timing offset and velocity scale (up to 32 steps).
    struct Template
    {
        juce::String          name;
        std::array<float, 32> timingOffset { };   // seconds, negative = early
        std::array<float, 32> velocityScale{ };   // 0..2
    };

    GrooveLab();

    // ── Setup ──────────────────────────────────────────────────────────────────
    void setSwing   (float amount);     // 0..1 — shorthand for 16th-note swing
    void setHumanize(float amount);     // 0..1 — random timing/velocity variation
    void setGrooveTemplate(int index);  // 0 = straight, 1+ = factory groove
    void setGrooveDepth(float depth);   // 0..1 — blend groove template vs straight

    // ── Per-step queries (called by StepSequencer on audio thread) ─────────────
    // Returns the offset in samples to shift this step's trigger.
    int   timingOffsetSamples(int step, double sampleRate, double bpm) const noexcept;

    // Returns a velocity multiplier for this step.
    float velocityScale(int step) const noexcept;

    // ── Factory grooves ────────────────────────────────────────────────────────
    static const std::vector<Template>& factoryGrooves();
    int  numGrooves() const;
    const Template& currentTemplate() const;

private:
    float swing_       { 0.0f };
    float humanize_    { 0.0f };
    int   grooveIndex_ { 0    };
    float grooveDepth_ { 0.0f };

    // Cached random seeds for humanize — updated per bar to avoid per-sample RNG.
    std::array<float, 32> humanizeTiming_   { };
    std::array<float, 32> humanizeVelocity_ { };
    juce::Random          rng_;

    void regenerateHumanize();
};
