#include "NoctraLookAndFeel.h"

// ─── Colour definitions ───────────────────────────────────────────────────────
const juce::Colour NoctraLookAndFeel::Colours::background      { 0xFF0D0520 };
const juce::Colour NoctraLookAndFeel::Colours::backgroundMid   { 0xFF1A0A35 };
const juce::Colour NoctraLookAndFeel::Colours::backgroundLight { 0xFF2D1B4E };
const juce::Colour NoctraLookAndFeel::Colours::panelBg         { 0xFF160830 };

const juce::Colour NoctraLookAndFeel::Colours::accent          { 0xFF7B2FBE };
const juce::Colour NoctraLookAndFeel::Colours::accentLight     { 0xFF9B59B6 };
const juce::Colour NoctraLookAndFeel::Colours::accentBright    { 0xFFBB8FCE };

const juce::Colour NoctraLookAndFeel::Colours::textPrimary     { 0xFFE8D5F5 };
const juce::Colour NoctraLookAndFeel::Colours::textSecondary   { 0xFF9B7FC2 };
const juce::Colour NoctraLookAndFeel::Colours::textDim         { 0xFF5D3F8A };

const juce::Colour NoctraLookAndFeel::Colours::gridLine        { 0xFF3D2065 };
const juce::Colour NoctraLookAndFeel::Colours::border          { 0xFF4A2880 };

const juce::Colour NoctraLookAndFeel::Colours::stepActive      { 0xFF8E44AD };
const juce::Colour NoctraLookAndFeel::Colours::stepInactive    { 0xFF2C1654 };
const juce::Colour NoctraLookAndFeel::Colours::stepAccent      { 0xFFBDC3F7 };

const juce::Colour NoctraLookAndFeel::Colours::navActive       { 0xFF7B2FBE };
const juce::Colour NoctraLookAndFeel::Colours::navInactive     { 0xFF0D0520 };

const juce::Colour NoctraLookAndFeel::Colours::knobTrack       { 0xFF3D2065 };
const juce::Colour NoctraLookAndFeel::Colours::knobFill        { 0xFF7B2FBE };

const juce::Colour NoctraLookAndFeel::Colours::meterGreen      { 0xFF27AE60 };
const juce::Colour NoctraLookAndFeel::Colours::meterYellow     { 0xFFF39C12 };
const juce::Colour NoctraLookAndFeel::Colours::meterRed        { 0xFFE74C3C };

const juce::Colour NoctraLookAndFeel::Colours::faderTrack      { 0xFF2D1B4E };
const juce::Colour NoctraLookAndFeel::Colours::faderThumb      { 0xFF9B59B6 };

const juce::Colour NoctraLookAndFeel::Colours::buttonNormal    { 0xFF2D1B4E };
const juce::Colour NoctraLookAndFeel::Colours::buttonHover     { 0xFF3D2F6E };
const juce::Colour NoctraLookAndFeel::Colours::buttonActive    { 0xFF7B2FBE };
const juce::Colour NoctraLookAndFeel::Colours::buttonText      { 0xFFE8D5F5 };

// ─── Singleton ────────────────────────────────────────────────────────────────
NoctraLookAndFeel& NoctraLookAndFeel::getInstance()
{
    static NoctraLookAndFeel instance;
    return instance;
}

NoctraLookAndFeel::NoctraLookAndFeel()
{
    using C = Colours;
    // Window / dialog
    setColour(juce::ResizableWindow::backgroundColourId, C::background);
    setColour(juce::DocumentWindow::backgroundColourId,  C::background);

    // Labels
    setColour(juce::Label::textColourId,            C::textPrimary);
    setColour(juce::Label::backgroundColourId,       juce::Colours::transparentBlack);
    setColour(juce::Label::outlineColourId,          juce::Colours::transparentBlack);
    setColour(juce::Label::textWhenEditingColourId,  C::textPrimary);

    // TextEditor
    setColour(juce::TextEditor::backgroundColourId,  C::backgroundLight);
    setColour(juce::TextEditor::textColourId,        C::textPrimary);
    setColour(juce::TextEditor::highlightColourId,   C::accent.withAlpha(0.5f));
    setColour(juce::TextEditor::outlineColourId,     C::border);

    // Buttons
    setColour(juce::TextButton::buttonColourId,      C::buttonNormal);
    setColour(juce::TextButton::buttonOnColourId,    C::buttonActive);
    setColour(juce::TextButton::textColourOffId,     C::textPrimary);
    setColour(juce::TextButton::textColourOnId,      C::textPrimary);

    // ToggleButton
    setColour(juce::ToggleButton::textColourId,      C::textPrimary);
    setColour(juce::ToggleButton::tickColourId,      C::accent);

    // Sliders
    setColour(juce::Slider::thumbColourId,                   C::accentLight);
    setColour(juce::Slider::trackColourId,                   C::knobTrack);
    setColour(juce::Slider::backgroundColourId,              C::knobTrack);
    setColour(juce::Slider::rotarySliderFillColourId,        C::knobFill);
    setColour(juce::Slider::rotarySliderOutlineColourId,     C::knobTrack);
    setColour(juce::Slider::textBoxTextColourId,             C::textPrimary);
    setColour(juce::Slider::textBoxBackgroundColourId,       C::backgroundMid);
    setColour(juce::Slider::textBoxHighlightColourId,        C::accent.withAlpha(0.4f));
    setColour(juce::Slider::textBoxOutlineColourId,          juce::Colours::transparentBlack);

    // ComboBox
    setColour(juce::ComboBox::backgroundColourId,  C::backgroundLight);
    setColour(juce::ComboBox::textColourId,        C::textPrimary);
    setColour(juce::ComboBox::outlineColourId,     C::border);
    setColour(juce::ComboBox::arrowColourId,       C::accentLight);
    setColour(juce::ComboBox::buttonColourId,      C::backgroundLight);

    // PopupMenu
    setColour(juce::PopupMenu::backgroundColourId,          C::backgroundMid);
    setColour(juce::PopupMenu::textColourId,                C::textPrimary);
    setColour(juce::PopupMenu::headerTextColourId,          C::accentBright);
    setColour(juce::PopupMenu::highlightedBackgroundColourId, C::accent);
    setColour(juce::PopupMenu::highlightedTextColourId,     C::textPrimary);

    // ScrollBar
    setColour(juce::ScrollBar::thumbColourId, C::accentLight.withAlpha(0.5f));
    setColour(juce::ScrollBar::trackColourId, C::backgroundLight);

    // ListBox
    setColour(juce::ListBox::backgroundColourId,     C::backgroundMid);
    setColour(juce::ListBox::textColourId,           C::textPrimary);
    setColour(juce::ListBox::outlineColourId,        C::border);
}

// ─── Fonts ────────────────────────────────────────────────────────────────────
juce::Font NoctraLookAndFeel::getDefaultFont(float height)
{
    return juce::Font(juce::FontOptions().withHeight(height));
}

juce::Font NoctraLookAndFeel::getLabelFont()   { return getDefaultFont(12.0f); }
juce::Font NoctraLookAndFeel::getHeadingFont(float h) { return getDefaultFont(h).withStyle(juce::Font::bold); }

// ─── Rotary knob ──────────────────────────────────────────────────────────────
void NoctraLookAndFeel::drawRotarySlider(juce::Graphics& g,
                                          int x, int y, int w, int h,
                                          float sliderPosProportional,
                                          float rotaryStartAngle,
                                          float rotaryEndAngle,
                                          juce::Slider& slider)
{
    using C = Colours;
    const float radius = (float)juce::jmin(w, h) * 0.5f - 4.0f;
    const float cx     = (float)x + (float)w * 0.5f;
    const float cy     = (float)y + (float)h * 0.5f;
    const float angle  = rotaryStartAngle + sliderPosProportional
                         * (rotaryEndAngle - rotaryStartAngle);

    // Track arc
    juce::Path trackArc;
    trackArc.addArc(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f,
                    rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(C::knobTrack);
    g.strokePath(trackArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    // Fill arc
    juce::Path fillArc;
    fillArc.addArc(cx - radius, cy - radius, radius * 2.0f, radius * 2.0f,
                   rotaryStartAngle, angle, true);
    g.setColour(C::knobFill);
    g.strokePath(fillArc, juce::PathStrokeType(3.0f, juce::PathStrokeType::curved,
                                                juce::PathStrokeType::rounded));

    // Knob body (gradient circle)
    const float innerR = radius * 0.72f;
    juce::ColourGradient grad(C::backgroundLight.brighter(0.15f),
                              cx - innerR * 0.3f, cy - innerR * 0.3f,
                              C::background,
                              cx + innerR * 0.4f, cy + innerR * 0.4f,
                              true);
    g.setGradientFill(grad);
    g.fillEllipse(cx - innerR, cy - innerR, innerR * 2.0f, innerR * 2.0f);

    // Pointer line
    const float lineLen = innerR * 0.6f;
    const float px = cx + std::sin(angle) * lineLen;
    const float py = cy - std::cos(angle) * lineLen;
    g.setColour(C::textPrimary);
    g.drawLine(cx, cy, px, py, 2.0f);

    // Thumb dot
    g.setColour(C::accentBright);
    g.fillEllipse(px - 2.5f, py - 2.5f, 5.0f, 5.0f);

    // Hover glow ring
    if (slider.isMouseOverOrDragging())
    {
        g.setColour(C::accent.withAlpha(0.25f));
        g.drawEllipse(cx - radius - 3, cy - radius - 3,
                      (radius + 3) * 2.0f, (radius + 3) * 2.0f, 1.5f);
    }
}

// ─── Linear slider ────────────────────────────────────────────────────────────
void NoctraLookAndFeel::drawLinearSlider(juce::Graphics& g,
                                          int x, int y, int w, int h,
                                          float sliderPos,
                                          float /*minSliderPos*/,
                                          float /*maxSliderPos*/,
                                          juce::Slider::SliderStyle style,
                                          juce::Slider& slider)
{
    using C = Colours;
    const bool isVertical = (style == juce::Slider::LinearVertical);

    if (isVertical)
    {
        const float trackW = 4.0f;
        const float cx = (float)x + (float)w * 0.5f;
        const float top    = (float)y + 8.0f;
        const float bottom = (float)y + (float)h - 8.0f;

        // Track
        g.setColour(C::faderTrack);
        g.fillRoundedRectangle(cx - trackW * 0.5f, top, trackW, bottom - top, 2.0f);

        // Fill
        g.setColour(C::knobFill.withAlpha(0.5f));
        g.fillRoundedRectangle(cx - trackW * 0.5f, sliderPos, trackW, bottom - sliderPos, 2.0f);

        // Thumb
        const float thumbH = 14.0f;
        const float thumbW = 24.0f;
        g.setColour(C::faderThumb);
        g.fillRoundedRectangle(cx - thumbW * 0.5f, sliderPos - thumbH * 0.5f,
                               thumbW, thumbH, 3.0f);

        if (slider.isMouseOverOrDragging())
        {
            g.setColour(C::accentBright);
            g.drawRoundedRectangle(cx - thumbW * 0.5f, sliderPos - thumbH * 0.5f,
                                   thumbW, thumbH, 3.0f, 1.5f);
        }
    }
    else
    {
        // Horizontal
        const float trackH = 4.0f;
        const float cy = (float)y + (float)h * 0.5f;
        const float left  = (float)x + 8.0f;
        const float right = (float)x + (float)w - 8.0f;

        g.setColour(C::faderTrack);
        g.fillRoundedRectangle(left, cy - trackH * 0.5f, right - left, trackH, 2.0f);

        g.setColour(C::knobFill.withAlpha(0.5f));
        g.fillRoundedRectangle(left, cy - trackH * 0.5f, sliderPos - left, trackH, 2.0f);

        const float thumbW = 14.0f;
        const float thumbH = 24.0f;
        g.setColour(C::faderThumb);
        g.fillRoundedRectangle(sliderPos - thumbW * 0.5f, cy - thumbH * 0.5f,
                               thumbW, thumbH, 3.0f);
    }
}

// ─── Button background ────────────────────────────────────────────────────────
void NoctraLookAndFeel::drawButtonBackground(juce::Graphics& g,
                                              juce::Button& button,
                                              const juce::Colour& /*bg*/,
                                              bool isMouseOver,
                                              bool isButtonDown)
{
    using C = Colours;
    juce::Colour fill = button.getToggleState() ? C::buttonActive
                       : isButtonDown           ? C::buttonActive.darker(0.3f)
                       : isMouseOver            ? C::buttonHover
                                                : C::buttonNormal;
    auto bounds = button.getLocalBounds().toFloat().reduced(0.5f);
    g.setColour(fill);
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(C::border.withAlpha(0.5f));
    g.drawRoundedRectangle(bounds, 4.0f, 1.0f);
}

void NoctraLookAndFeel::drawButtonText(juce::Graphics& g,
                                        juce::TextButton& button,
                                        bool /*isMouseOver*/,
                                        bool /*isButtonDown*/)
{
    g.setFont(getDefaultFont(12.0f));
    g.setColour(Colours::textPrimary);
    g.drawFittedText(button.getButtonText(), button.getLocalBounds().reduced(4, 2),
                     juce::Justification::centred, 1);
}

// ─── ComboBox ─────────────────────────────────────────────────────────────────
void NoctraLookAndFeel::drawComboBox(juce::Graphics& g, int w, int h,
                                      bool /*isButtonDown*/,
                                      int /*buttonX*/, int /*buttonY*/,
                                      int /*buttonW*/, int /*buttonH*/,
                                      juce::ComboBox& /*box*/)
{
    using C = Colours;
    auto bounds = juce::Rectangle<float>(0, 0, (float)w, (float)h);
    g.setColour(C::backgroundLight);
    g.fillRoundedRectangle(bounds, 4.0f);
    g.setColour(C::border);
    g.drawRoundedRectangle(bounds.reduced(0.5f), 4.0f, 1.0f);

    // Arrow
    const float arrowX = (float)w - 20.0f;
    const float arrowY = (float)h * 0.5f - 3.0f;
    juce::Path arrow;
    arrow.startNewSubPath(arrowX,       arrowY);
    arrow.lineTo(arrowX + 7.0f, arrowY);
    arrow.lineTo(arrowX + 3.5f, arrowY + 6.0f);
    arrow.closeSubPath();
    g.setColour(C::accentLight);
    g.fillPath(arrow);
}

// ─── Group component ─────────────────────────────────────────────────────────
void NoctraLookAndFeel::drawGroupComponentOutline(juce::Graphics& g,
                                                   int w, int h,
                                                   const juce::String& text,
                                                   const juce::Justification& just,
                                                   juce::GroupComponent& /*group*/)
{
    using C = Colours;
    const float textH = 13.0f;
    const float textX = 8.0f;
    const float gap   = 4.0f;

    g.setFont(getDefaultFont(textH).withStyle(juce::Font::bold));
    const float textW = g.getCurrentFont().getStringWidth(text) + gap * 2.0f;

    juce::Path p;
    p.startNewSubPath(textX + textW, textH * 0.5f);
    p.lineTo((float)w - 2.0f, textH * 0.5f);
    p.lineTo((float)w - 2.0f, (float)h - 2.0f);
    p.lineTo(2.0f,             (float)h - 2.0f);
    p.lineTo(2.0f,             textH * 0.5f);
    p.lineTo(textX,            textH * 0.5f);

    g.setColour(C::border);
    g.strokePath(p, juce::PathStrokeType(1.0f));

    g.setColour(C::textSecondary);
    g.drawText(text, (int)textX + (int)gap, 0,
               (int)textW, (int)(textH + 1.0f),
               just, false);
}

// ─── Fonts ───────────────────────────────────────────────────────────────────
juce::Font NoctraLookAndFeel::getComboBoxFont(juce::ComboBox&)
{
    return getDefaultFont(12.0f);
}

juce::Font NoctraLookAndFeel::getLabelFont(juce::Label&)
{
    return getDefaultFont(12.0f);
}

juce::Font NoctraLookAndFeel::getTextButtonFont(juce::TextButton&, int /*height*/)
{
    return getDefaultFont(12.0f);
}

// ─── TextEditor background ───────────────────────────────────────────────────
void NoctraLookAndFeel::fillTextEditorBackground(juce::Graphics& g, int w, int h,
                                                  juce::TextEditor&)
{
    g.setColour(Colours::backgroundLight);
    g.fillRoundedRectangle(0, 0, (float)w, (float)h, 4.0f);
}

// ─── Scrollbar ───────────────────────────────────────────────────────────────
void NoctraLookAndFeel::drawScrollbar(juce::Graphics& g,
                                       juce::ScrollBar& /*bar*/,
                                       int x, int y, int w, int h,
                                       bool isVertical,
                                       int thumbStart, int thumbSize,
                                       bool isMouseOver, bool /*isDown*/)
{
    using C = Colours;
    // Track
    g.setColour(C::backgroundLight.withAlpha(0.3f));
    g.fillRect(x, y, w, h);

    // Thumb
    juce::Rectangle<int> thumb;
    if (isVertical)
        thumb = { x + 2, y + thumbStart, w - 4, thumbSize };
    else
        thumb = { x + thumbStart, y + 2, thumbSize, h - 4 };

    g.setColour(isMouseOver ? C::accentLight.withAlpha(0.7f)
                            : C::accentLight.withAlpha(0.4f));
    g.fillRoundedRectangle(thumb.toFloat(), 3.0f);
}
