#pragma once
#include <JuceHeader.h>

class NoctraProcessor;

/**
 * StepGrid — interactive 8×16 step sequencer grid UI.
 * Clicking a cell toggles the step on/off.
 * Redraws active step highlight during playback.
 */
class StepGrid : public juce::Component
{
public:
    explicit StepGrid(NoctraProcessor& proc);
    ~StepGrid() override = default;

    void paint(juce::Graphics& g)       override;
    void resized()                       override;
    void mouseDown(const juce::MouseEvent& e) override;

    /** Update active step column highlight (called from timer). */
    void setPlaybackStep(int step) noexcept;

    static constexpr int kNumTracks = 8;
    static constexpr int kNumSteps  = 16;

private:
    NoctraProcessor& processor_;
    int  activeStep_ = -1;

    juce::Rectangle<int> cellBounds(int track, int step) const noexcept;

    // Track labels
    static const char* kTrackNames[];

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StepGrid)
};
