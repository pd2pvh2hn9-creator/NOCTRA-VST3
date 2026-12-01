#pragma once
#include <JuceHeader.h>
#include "Oscillator.h"
#include "Filter.h"
#include "Envelope.h"
#include "LFO.h"
#include "ModMatrix.h"

class NoctraProcessor;

// ─── Voice ────────────────────────────────────────────────────────────────────
// One polyphonic voice. Contains its own oscillators, filter, envelopes, LFOs.
// SynthEngine allocates/steals voices.

class Voice
{
public:
    static constexpr int kNumOscs = 2;

    Voice();

    void prepare(double sampleRate, NoctraProcessor* proc) noexcept;

    // Trigger / release
    void noteOn (int midiNote, int velocity, float frequencyHz, int sampleOffset) noexcept;
    void noteOff(int sampleOffset) noexcept;
    void allNotesOff() noexcept;

    // Returns one stereo sample pair. sum L into outL, R into outR.
    void processSample(float& outL, float& outR) noexcept;

    bool isActive()  const noexcept { return ampEnv_.isActive(); }
    int  getNote()   const noexcept { return midiNote_; }
    bool isStealing()const noexcept { return stealing_; }

    // Called each block from SynthEngine to sync parameters from APVTS
    void syncParameters() noexcept;

private:
    NoctraProcessor* processor_{ nullptr };
    double sampleRate_{ 44100.0 };

    int   midiNote_{ -1 };
    int   velocity_{ 0 };
    float freqHz_  { 440.0f };
    bool  stealing_{ false };

    // Per-voice DSP
    std::array<Oscillator, kNumOscs> oscs_;
    Filter   filter_;
    Envelope ampEnv_;
    Envelope filterEnv_;
    LFO      lfo1_;
    LFO      lfo2_;
    ModMatrix modMatrix_;

    // Cached parameter values (read from APVTS at block start)
    float cachedCutoff_{ 20000.0f };
    float cachedRes_   { 0.0f };
    float cachedFilterEnvAmt_{ 0.0f };

    int sampleOffset_{ 0 }; // sample-accurate trigger offset
    bool triggered_   { false };
};
