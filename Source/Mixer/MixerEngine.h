#pragma once
#include <JuceHeader.h>
#include "MixerChannel.h"
#include "MasterBus.h"
#include <array>

class NoctraProcessor;

/**
 * MixerEngine — 4 stereo channels (Synth, Sampler, Drums, External) + master bus.
 * Owned by AudioEngine; called after sub-engines produce audio.
 */
class MixerEngine
{
public:
    enum ChannelIndex { Synth = 0, Sampler, Drums, External, kNumChannels };

    MixerEngine();
    ~MixerEngine() = default;

    void prepare(double sampleRate, int blockSize) noexcept;
    void releaseResources() noexcept;

    /**
     * Mix all source channels into 'output'.
     * Each channel in 'sources' maps to ChannelIndex.
     */
    void process(std::array<juce::AudioBuffer<float>, kNumChannels>& sources,
                 juce::AudioBuffer<float>& output,
                 NoctraProcessor* proc) noexcept;

    /**
     * Apply master bus processing to an already-mixed stereo buffer.
     * Used by AudioEngine when sources are pre-mixed before the mixer.
     */
    void processMaster(juce::AudioBuffer<float>& mixedOutput) noexcept;

    MixerChannel& getChannel(int idx)   { return channels_[idx]; }
    MasterBus&    getMasterBus()         { return master_;        }

private:
    std::array<MixerChannel, kNumChannels> channels_;
    MasterBus master_;

    // ERROR 8b FIX: pre-allocated scratch buffer for channel processing.
    // Eliminates the per-block heap allocation inside process().
    // Sized to maxBlockSize in prepare(); logical size adjusted in process()
    // via setSize(avoidReallocating=true) — no alloc on the audio thread.
    juce::AudioBuffer<float> scratchBuf_;

    bool anySoloed() const noexcept;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MixerEngine)
};
