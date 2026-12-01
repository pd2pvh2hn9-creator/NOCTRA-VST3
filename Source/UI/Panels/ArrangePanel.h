#pragma once
#include "NoctraPanel.h"
class ArrangePanel : public NoctraPanel
{
public:
    explicit ArrangePanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
    void onShow()  override;
private:
    juce::TextButton addSectionBtn_{ "Add Section" };
    juce::ListBox    sectionList_;
    juce::Label      titleLabel_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ArrangePanel)
};
