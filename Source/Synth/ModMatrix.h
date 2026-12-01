#pragma once
#include <array>

// ─── ModMatrix ────────────────────────────────────────────────────────────────
// 8 sources × 8 destinations. Each route has a bipolar amount (-1..+1).
// Called from the audio thread only.

class ModMatrix
{
public:
    static constexpr int kSources = 8;
    static constexpr int kDests   = 8;

    enum class Source : int
    {
        LFO1=0, LFO2, Envelope1, Envelope2, Velocity, KeyTrack, ModWheel, Constant
    };

    enum class Destination : int
    {
        OscPitch=0, OscPW, FilterCutoff, FilterRes, AmpLevel, Pan, LFO1Rate, LFO2Rate
    };

    void clear() noexcept;
    void setAmount(Source src, Destination dst, float amount) noexcept;
    float getAmount(Source src, Destination dst) const noexcept;

    // Compute: set source values before calling, then read destination sums.
    void setSourceValue(Source src, float value) noexcept;
    float getDestinationSum(Destination dst) const noexcept;

    void process() noexcept; // accumulate source*amount into destination sums

private:
    std::array<std::array<float, kDests>, kSources> amounts_{};
    std::array<float, kSources> srcValues_{};
    std::array<float, kDests>   dstSums_{};
};
