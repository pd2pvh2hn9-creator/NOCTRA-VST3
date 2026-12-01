#include "DrumEngine.h"
#include "Core/NoctraProcessor.h"

DrumEngine::DrumEngine() = default;

void DrumEngine::prepare(double sampleRate, int blockSize, NoctraProcessor* proc) noexcept
{
    sequencer_.prepare(sampleRate);
    sampler_.prepare(sampleRate, blockSize, proc);
}

void DrumEngine::process(juce::AudioBuffer<float>& buffer, double bpm, bool isPlaying) noexcept
{
    const int ns = buffer.getNumSamples();

    // Run sequencer — convert step hits to sampler note-ons
    sequencer_.processBlock(ns, bpm, isPlaying,
        [this](int /*sampleOffset*/, int trackIndex, uint8_t velocity)
        {
            int midiNote = sequencer_.getTrack(trackIndex).midiNote;
            sampler_.noteOn(midiNote, velocity);
        });

    // Run sampler to produce audio
    sampler_.process(buffer);
}

void DrumEngine::noteOn(int midiNote, int velocity) noexcept
{
    sampler_.noteOn(midiNote, velocity);
}

void DrumEngine::noteOff(int midiNote) noexcept
{
    sampler_.noteOff(midiNote);
}

void DrumEngine::allNotesOff() noexcept
{
    sampler_.releaseResources();
}

void DrumEngine::releaseResources() noexcept
{
    sampler_.releaseResources();
}
