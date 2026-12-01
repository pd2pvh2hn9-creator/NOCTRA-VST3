#include "SamplerEngine.h"
#include "Core/NoctraProcessor.h"

SamplerEngine::SamplerEngine() = default;

void SamplerEngine::releaseResources() noexcept
{
    for (auto& p : players_)
        p.noteOff();
}

void SamplerEngine::prepare(double sampleRate, int /*blockSize*/, NoctraProcessor* proc) noexcept
{
    sampleRate_ = sampleRate;
    processor_  = proc;

    for (int i = 0; i < kNumPads; ++i)
    {
        players_[i].prepare(sampleRate);
        players_[i].setRootNote(kBaseMidi + i);
        players_[i].setPlayMode(SamplePlayer::PlayMode::OneShot);
    }
}

void SamplerEngine::process(juce::AudioBuffer<float>& buffer) noexcept
{
    auto* L = buffer.getWritePointer(0);
    auto* R = buffer.getWritePointer(1);
    const int ns = buffer.getNumSamples();

    for (int s = 0; s < ns; ++s)
    {
        float sumL = 0.f, sumR = 0.f;
        for (auto& p : players_)
            if (p.isActive())
                p.processSample(sumL, sumR);
        L[s] += sumL;
        R[s] += sumR;
    }
}

void SamplerEngine::noteOn(int midiNote, int velocity) noexcept
{
    int pad = noteToPad(midiNote);
    if (pad >= 0 && pad < kNumPads)
        players_[pad].noteOn(midiNote, velocity / 127.0f);
}

void SamplerEngine::noteOff(int midiNote) noexcept
{
    int pad = noteToPad(midiNote);
    if (pad >= 0 && pad < kNumPads)
        players_[pad].noteOff();
}

void SamplerEngine::loadSampleForPad(int padIndex, const juce::File& file)
{
    if (padIndex < 0 || padIndex >= kNumPads) return;

    loader_.loadAsync(file, [this, padIndex](SampleLoader::LoadedSample loaded)
    {
        if (!loaded.success)
        {
            juce::Logger::writeToLog("SamplerEngine: failed to load pad " +
                juce::String(padIndex) + " — " + loaded.errorMessage);
            return;
        }
        auto shared = std::make_shared<SampleLoader::LoadedSample>(std::move(loaded));
        players_[padIndex].loadSample(shared);
    });
}

void SamplerEngine::setPadRootNote(int padIndex, int midiNote)
{
    if (padIndex >= 0 && padIndex < kNumPads)
        players_[padIndex].setRootNote(midiNote);
}

int SamplerEngine::noteToPad(int midiNote) const noexcept
{
    int pad = midiNote - kBaseMidi;
    return (pad >= 0 && pad < kNumPads) ? pad : -1;
}
