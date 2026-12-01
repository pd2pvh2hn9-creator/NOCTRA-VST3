#pragma once
#include <JuceHeader.h>

// ─── NavSidebar ───────────────────────────────────────────────────────────────
// 125-px wide vertical navigation strip with icon + text label per item.

class NavSidebar : public juce::Component
{
public:
    static constexpr int kWidth = 125;

    // Page indices — must match the panel order in MainComponent.
    enum Page : int
    {
        Home = 0,
        Instrument,
        Drums,
        Melody,
        Bass808,
        Vocal,
        FX,
        Arrange,
        Mix,
        Browser,
        _Count
    };

    std::function<void(int)> onPageChanged;

    NavSidebar();

    void setActivePage(int page);
    int  getActivePage() const { return activePage_; }

    void paint(juce::Graphics& g) override;
    void resized() override;
    void mouseUp(const juce::MouseEvent& e) override;

private:
    int activePage_{ Home };

    struct NavItem { juce::String label; };
    std::array<NavItem, Page::_Count> items_;

    int itemHeight() const { return getHeight() / Page::_Count; }
    juce::Rectangle<int> itemRect(int idx) const;
    void drawItem(juce::Graphics& g, int idx) const;
    void drawNavIcon(juce::Graphics& g, int page, juce::Rectangle<float> area, bool active) const;
};
