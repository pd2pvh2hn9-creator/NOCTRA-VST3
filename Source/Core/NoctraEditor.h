#pragma once
#include <JuceHeader.h>

class NoctraProcessor;
class MainComponent;

// ─── NoctraEditor ────────────────────────────────────────────────────────────
// The AudioProcessorEditor root. Contains MainComponent which owns all UI.
// Window size: 1400 × 820 (fixed for now; resizable in Phase 9).

class NoctraEditor final : public juce::AudioProcessorEditor
{
public:
    static constexpr int kWidth  = 1456;
    static constexpr int kHeight = 820;

    explicit NoctraEditor(NoctraProcessor& p);
    ~NoctraEditor() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    NoctraProcessor& processor_;
    std::unique_ptr<MainComponent> mainComponent_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NoctraEditor)
};
