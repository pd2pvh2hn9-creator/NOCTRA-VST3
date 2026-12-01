#include "SynthEngine.h"
#include "Core/NoctraProcessor.h"

void SynthEngine::releaseResources() noexcept
{
    allNotesOff();
}

void SynthEngine::prepare(double sampleRate, int blockSize, NoctraProcessor* proc) noexcept
{
    sampleRate_ = sampleRate;
    blockSize_  = blockSize;
    processor_  = proc;

    for (int i = 0; i < kMaxVoices; ++i)
    {
        voices_[i].prepare(sampleRate, proc);
        voiceAges_[i]  = 0;
        voiceNotes_[i] = -1;
    }
}

void SynthEngine::process(juce::AudioBuffer<float>& buffer,
                          const juce::MidiBuffer& /*midi*/) noexcept
{
    // Sync parameters for all active voices once per block
    for (auto& v : voices_)
        if (v.isActive())
            v.syncParameters();

    auto* L = buffer.getWritePointer(0);
    auto* R = buffer.getWritePointer(1);
    const int numSamples = buffer.getNumSamples();

    float maxL = 0.f, maxR = 0.f;

    for (int s = 0; s < numSamples; ++s)
    {
        float sumL = 0.f, sumR = 0.f;

        for (auto& v : voices_)
            if (v.isActive())
                v.processSample(sumL, sumR);

        L[s] += sumL;
        R[s] += sumR;

        maxL = std::max(maxL, std::abs(sumL));
        maxR = std::max(maxR, std::abs(sumR));
    }

    // Smooth peak decay: retain previous peak if louder
    float prevL = peakL_.load(std::memory_order_relaxed);
    float prevR = peakR_.load(std::memory_order_relaxed);
    peakL_.store(std::max(maxL, prevL * 0.9995f), std::memory_order_relaxed);
    peakR_.store(std::max(maxR, prevR * 0.9995f), std::memory_order_relaxed);
}

void SynthEngine::noteOn(int /*channel*/, int midiNote, int velocity, int sampleOffset) noexcept
{
    // If the note is already playing, retrigger it
    for (int i = 0; i < kMaxVoices; ++i)
    {
        if (voiceNotes_[i] == midiNote && voices_[i].isActive())
        {
            float hz = static_cast<float>(
                440.0 * std::pow(2.0, (midiNote - 69) / 12.0));
            voices_[i].noteOn(midiNote, velocity, hz, sampleOffset);
            voiceAges_[i] = ++ageCounter_;
            return;
        }
    }

    Voice* v = findFreeVoice();
    if (!v) v = stealVoice();
    if (!v) return;

    int idx = static_cast<int>(v - voices_.data());
    voiceNotes_[idx] = midiNote;
    voiceAges_[idx]  = ++ageCounter_;

    float hz = static_cast<float>(440.0 * std::pow(2.0, (midiNote - 69) / 12.0));
    v->noteOn(midiNote, velocity, hz, sampleOffset);
}

void SynthEngine::noteOff(int /*channel*/, int midiNote, int /*velocity*/, int sampleOffset) noexcept
{
    for (int i = 0; i < kMaxVoices; ++i)
    {
        if (voiceNotes_[i] == midiNote && voices_[i].isActive())
        {
            voices_[i].noteOff(sampleOffset);
            voiceNotes_[i] = -1;
        }
    }
}

void SynthEngine::allNotesOff() noexcept
{
    for (int i = 0; i < kMaxVoices; ++i)
    {
        voices_[i].allNotesOff();
        voiceNotes_[i] = -1;
        voiceAges_[i]  = 0;
    }
}

void SynthEngine::setPitchBend(float /*semitones*/) noexcept
{
    // TODO Phase 2: apply pitch bend per voice
}

void SynthEngine::setModWheel(float /*normalised*/) noexcept
{
    // TODO Phase 2: route to ModMatrix ModWheel source
}

// ─── Private helpers ──────────────────────────────────────────────────────────

Voice* SynthEngine::findFreeVoice() noexcept
{
    for (int i = 0; i < kMaxVoices; ++i)
        if (!voices_[i].isActive())
            return &voices_[i];
    return nullptr;
}

Voice* SynthEngine::findOldestVoice() noexcept
{
    int oldest = INT_MAX;
    Voice* result = nullptr;
    for (int i = 0; i < kMaxVoices; ++i)
    {
        if (voices_[i].isActive() && voiceAges_[i] < oldest)
        {
            oldest = voiceAges_[i];
            result = &voices_[i];
        }
    }
    return result;
}

Voice* SynthEngine::stealVoice() noexcept
{
    Voice* v = findOldestVoice();
    if (v)
    {
        int idx = static_cast<int>(v - voices_.data());
        v->allNotesOff();
        voiceNotes_[idx] = -1;
        voiceAges_[idx]  = 0;
    }
    return v;
}
