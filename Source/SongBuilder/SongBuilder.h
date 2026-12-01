#pragma once
#include <JuceHeader.h>
#include "Arrangement.h"

class NoctraProcessor;

/**
 * SongBuilder — manages the arrangement and communicates section changes.
 * Tracks host transport position (bar count) and fires section-change events.
 */
class SongBuilder
{
public:
    SongBuilder()  = default;
    ~SongBuilder() = default;

    void prepare(double sampleRate) noexcept;

    /**
     * Called from processBlock with current position info.
     * @param ppqPosition  current playhead position in beats
     * @param bpm          current BPM
     * @param isPlaying    transport state
     */
    void processBlock(double ppqPosition, double bpm,
                      bool isPlaying, NoctraProcessor* proc) noexcept;

    Arrangement&       getArrangement()       noexcept { return arrangement_; }
    const Arrangement& getArrangement() const noexcept { return arrangement_; }

    // Convenience: append a default section
    void appendSection(const juce::String& name, int bars = 4);

    juce::ValueTree toValueTree()   const;
    void fromValueTree(const juce::ValueTree& vt);

private:
    Arrangement arrangement_;
    double      sampleRate_      = 44100.0;
    double      lastPpqPosition_ = -1.0;
    double      ppqPerBar_       = 4.0;    // 4/4 assumed

    bool wasPlaying_ = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SongBuilder)
};
