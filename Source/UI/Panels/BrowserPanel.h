#pragma once
#include "NoctraPanel.h"
class BrowserPanel : public NoctraPanel
{
public:
    explicit BrowserPanel(NoctraProcessor& proc);
    void paint(juce::Graphics& g) override;
    void resized() override;
    void onShow()  override;
private:
    juce::TextEditor searchBar_;
    juce::ListBox    fileList_;
    juce::Label      titleLabel_;
    juce::TextButton scanBtn_{ "Scan Folder..." };
    std::unique_ptr<juce::FileChooser> fileChooser_;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(BrowserPanel)
};
