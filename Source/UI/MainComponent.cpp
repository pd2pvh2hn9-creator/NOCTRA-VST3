#include "MainComponent.h"
#include "Core/NoctraProcessor.h"
#include "UI/LookAndFeel/NoctraLookAndFeel.h"
#include "Panels/HomePanel.h"
#include "Panels/SynthPanel.h"
#include "Panels/DrumsPanel.h"
#include "Panels/MelodyPanel.h"
#include "Panels/BassPanel.h"
#include "Panels/VocalPanel.h"
#include "Panels/FXPanel.h"
#include "Panels/ArrangePanel.h"
#include "Panels/MixPanel.h"
#include "Panels/BrowserPanel.h"

MainComponent::MainComponent(NoctraProcessor& processor)
    : processor_(processor),
      topBar_(processor),
      transportBar_(processor),
      soundBrowser_(processor)
{
    addAndMakeVisible(topBar_);
    addAndMakeVisible(navSidebar_);
    addAndMakeVisible(transportBar_);
    addAndMakeVisible(soundBrowser_);

    buildPanels();

    navSidebar_.onPageChanged = [this](int page) { showPanel(page); };

    showPanel(NavSidebar::Page::Home);
}

MainComponent::~MainComponent() = default;

void MainComponent::buildPanels()
{
    panels_[NavSidebar::Home]       = std::make_unique<HomePanel>(processor_);
    panels_[NavSidebar::Instrument] = std::make_unique<SynthPanel>(processor_);
    panels_[NavSidebar::Drums]      = std::make_unique<DrumsPanel>(processor_);
    panels_[NavSidebar::Melody]     = std::make_unique<MelodyPanel>(processor_);
    panels_[NavSidebar::Bass808]    = std::make_unique<BassPanel>(processor_);
    panels_[NavSidebar::Vocal]      = std::make_unique<VocalPanel>(processor_);
    panels_[NavSidebar::FX]         = std::make_unique<FXPanel>(processor_);
    panels_[NavSidebar::Arrange]    = std::make_unique<ArrangePanel>(processor_);
    panels_[NavSidebar::Mix]        = std::make_unique<MixPanel>(processor_);
    panels_[NavSidebar::Browser]    = std::make_unique<BrowserPanel>(processor_);

    for (auto& p : panels_)
    {
        addChildComponent(*p);
    }
}

void MainComponent::showPanel(int pageIndex)
{
    if (pageIndex < 0 || pageIndex >= (int)panels_.size()) return;

    if (panels_[currentPage_])
    {
        panels_[currentPage_]->setVisible(false);
    }

    currentPage_ = pageIndex;
    navSidebar_.setActivePage(pageIndex);

    if (panels_[currentPage_])
    {
        panels_[currentPage_]->setVisible(true);
        panels_[currentPage_]->onShow();
    }

    resized(); // recalculate panel bounds
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(NoctraLookAndFeel::Colours::background);
}

void MainComponent::resized()
{
    const int W      = getWidth();
    const int H      = getHeight();
    const int topH   = TopBar::kHeight;       // 65
    const int botH   = TransportBar::kHeight; // 65
    const int navW   = NavSidebar::kWidth;    // 125
    const int brwW   = kBrowserWidth;         // 295

    // Fixed bars (full width)
    topBar_       .setBounds(0,        0,        W,    topH);
    transportBar_ .setBounds(0,        H - botH, W,    botH);

    // NavSidebar: left column
    navSidebar_   .setBounds(0,        topH,     navW, H - topH - botH);

    // SoundBrowser: right column
    soundBrowser_ .setBounds(W - brwW, topH,     brwW, H - topH - botH);

    // Central panel area: between nav and browser
    juce::Rectangle<int> panelArea(navW, topH, W - navW - brwW, H - topH - botH);

    for (auto& p : panels_)
        if (p) p->setBounds(panelArea);
}
