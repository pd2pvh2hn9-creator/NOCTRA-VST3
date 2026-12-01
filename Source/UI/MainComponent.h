#pragma once
#include <JuceHeader.h>
#include "Components/NavSidebar.h"
#include "Components/TopBar.h"
#include "Components/TransportBar.h"
#include "Components/SoundBrowser.h"

class NoctraProcessor;

// Panel base
class NoctraPanel : public juce::Component
{
public:
    virtual ~NoctraPanel() = default;
    virtual void panelBecameVisible() {}
    virtual void panelBecameHidden()  {}
};

// ─── MainComponent ─────────────────────────────────────────────────────────────
// Root UI component. Manages:
//   - TopBar, NavSidebar, TransportBar (always visible)
//   - SoundBrowser (always-visible right panel)
//   - Active panel swap (Home / Instrument / Drums / …)

class MainComponent : public juce::Component
{
public:
    static constexpr int kBrowserWidth = 280;

    explicit MainComponent(NoctraProcessor& processor);
    ~MainComponent() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    void showPanel(int pageIndex);

private:
    NoctraProcessor& processor_;

    // ── Fixed UI ─────────────────────────────────────────────────────────
    TopBar           topBar_;
    NavSidebar       navSidebar_;
    TransportBar     transportBar_;
    SoundBrowser     soundBrowser_;

    // ── Swappable panels ─────────────────────────────────────────────────
    std::array<std::unique_ptr<NoctraPanel>, NavSidebar::Page::_Count> panels_;
    int currentPage_{ NavSidebar::Page::Home };

    void buildPanels();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
