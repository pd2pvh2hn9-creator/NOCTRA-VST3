#pragma once
#include <JuceHeader.h>

// Forward declarations (avoid circular includes)
class SynthEngine;
class SamplerEngine;
class DrumEngine;
class MixerEngine;
class FXChain;
class NoctraProcessor;

// ─── AudioEngine ─────────────────────────────────────────────────────────────
// Owns all DSP sub-engines. Called exclusively from the audio thread.

class AudioEngine
{
public:
    explicit AudioEngine(NoctraProcessor& owner);
    ~AudioEngine();

    // ── Lifecycle (audio thread) ──────────────────────────────────────────
    void prepare(double sampleRate, int maxBlockSize);
    void process(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi);
    void releaseResources();

    // ── Transport state (call from processBlock before process()) ─────────
    void setTransportState(double bpm, bool isPlaying) noexcept
    {
        bpm_       = bpm;
        isPlaying_ = isPlaying;
    }

    double getBpm()       const noexcept { return bpm_;       }
    bool   getIsPlaying() const noexcept { return isPlaying_; }

    // ── Sub-engine accessors ──────────────────────────────────────────────
    SynthEngine&   getSynthEngine()   { return *synthEngine_;   }
    SamplerEngine& getSamplerEngine() { return *samplerEngine_; }
    DrumEngine&    getDrumEngine()    { return *drumEngine_;     }
    MixerEngine&   getMixer()         { return *mixerEngine_;   }
    MixerEngine&   getMixerEngine()   { return *mixerEngine_;   }
    FXChain&       getFXChain()       { return *fxChain_;        }

    // ── Metering (thread-safe, polled by UI timer) ────────────────────────
    float getMasterPeakL() const { return masterPeakL_.load(); }
    float getMasterPeakR() const { return masterPeakR_.load(); }

    double getSampleRate()  const { return sampleRate_; }
    int    getBlockSize()   const { return blockSize_;   }

private:
    NoctraProcessor& owner_;

    std::unique_ptr<SynthEngine>   synthEngine_;
    std::unique_ptr<SamplerEngine> samplerEngine_;
    std::unique_ptr<DrumEngine>    drumEngine_;
    std::unique_ptr<MixerEngine>   mixerEngine_;
    std::unique_ptr<FXChain>       fxChain_;

    double sampleRate_{ 44100.0 };
    int    blockSize_ { 512 };

    // Transport state — updated each block by NoctraProcessor
    double bpm_       { 120.0 };
    bool   isPlaying_ { false };

    std::atomic<float> masterPeakL_{ 0.0f };
    std::atomic<float> masterPeakR_{ 0.0f };

    // ERROR 8a FIX: pre-allocated source buffers (one per mixer channel).
    // Sized to maxBlockSize in prepare() — no alloc in process().
    // Index mapping matches MixerEngine::ChannelIndex (Synth=0, Sampler=1, Drums=2, External=3).
    static constexpr int kNumMixChannels = 4;
    std::array<juce::AudioBuffer<float>, kNumMixChannels> mixSources_;
};
