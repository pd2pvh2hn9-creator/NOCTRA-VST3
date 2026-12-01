#include "AudioEngine.h"
#include "NoctraProcessor.h"
#include "../Synth/SynthEngine.h"
#include "../Sampler/SamplerEngine.h"
#include "../Drums/DrumEngine.h"
#include "../Mixer/MixerEngine.h"
#include "../FX/FXChain.h"

AudioEngine::AudioEngine(NoctraProcessor& owner)
    : owner_(owner),
      synthEngine_   (std::make_unique<SynthEngine>()),
      samplerEngine_ (std::make_unique<SamplerEngine>()),
      drumEngine_    (std::make_unique<DrumEngine>()),
      mixerEngine_   (std::make_unique<MixerEngine>()),
      fxChain_       (std::make_unique<FXChain>())
{
}

AudioEngine::~AudioEngine() = default;

void AudioEngine::prepare(double sampleRate, int maxBlockSize)
{
    sampleRate_ = sampleRate;
    blockSize_  = maxBlockSize;

    synthEngine_  ->prepare(sampleRate, maxBlockSize, &owner_);
    samplerEngine_->prepare(sampleRate, maxBlockSize, &owner_);
    drumEngine_   ->prepare(sampleRate, maxBlockSize, &owner_);
    mixerEngine_  ->prepare(sampleRate, maxBlockSize);
    fxChain_      ->prepare(sampleRate, maxBlockSize);

    // ERROR 8a FIX: allocate all source buffers to maxBlockSize once.
    // process() adjusts the logical sample count without reallocating.
    for (auto& buf : mixSources_)
        buf.setSize(2, maxBlockSize, false, true, true);
}

void AudioEngine::process(juce::AudioBuffer<float>& outputBuffer,
                          juce::MidiBuffer&         midi)
{
    const int numSamples = outputBuffer.getNumSamples();

    // ERROR 8a FIX: adjust logical size without reallocating (buffers pre-allocated
    // to maxBlockSize in prepare()). avoidReallocating=true → no heap alloc on audio thread.
    for (auto& buf : mixSources_)
    {
        buf.setSize(2, numSamples, false, false, /*avoidReallocating=*/true);
        buf.clear();
    }

    // ── Fill source channels (each sub-engine writes into its slot) ───────
    // Slot indices match MixerEngine::ChannelIndex: Synth=0, Sampler=1, Drums=2, External=3
    synthEngine_  ->process(mixSources_[0], midi);   // Synth
    samplerEngine_->process(mixSources_[1]);          // Sampler
    drumEngine_   ->process(mixSources_[2], bpm_, isPlaying_);  // Drums
    // mixSources_[3] (External) stays silent — no external input yet

    // ERROR 4 FIX: route all channels through per-channel strip + master bus.
    // This applies vol/pan for each channel, solo/mute, and master EQ.
    // Previously only processMaster() was called (master vol only).
    outputBuffer.clear();
    mixerEngine_->process(mixSources_, outputBuffer, &owner_);

    // ── Global FX on master mix (reverb / delay / chorus) ─────────────────
    fxChain_->process(outputBuffer, &owner_);

    // ── Metering ──────────────────────────────────────────────────────────
    masterPeakL_.store(outputBuffer.getMagnitude(0, 0, numSamples));
    masterPeakR_.store(outputBuffer.getMagnitude(1, 0, numSamples));
}

void AudioEngine::releaseResources()
{
    synthEngine_  ->releaseResources();
    samplerEngine_->releaseResources();
    drumEngine_   ->releaseResources();
    mixerEngine_  ->releaseResources();
    fxChain_      ->releaseResources();
}
