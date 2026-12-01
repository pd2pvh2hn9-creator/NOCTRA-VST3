#pragma once
#include <JuceHeader.h>
#include "Voice.h"
#include <array>

class NoctraProcessor;

/**
 * SynthEngine — 16-voice polyphonic synthesiser.
 * Voice allocation uses oldest-note stealing.
 * Called from AudioEngine::process() on the audio thread.
 */
class SynthEngine
{
public:
    static constexpr int kMaxVoices = 16;

    SynthEngine() = default;
    ~SynthEngine() = default;

    void prepare(double sampleRate, int blockSize, NoctraProcessor* proc) noexcept;
    void process(juce::AudioBuffer<float>& buffer, const juce::MidiBuffer& midi) noexcept;
    void releaseResources() noexcept;

    // Called from MidiEngine
    void noteOn (int channel, int midiNote, int velocity, int sampleOffset) noexcept;
    void noteOff(int channel, int midiNote, int velocity, int sampleOffset) noexcept;
    void allNotesOff() noexcept;
    void setPitchBend(float semitones) noexcept;   // ±semitones
    void setModWheel(float normalised) noexcept;    // 0..1

    // Thread-safe metering
    float getPeakL() const noexcept { return peakL_.load(std::memory_order_relaxed); }
    float getPeakR() const noexcept { return peakR_.load(std::memory_order_relaxed); }

private:
    Voice* findFreeVoice()  noexcept;
    Voice* findOldestVoice() noexcept;
    Voice* stealVoice()     noexcept;

    std::array<Voice, kMaxVoices> voices_;
    int   voiceAges_[kMaxVoices] = {};   // monotonic counter per voice
    int   voiceNotes_[kMaxVoices] = {};  // which MIDI note each voice is playing
    int   ageCounter_ = 0;

    double sampleRate_  = 44100.0;
    int    blockSize_   = 512;
    NoctraProcessor* processor_ = nullptr;

    std::atomic<float> peakL_{ 0.f }, peakR_{ 0.f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthEngine)
};
