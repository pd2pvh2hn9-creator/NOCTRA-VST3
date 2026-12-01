#pragma once
#include <JuceHeader.h>

class AudioEngine;

// ─── MidiEngine ───────────────────────────────────────────────────────────────
// Called from the audio thread only.
// Routes incoming MIDI events to the correct sub-engine:
//   MIDI ch 1-9  → SynthEngine  (melodic / bass)
//   MIDI ch 10   → DrumEngine   (GM-style mapping)
//   All channels → global pitch-bend / mod-wheel handling

class MidiEngine
{
public:
    explicit MidiEngine(AudioEngine& engine);

    // Call once from prepareToPlay.
    void prepare(double sampleRate, int blockSize);

    // Call at the beginning of every processBlock.
    // Processes each event and routes it to sub-engines.
    void processBlock(juce::MidiBuffer& midiBuffer, int numSamples);

    // Utility: MIDI note number → Hz
    static float midiNoteToHz(int note, float pitchBendSemitones = 0.0f);

    // Global pitch-bend state (±2 semitones by default)
    float getPitchBendSemitones() const { return pitchBendSemitones_.load(); }
    float getModWheel()           const { return modWheel_.load(); }

private:
    AudioEngine& audioEngine_;

    std::atomic<float> pitchBendSemitones_{ 0.0f };
    std::atomic<float> modWheel_{ 0.0f };

    int pitchBendRange_{ 2 }; // semitones

    void handleNoteOn (int ch, int note, int velocity, int sampleOffset);
    void handleNoteOff(int ch, int note,              int sampleOffset);
    void handleCC     (int ch, int cc,  int value);
    void handlePitchBend(int ch, int lsb, int msb);
};
