#pragma once
#include "NoctraPanel.h"

/** Phase 1 stub — Phase 2: 808 bass lab with pitch glide, pattern draw */
class BassPanel : public NoctraPanel
{
public:
    explicit BassPanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
private:
    juce::Label label_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BassPanel)
};
