#pragma once
#include <JuceHeader.h>

/**
 * MixerChannel — one stereo channel strip: volume, pan, mute, solo.
 * Applied by MixerEngine to its per-source buffers before summing.
 */
class MixerChannel
{
public:
    MixerChannel() = default;

    void setVolume(float v)   noexcept { volume_ = juce::jlimit(0.f, 2.f, v); }
    void setPan(float p)      noexcept { pan_    = juce::jlimit(-1.f, 1.f, p); }
    void setMute(bool m)      noexcept { muted_  = m; }
    void setSolo(bool s)      noexcept { soloed_ = s; }

    float getVolume() const   noexcept { return volume_; }
    float getPan()    const   noexcept { return pan_;    }
    bool  isMuted()   const   noexcept { return muted_;  }
    bool  isSoloed()  const   noexcept { return soloed_; }

    /** Apply volume + pan to a stereo buffer. */
    void applyToBuffer(juce::AudioBuffer<float>& buf) const noexcept;

    juce::String name = "Channel";

private:
    float volume_ = 1.0f;
    float pan_    = 0.0f;
    bool  muted_  = false;
    bool  soloed_ = false;
};
