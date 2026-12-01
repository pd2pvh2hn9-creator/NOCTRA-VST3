#pragma once
#include <JuceHeader.h>

// ─── Envelope ─────────────────────────────────────────────────────────────────
// ADSR with linear segments. All times in seconds.
// Called from the audio thread only.

class Envelope
{
public:
    enum class Stage : int { Idle, Attack, Decay, Sustain, Release };

    void prepare(double sampleRate) noexcept;

    void setAttack (float seconds) noexcept;
    void setDecay  (float seconds) noexcept;
    void setSustain(float level)   noexcept;  // 0..1
    void setRelease(float seconds) noexcept;

    void noteOn()  noexcept;
    void noteOff() noexcept;

    // Returns 0..1 amplitude. Call once per sample.
    float process() noexcept;

    bool isActive() const noexcept { return stage_ != Stage::Idle; }
    Stage getStage() const noexcept { return stage_; }
    float getLevel() const noexcept { return level_; }

private:
    Stage  stage_{ Stage::Idle };
    double sampleRate_{ 44100.0 };

    float level_{ 0.0f };

    float attackRate_{ 0.0f };
    float decayRate_ { 0.0f };
    float sustainLevel_{ 0.7f };
    float releaseRate_{ 0.0f };

    static float timeToRate(float seconds, double sampleRate) noexcept;
};
