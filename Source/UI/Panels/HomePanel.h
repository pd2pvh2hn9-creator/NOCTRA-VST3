#pragma once
#include "NoctraPanel.h"

/**
 * HomePanel — landing page: Beat DNA sliders + quick-launch buttons.
 * Phase 1: placeholder with label. Phase 2: full Beat DNA UI.
 */
class HomePanel : public NoctraPanel
{
public:
    explicit HomePanel(NoctraProcessor& proc);
    ~HomePanel() override = default;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void onShow() override;

private:
    juce::Label titleLabel_;
    juce::Label subtitleLabel_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HomePanel)
};
