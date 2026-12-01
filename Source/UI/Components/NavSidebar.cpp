#include "NavSidebar.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

NavSidebar::NavSidebar()
{
    items_[Home]       = { "Home" };
    items_[Instrument] = { "Instrument" };
    items_[Drums]      = { "Drums" };
    items_[Melody]     = { "Melody" };
    items_[Bass808]    = { "Bass & 808" };
    items_[Vocal]      = { "Vocal" };
    items_[FX]         = { "FX" };
    items_[Arrange]    = { "Arrange" };
    items_[Mix]        = { "Mix" };
    items_[Browser]    = { "Browser" };
}

void NavSidebar::setActivePage(int page)
{
    if (page == activePage_) return;
    activePage_ = page;
    repaint();
}

juce::Rectangle<int> NavSidebar::itemRect(int idx) const
{
    const int h = itemHeight();
    return { 0, idx * h, kWidth, h };
}

void NavSidebar::paint(juce::Graphics& g)
{
    using C = NoctraLookAndFeel::Colours;

    // Background
    g.fillAll(juce::Colour(0xFF0A0315));

    // Right border line
    g.setColour(C::border);
    g.drawLine((float)getWidth() - 1.0f, 0.0f,
               (float)getWidth() - 1.0f, (float)getHeight(), 1.0f);

    for (int i = 0; i < Page::_Count; ++i)
        drawItem(g, i);
}

void NavSidebar::drawItem(juce::Graphics& g, int idx) const
{
    using C = NoctraLookAndFeel::Colours;
    const bool active = (idx == activePage_);
    auto r = itemRect(idx);

    // Active item background
    if (active)
    {
        g.setColour(C::accent.withAlpha(0.18f));
        g.fillRect(r);

        // Purple left border stripe
        g.setColour(C::accent);
        g.fillRect(r.getX(), r.getY(), 3, r.getHeight());
    }

    // Icon area (top 55% of item)
    const int iconAreaH = (int)(r.getHeight() * 0.55f);
    juce::Rectangle<float> iconArea(
        (float)r.getX() + 4.0f,
        (float)r.getY() + 4.0f,
        (float)r.getWidth() - 8.0f,
        (float)iconAreaH - 4.0f);

    drawNavIcon(g, idx, iconArea, active);

    // Label
    g.setFont(NoctraLookAndFeel::getDefaultFont(10.5f));
    g.setColour(active ? C::textPrimary : C::textDim);
    juce::Rectangle<int> labelRect(r.getX(), r.getY() + iconAreaH, r.getWidth(), r.getHeight() - iconAreaH - 4);
    g.drawText(items_[idx].label, labelRect, juce::Justification::centredTop, false);
}

void NavSidebar::drawNavIcon(juce::Graphics& g, int page,
                              juce::Rectangle<float> area, bool active) const
{
    using C = NoctraLookAndFeel::Colours;
    const juce::Colour iconCol = active ? C::accent : C::textDim.withAlpha(0.6f);
    const float cx = area.getCentreX();
    const float cy = area.getCentreY() + 2.0f;

    g.setColour(iconCol);

    juce::Path p;
    switch (page)
    {
        case Home:
        {
            // House shape
            const float hw = 14.0f, hh = 12.0f;
            p.startNewSubPath(cx, cy - hh);
            p.lineTo(cx + hw, cy);
            p.lineTo(cx + hw * 0.7f, cy);
            p.lineTo(cx + hw * 0.7f, cy + hh);
            p.lineTo(cx - hw * 0.7f, cy + hh);
            p.lineTo(cx - hw * 0.7f, cy);
            p.lineTo(cx - hw, cy);
            p.closeSubPath();
            g.strokePath(p, juce::PathStrokeType(1.5f));
            // Door
            g.fillRect(cx - 4.0f, cy + 4.0f, 8.0f, hh - 4.0f);
            break;
        }
        case Instrument:
        {
            // Piano keys outline
            const float kw = 8.0f, kh = 16.0f, nk = 4.0f;
            for (int k = 0; k < (int)nk; ++k)
            {
                float x = cx - (nk * kw * 0.5f) + k * kw;
                g.drawRect(x, cy - kh * 0.5f, kw - 1.0f, kh, 1.5f);
            }
            // Black key overlay
            g.fillRect(cx - kw + 2.0f, cy - kh * 0.5f - 1.0f, kw - 4.0f, kh * 0.6f);
            break;
        }
        case Drums:
        {
            // Circle + cross for drum
            const float r = 10.0f;
            g.drawEllipse(cx - r, cy - r * 0.6f, r * 2, r * 1.2f, 1.5f);
            g.drawLine(cx - r * 1.3f, cy - r, cx - r * 0.1f, cy, 1.5f);
            g.drawLine(cx + r * 1.3f, cy - r, cx + r * 0.1f, cy, 1.5f);
            break;
        }
        case Melody:
        {
            // Music note
            const float nh = 14.0f;
            g.fillEllipse(cx - 5.0f, cy + nh * 0.3f, 10.0f, 7.0f);
            g.fillRect(cx + 4.0f, cy - nh * 0.5f, 2.0f, nh);
            g.fillRect(cx + 4.0f, cy - nh * 0.5f, 10.0f, 2.0f);
            break;
        }
        case Bass808:
        {
            // Bass clef-like: circle + lines
            g.fillEllipse(cx - 6.0f, cy - 4.0f, 12.0f, 8.0f);
            g.fillRect(cx - 8.0f, cy + 6.0f, 16.0f, 2.0f);
            g.fillRect(cx - 5.0f, cy + 10.0f, 10.0f, 2.0f);
            break;
        }
        case Vocal:
        {
            // Microphone
            const float mh = 12.0f, mw = 7.0f;
            g.drawRoundedRectangle(cx - mw * 0.5f, cy - mh, mw, mh, 3.0f, 1.5f);
            g.drawLine(cx, cy, cx, cy + 6.0f, 1.5f);
            p.addArc(cx - 10.0f, cy - 3.0f, 20.0f, 10.0f,
                     juce::MathConstants<float>::pi,
                     juce::MathConstants<float>::twoPi, true);
            g.strokePath(p, juce::PathStrokeType(1.5f));
            break;
        }
        case FX:
        {
            // Three stars / sparkles
            for (int s = 0; s < 3; ++s)
            {
                float sx = cx + (s - 1) * 10.0f;
                float sy = cy + (s == 1 ? -4.0f : 2.0f);
                float sr = s == 1 ? 5.0f : 3.5f;
                g.fillEllipse(sx - 1.5f, sy - sr, 3.0f, sr * 2);
                g.fillEllipse(sx - sr, sy - 1.5f, sr * 2, 3.0f);
            }
            break;
        }
        case Arrange:
        {
            // Grid of rectangles
            for (int row = 0; row < 3; ++row)
                for (int col = 0; col < 3; ++col)
                {
                    float x = cx - 12.0f + col * 10.0f;
                    float y = cy - 10.0f + row * 8.0f;
                    if (row == 0 && col == 1) continue;
                    g.fillRect(x, y, 7.0f, 5.0f);
                }
            break;
        }
        case Mix:
        {
            // Three vertical faders
            for (int f = 0; f < 3; ++f)
            {
                float fx = cx - 12.0f + f * 12.0f;
                float fh = 18.0f;
                g.fillRect(fx + 2.0f, cy - fh * 0.5f, 2.0f, fh);
                float thumbY = cy - fh * 0.3f + f * 4.0f;
                g.fillRoundedRectangle(fx - 1.0f, thumbY - 3.0f, 8.0f, 6.0f, 2.0f);
            }
            break;
        }
        case Browser:
        {
            // Folder icon
            p.addRoundedRectangle(cx - 12.0f, cy - 5.0f, 24.0f, 15.0f, 2.0f);
            p.addRoundedRectangle(cx - 12.0f, cy - 10.0f, 12.0f, 7.0f, 2.0f);
            g.fillPath(p);
            break;
        }
        default:
        {
            g.fillEllipse(cx - 8.0f, cy - 8.0f, 16.0f, 16.0f);
            break;
        }
    }
}

void NavSidebar::resized() {}

void NavSidebar::mouseUp(const juce::MouseEvent& e)
{
    const int h = itemHeight();
    if (h <= 0) return;

    const int idx = e.getPosition().getY() / h;
    if (idx < 0 || idx >= Page::_Count) return;

    activePage_ = idx;
    repaint();
    if (onPageChanged) onPageChanged(idx);
}
