#pragma once
#include "NoctraPanel.h"
class VocalPanel : public NoctraPanel
{
public:
    explicit VocalPanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
private:
    juce::Label label_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VocalPanel)
};
