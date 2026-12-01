#pragma once
#include <JuceHeader.h>
#include <array>
#include <bitset>

/**
 * DrumTrack — one drum instrument lane: 32 steps, velocity per step.
 */
class DrumTrack
{
public:
    static constexpr int kMaxSteps = 32;

    DrumTrack() { clear(); }

    void setNumSteps(int n) noexcept { numSteps_ = juce::jlimit(1, kMaxSteps, n); }
    int  getNumSteps() const noexcept { return numSteps_; }

    void setStep(int step, bool on) noexcept
    {
        if (step >= 0 && step < kMaxSteps) active_[step] = on;
    }
    bool getStep(int step) const noexcept
    {
        return (step >= 0 && step < kMaxSteps) && active_[step];
    }

    void setVelocity(int step, uint8_t vel) noexcept
    {
        if (step >= 0 && step < kMaxSteps) velocities_[step] = vel;
    }
    uint8_t getVelocity(int step) const noexcept
    {
        return (step >= 0 && step < kMaxSteps) ? velocities_[step] : 100;
    }

    void clear() noexcept
    {
        active_.reset();
        velocities_.fill(100);
    }

    // Pattern presets
    void fillStraight(int density = 4) noexcept;  // hits every density steps
    void fillOffbeat() noexcept;                   // steps 4,12,20,28 in 32-step

    int     midiNote = 36;   // which MIDI note to fire
    juce::String name = "Track";

private:
    std::bitset<kMaxSteps>       active_;
    std::array<uint8_t, kMaxSteps> velocities_;
    int numSteps_ = 16;
};
