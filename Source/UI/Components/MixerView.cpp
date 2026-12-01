#include "MixerView.h"
#include "../LookAndFeel/NoctraLookAndFeel.h"

MixerView::MixerView(std::initializer_list<ChannelDef> channels)
{
    for (const auto& def : channels)
    {
        auto strip = std::make_unique<Strip>();
        strip->def = def;

        // Fader — vertical, 0..1
        strip->fader.setSliderStyle(juce::Slider::LinearVertical);
        strip->fader.setRange(0.0, 1.0, 0.001);
        strip->fader.setValue(0.8);
        strip->fader.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        strip->fader.setColour(juce::Slider::thumbColourId, def.colour);

        // Pan — horizontal, -1..1
        strip->pan.setSliderStyle(juce::Slider::RotaryVerticalDrag);
        strip->pan.setRange(-1.0, 1.0, 0.01);
        strip->pan.setValue(0.0);
        strip->pan.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);

        // Mute / Solo
        strip->muteBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colours::orange);
        strip->muteBtn.setClickingTogglesState(true);
        strip->soloBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xff7b2fff));
        strip->soloBtn.setClickingTogglesState(true);

        // Label
        strip->label.setText(def.name, juce::dontSendNotification);
        strip->label.setJustificationType(juce::Justification::centred);
        strip->label.setFont(juce::Font(10.0f));
        strip->label.setColour(juce::Label::textColourId, juce::Colours::white.withAlpha(0.8f));

        // Wire callbacks
        int chIdx = (int)strips_.size();
        strip->fader.onValueChange = [this, chIdx, s = strip.get()]()
        {
            if (onVolumeChanged) onVolumeChanged(chIdx, (float)s->fader.getValue());
        };
        strip->pan.onValueChange = [this, chIdx, s = strip.get()]()
        {
            if (onPanChanged) onPanChanged(chIdx, (float)s->pan.getValue());
        };
        strip->muteBtn.onClick = [this, chIdx, s = strip.get()]()
        {
            if (onMuteChanged) onMuteChanged(chIdx, s->muteBtn.getToggleState());
        };
        strip->soloBtn.onClick = [this, chIdx, s = strip.get()]()
        {
            if (onSoloChanged) onSoloChanged(chIdx, s->soloBtn.getToggleState());
        };

        addAndMakeVisible(strip->fader);
        addAndMakeVisible(strip->pan);
        addAndMakeVisible(strip->muteBtn);
        addAndMakeVisible(strip->soloBtn);
        addAndMakeVisible(strip->label);

        strips_.push_back(std::move(strip));
    }

    startTimerHz(24);
}

MixerView::~MixerView()
{
    stopTimer();
}

void MixerView::setPeakLevel(int channel, float levelL, float levelR)
{
    if (channel < 0 || channel >= (int)strips_.size()) return;
    strips_[channel]->peakL.store(levelL, std::memory_order_relaxed);
    strips_[channel]->peakR.store(levelR, std::memory_order_relaxed);
}

void MixerView::timerCallback()
{
    // Smooth meter decay at ~24Hz
    bool needRepaint = false;
    for (auto& s : strips_)
    {
        const float newL = s->peakL.load(std::memory_order_relaxed);
        const float newR = s->peakR.load(std::memory_order_relaxed);
        const float decay = 0.85f;
        s->displayL = std::max(newL, s->displayL * decay);
        s->displayR = std::max(newR, s->displayR * decay);
        needRepaint = true;
    }
    if (needRepaint) repaint();
}

void MixerView::paint(juce::Graphics& g)
{
    g.fillAll(NoctraLookAndFeel::Colours::panelBg);

    const int stripW = getWidth() / (int)strips_.size();
    for (int i = 0; i < (int)strips_.size(); ++i)
    {
        auto& s = *strips_[i];
        const int x = i * stripW;

        // VU meters (right side of each strip)
        const int vuW  = 10;
        const int vuH  = 80;
        const int vuY  = 10;
        const int vuX  = x + stripW - vuW * 2 - 4;

        drawVUMeter(g, { vuX,      vuY, vuW, vuH }, s.displayL);
        drawVUMeter(g, { vuX + vuW, vuY, vuW, vuH }, s.displayR);

        // Separator
        g.setColour(juce::Colours::white.withAlpha(0.1f));
        g.drawVerticalLine(x + stripW - 1, 0.0f, (float)getHeight());
    }
}

void MixerView::drawVUMeter(juce::Graphics& g, juce::Rectangle<int> area, float level)
{
    g.setColour(juce::Colours::black.withAlpha(0.5f));
    g.fillRect(area);

    const float clamped = juce::jlimit(0.0f, 1.0f, level);
    const int fillH = (int)(area.getHeight() * clamped);
    const juce::Colour col = clamped > 0.85f ? juce::Colours::red
                           : clamped > 0.65f ? juce::Colours::yellow
                           : juce::Colour(0xff44ee88);

    g.setColour(col);
    g.fillRect(area.getX(), area.getBottom() - fillH, area.getWidth(), fillH);

    g.setColour(juce::Colours::white.withAlpha(0.15f));
    g.drawRect(area, 1);
}

void MixerView::resized()
{
    const int n = (int)strips_.size();
    if (n == 0) return;

    const int stripW   = getWidth() / n;
    const int margin   = 4;
    const int labelH   = 16;
    const int btnH     = 20;
    const int panSz    = 36;
    const int faderH   = getHeight() - labelH - btnH * 2 - panSz - margin * 6;

    for (int i = 0; i < n; ++i)
    {
        auto& s = *strips_[i];
        const int x = i * stripW + margin;
        const int w = stripW - margin * 2;
        int y = margin;

        s.label   .setBounds(x, y, w, labelH);    y += labelH + margin;
        s.fader   .setBounds(x, y, w, faderH);    y += faderH + margin;
        s.pan     .setBounds(x, y, w, panSz);     y += panSz  + margin;
        s.muteBtn .setBounds(x, y, w / 2 - 2, btnH);
        s.soloBtn .setBounds(x + w / 2 + 2, y, w / 2 - 2, btnH);
    }
}
