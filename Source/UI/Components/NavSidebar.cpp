#include "NavSidebar.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

NavSidebar::NavSidebar()
{
    // Label | Unicode-ish ASCII icon (replaced with real SVGs in Phase 9)
    items_[Home]       = { "Home",    "\xE2\x8C\x82" }; // ⌂
    items_[Instrument] = { "Synth",   "\xE2\x99\xAA" }; // ♪
    items_[Drums]      = { "Drums",   "\xE2\x96\xA3" }; // ▣
    items_[Melody]     = { "Melody",  "\xE2\x99\xAB" }; // ♫
    items_[Bass808]    = { "Bass",    "\xE2\x96\xBC" }; // ▼
    items_[Vocal]      = { "Vocal",   "\xF0\x9F\x8E\xA4" }; // 🎤
    items_[FX]         = { "FX",      "\xE2\x9C\xA8" }; // ✨
    items_[Arrange]    = { "Arrange", "\xE2\x96\xA4" }; // ▤
    items_[Mix]        = { "Mix",     "\xE2\x96\xA5" }; // ▥
    items_[Browser]    = { "Library", "\xF0\x9F\x93\x82" }; // 📂
}

void NavSidebar::setActivePage(int page)
{
    if (page == activePage_) return;
    activePage_ = page;
    repaint();
}

juce::Rectangle<int> NavSidebar::itemRect(int idx) const
{
    const int itemH = kWidth; // square items
    return { 0, idx * itemH, kWidth, itemH };
}

void NavSidebar::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Background
    g.fillAll(C::background);

    // Top NOCTRA logo text (vertical)
    g.setColour(C::accent);
    g.setFont(NoctraLookAndFeel::getDefaultFont(10.0f).withStyle(juce::Font::bold));
    g.drawText("N", 0, 4, kWidth, 16, juce::Justification::centred);

    // Separator line
    g.setColour(C::border);
    g.drawLine(0.0f, 24.0f, (float)kWidth, 24.0f, 1.0f);

    for (int i = 0; i < Page::_Count; ++i)
    {
        bool active = (i == activePage_);
        auto r = itemRect(i).translated(0, 28); // offset after logo

        // Active tab indicator strip (left edge)
        if (active)
        {
            g.setColour(C::accent);
            g.fillRect(0, r.getY(), 3, r.getHeight());
            g.setColour(C::navActive.withAlpha(0.25f));
            g.fillRect(r);
        }

        drawIcon(g, items_[i].icon, r, active);

        // Label
        g.setFont(NoctraLookAndFeel::getDefaultFont(9.0f));
        g.setColour(active ? C::textPrimary : C::textDim);
        g.drawText(items_[i].label, r.getX(), r.getBottom() - 14,
                   r.getWidth(), 13, juce::Justification::centred);
    }
}

void NavSidebar::drawIcon(juce::Graphics& g, const juce::String& /*icon*/,
                           juce::Rectangle<int> bounds, bool active) const
{
    using C = NoctraLookAndFeel::Colours;
    // Placeholder: draw a simple coloured circle for now.
    // Phase 9: replace with SVG icon drawables.
    const float sz   = 20.0f;
    const float cx   = bounds.getCentreX();
    const float cy   = bounds.getY() + 20.0f;

    g.setColour(active ? C::accent : C::textDim.withAlpha(0.5f));
    g.fillEllipse(cx - sz * 0.5f, cy - sz * 0.5f, sz, sz);

    if (active)
    {
        g.setColour(C::textPrimary);
        g.drawEllipse(cx - sz * 0.5f - 2, cy - sz * 0.5f - 2, sz + 4, sz + 4, 1.5f);
    }
}

void NavSidebar::resized()
{
    // Items are painted in paint() using fixed geometry.
}

void NavSidebar::mouseUp(const juce::MouseEvent& e)
{
    const int clickedY = e.getPosition().getY() - 28;
    if (clickedY < 0) return;

    const int idx = clickedY / kWidth;
    if (idx < 0 || idx >= Page::_Count) return;

    activePage_ = idx;
    repaint();
    if (onPageChanged) onPageChanged(idx);
}
