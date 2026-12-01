#pragma once
#include <JuceHeader.h>

// ─── NavSidebar ───────────────────────────────────────────────────────────────
// Vertical icon strip on the left edge.
// Clicking an icon calls onPageChanged(pageIndex).

class NavSidebar : public juce::Component
{
public:
    static constexpr int kWidth = 60;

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

    struct NavItem { juce::String label; juce::String icon; };
    std::array<NavItem, Page::_Count> items_;

    juce::Rectangle<int> itemRect(int idx) const;
    void drawIcon(juce::Graphics& g, const juce::String& icon,
                  juce::Rectangle<int> bounds, bool active) const;
};
