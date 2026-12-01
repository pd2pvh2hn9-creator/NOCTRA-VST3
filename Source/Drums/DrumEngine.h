#pragma once
#include <JuceHeader.h>
#include "StepSequencer.h"
#include "../Sampler/SamplerEngine.h"

class NoctraProcessor;

/**
 * DrumEngine — combines StepSequencer + SamplerEngine.
 * Step hits are routed to SamplerEngine pads via MIDI note.
 * Also handles direct MIDI note-ons from channel 10.
 */
class DrumEngine
{
public:
    DrumEngine();
    ~DrumEngine() = default;

    void prepare(double sampleRate, int blockSize, NoctraProcessor* proc) noexcept;
    void process(juce::AudioBuffer<float>& buffer, double bpm, bool isPlaying) noexcept;
    void releaseResources() noexcept;

    // Direct MIDI trigger (from channel 10)
    void noteOn (int midiNote, int velocity) noexcept;
    void noteOff(int midiNote)               noexcept;
    void allNotesOff()                       noexcept;

    StepSequencer& getSequencer() noexcept { return sequencer_; }
    SamplerEngine& getSampler()   noexcept { return sampler_;   }

    void setSwing(float amount) noexcept { sequencer_.setSwing(amount); }

private:
    StepSequencer sequencer_;
    SamplerEngine sampler_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrumEngine)
};
