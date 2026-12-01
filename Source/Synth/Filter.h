#pragma once
#include <JuceHeader.h>

// ─── Filter ───────────────────────────────────────────────────────────────────
// State-variable filter (SVF) — simultaneous LP/HP/BP/Notch outputs.
// Phase 2 adds Moog ladder model; this is the production-ready SVF.

class Filter
{
public:
    enum class Type : int { LowPass=0, HighPass, BandPass, Notch };

    void prepare(double sampleRate) noexcept;
    void reset() noexcept;

    void setType(Type t)             noexcept { type_ = t; }
    void setCutoff(float hz)         noexcept;
    void setResonance(float q)       noexcept;  // 0..1 → maps to Q
    void setDrive(float d)           noexcept { drive_ = 1.0f + d * 15.0f; }

    // Returns one sample. Stereo version below.
    float processMono(float input) noexcept;

private:
    Type   type_{ Type::LowPass };
    double sampleRate_{ 44100.0 };

    float cutoff_{ 20000.0f };
    float resonance_{ 0.0f };
    float drive_{ 1.0f };

    // SVF state
    float ic1eq_{ 0.0f };
    float ic2eq_{ 0.0f };

    // Computed coefficients (updated whenever cutoff/res changes)
    float g_{ 1.0f };  // tan(pi*fc/fs)
    float k_{ 0.0f };  // 1/Q
    float a1_{ 0.0f };
    float a2_{ 0.0f };
    float a3_{ 0.0f };

    void updateCoefficients() noexcept;
};
