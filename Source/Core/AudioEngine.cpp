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

    juce::dsp::ProcessSpec spec{ sampleRate,
                                 static_cast<juce::uint32>(maxBlockSize),
                                 2u };

    synthEngine_  ->prepare(spec);
    samplerEngine_->prepare(spec);
    drumEngine_   ->prepare(spec);
    mixerEngine_  ->prepare(spec);
    fxChain_      ->prepare(spec);

    synthBuf_  .setSize(2, maxBlockSize, false, true, true);
    samplerBuf_.setSize(2, maxBlockSize, false, true, true);
    drumBuf_   .setSize(2, maxBlockSize, false, true, true);
}

void AudioEngine::process(juce::AudioBuffer<float>& outputBuffer,
                          juce::MidiBuffer&         /*midi*/)
{
    const int numSamples = outputBuffer.getNumSamples();
    outputBuffer.clear();

    // ── Synth ─────────────────────────────────────────────────────────────
    synthBuf_.setSize(2, numSamples, false, false, true);
    synthBuf_.clear();
    synthEngine_->process(synthBuf_);

    // ── Sampler ───────────────────────────────────────────────────────────
    samplerBuf_.setSize(2, numSamples, false, false, true);
    samplerBuf_.clear();
    samplerEngine_->process(samplerBuf_);

    // ── Drums ─────────────────────────────────────────────────────────────
    drumBuf_.setSize(2, numSamples, false, false, true);
    drumBuf_.clear();
    drumEngine_->process(drumBuf_);

    // ── Sum into output ───────────────────────────────────────────────────
    for (int ch = 0; ch < 2; ++ch)
    {
        outputBuffer.addFrom(ch, 0, synthBuf_,   ch, 0, numSamples);
        outputBuffer.addFrom(ch, 0, samplerBuf_, ch, 0, numSamples);
        outputBuffer.addFrom(ch, 0, drumBuf_,    ch, 0, numSamples);
    }

    // ── Master FX (global reverb / delay) ─────────────────────────────────
    fxChain_->process(outputBuffer);

    // ── Mixer (level / pan / channel strips) ──────────────────────────────
    mixerEngine_->processMaster(outputBuffer);

    // ── Metering ─────────────────────────────────────────────────────────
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
