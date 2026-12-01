#pragma once
#include "NoctraPanel.h"

/** Phase 1 stub — Phase 2: piano roll + chord suggestion engine */
class MelodyPanel : public NoctraPanel
{
public:
    explicit MelodyPanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
private:
    juce::Label label_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MelodyPanel)
};
