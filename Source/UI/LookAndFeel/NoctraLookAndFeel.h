#pragma once
#include <JuceHeader.h>

// ─── NoctraLookAndFeel ────────────────────────────────────────────────────────
// Dark purple / violet theme for NOCTRA.
// Singleton: use getInstance() everywhere.

class NoctraLookAndFeel final : public juce::LookAndFeel_V4
{
public:
    // ── Singleton ────────────────────────────────────────────────────────
    static NoctraLookAndFeel& getInstance();

    // ── Brand colours (access as NoctraLookAndFeel::Colours::xxx) ─────────
    struct Colours
    {
        static const juce::Colour background;      // #0D0520
        static const juce::Colour backgroundMid;   // #1A0A35
        static const juce::Colour backgroundLight; // #2D1B4E
        static const juce::Colour panelBg;         // #160830

        static const juce::Colour accent;          // #7B2FBE
        static const juce::Colour accentLight;     // #9B59B6
        static const juce::Colour accentBright;    // #BB8FCE

        static const juce::Colour textPrimary;     // #E8D5F5
        static const juce::Colour textSecondary;   // #9B7FC2
        static const juce::Colour textDim;         // #5D3F8A

        static const juce::Colour gridLine;        // #3D2065
        static const juce::Colour border;          // #4A2880

        static const juce::Colour stepActive;      // #8E44AD
        static const juce::Colour stepInactive;    // #2C1654
        static const juce::Colour stepAccent;      // #BDC3F7  (beat 1 of bar)

        static const juce::Colour navActive;       // #7B2FBE bg
        static const juce::Colour navInactive;     // #0D0520 bg

        static const juce::Colour knobTrack;       // #3D2065
        static const juce::Colour knobFill;        // #7B2FBE

        static const juce::Colour meterGreen;      // #27AE60
        static const juce::Colour meterYellow;     // #F39C12
        static const juce::Colour meterRed;        // #E74C3C

        static const juce::Colour faderTrack;      // #2D1B4E
        static const juce::Colour faderThumb;      // #9B59B6

        static const juce::Colour buttonNormal;    // #2D1B4E
        static const juce::Colour buttonHover;     // #3D2F6E
        static const juce::Colour buttonActive;    // #7B2FBE
        static const juce::Colour buttonText;      // #E8D5F5
    };

    // ── Font helpers ─────────────────────────────────────────────────────
    static juce::Font getDefaultFont(float height = 13.0f);
    static juce::Font getLabelFont();
    static juce::Font getHeadingFont(float height = 16.0f);

    // ── LookAndFeel overrides ─────────────────────────────────────────────
    void drawRotarySlider(juce::Graphics&, int x, int y, int w, int h,
                          float sliderPosProportional,
                          float rotaryStartAngle, float rotaryEndAngle,
                          juce::Slider&) override;

    void drawLinearSlider(juce::Graphics&, int x, int y, int w, int h,
                          float sliderPos, float minSliderPos, float maxSliderPos,
                          juce::Slider::SliderStyle, juce::Slider&) override;

    void drawButtonBackground(juce::Graphics&, juce::Button&,
                              const juce::Colour& backgroundColour,
                              bool isMouseOverButton, bool isButtonDown) override;

    void drawButtonText(juce::Graphics&, juce::TextButton&,
                        bool isMouseOverButton, bool isButtonDown) override;

    void drawComboBox(juce::Graphics&, int w, int h,
                      bool isButtonDown, int buttonX, int buttonY,
                      int buttonW, int buttonH, juce::ComboBox&) override;

    void drawGroupComponentOutline(juce::Graphics&, int w, int h,
                                   const juce::String& text,
                                   const juce::Justification&,
                                   juce::GroupComponent&) override;

    juce::Font getComboBoxFont(juce::ComboBox&) override;
    juce::Font getLabelFont(juce::Label&) override;
    juce::Font getTextButtonFont(juce::TextButton&, int buttonHeight) override;

    void fillTextEditorBackground(juce::Graphics&, int w, int h,
                                  juce::TextEditor&) override;

    void drawScrollbar(juce::Graphics&, juce::ScrollBar&,
                       int x, int y, int w, int h,
                       bool isScrollbarVertical, int thumbStartPosition,
                       int thumbSize, bool isMouseOver,
                       bool isMouseDown) override;

private:
    NoctraLookAndFeel();
    ~NoctraLookAndFeel() override = default;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(NoctraLookAndFeel)
};
