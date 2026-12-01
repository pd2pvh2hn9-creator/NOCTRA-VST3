#pragma once
#include "NoctraPanel.h"
#include "../../Components/StepGrid.h"

class DrumsPanel : public NoctraPanel, private juce::Timer
{
public:
    explicit DrumsPanel(NoctraProcessor& proc);
    ~DrumsPanel() override;

    void paint(juce::Graphics& g)  override;
    void resized()                 override;
    void onShow()                  override;

private:
    StepGrid stepGrid_;

    juce::Slider swingSlider_;
    juce::Label  swingLabel_;
    juce::Label  titleLabel_;

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DrumsPanel)
};
