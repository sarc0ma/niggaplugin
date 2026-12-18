#include "PluginEditor.h"
#include <cmath>

namespace
{
    const juce::Colour tolexDark    { 0xff0d0e11 };
    const juce::Colour tolexGrain   { 0xff16181d };
    const juce::Colour faceplateTop { 0xff22252c };
    const juce::Colour faceplateBot { 0xff15171c };
    const juce::Colour panelBg      { 0xff191b20 };
    const juce::Colour panelBorder  { 0xff2e333d };
    const juce::Colour crimson      { 0xffe03126 };
    const juce::Colour amber        { 0xfff09d26 };
    const juce::Colour textLight    { 0xfff1f3f5 };
    const juce::Colour textMuted    { 0xff9aa2b1 };
    const juce::Colour ledGreen     { 0xff2ed573 };

    const char* sectionNames[4] =
    {
        "01 // GATE & OVERDRIVE BOOST",
        "02 // PREAMP & POWER STAGE",
        "03 // DUAL IMPULSE RESPONSE CABINET",
        "04 // DI BLEND & MASTER OUTPUT"
    };
}

AmpLookAndFeel::AmpLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, textLight);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff101216));
    setColour (juce::Slider::textBoxOutlineColourId, panelBorder);
    setColour (juce::ComboBox::backgroundColourId, juce::Colour (0xff14171d));
    setColour (juce::ComboBox::textColourId, textLight);
    setColour (juce::ComboBox::outlineColourId, panelBorder);
    setColour (juce::ComboBox::arrowColourId, crimson);
    setColour (juce::PopupMenu::backgroundColourId, juce::Colour (0xff171a20));
    setColour (juce::PopupMenu::textColourId, textLight);
    setColour (juce::PopupMenu::highlightedBackgroundColourId, crimson.withAlpha (0.85f));
}

void AmpLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                       float sliderPosProportional, float rotaryStartAngle,
                                       float rotaryEndAngle, juce::Slider&)
{
    const auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height);
    const float diameter = juce::jmin (bounds.getWidth(), bounds.getHeight()) - 8.0f;
    if (diameter <= 10.0f)
        return;

    const float radius = diameter * 0.5f;
    const float cx = bounds.getCentreX();
    const float cy = bounds.getCentreY();
    const float angle = rotaryStartAngle + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

    constexpr int numTicks = 11;
    for (int i = 0; i < numTicks; ++i)
    {
        const float norm = (float) i / (float) (numTicks - 1);
        const float tickAng = rotaryStartAngle + norm * (rotaryEndAngle - rotaryStartAngle);
        const float innerR = radius + 2.0f;
        const float outerR = radius + 6.0f;

        const float x1 = cx + innerR * std::sin (tickAng);
        const float y1 = cy - innerR * std::cos (tickAng);
        const float x2 = cx + outerR * std::sin (tickAng);
        const float y2 = cy - outerR * std::cos (tickAng);

        const bool active = norm <= sliderPosProportional + 0.001f;
        g.setColour (active ? crimson.withAlpha (0.9f) : juce::Colour (0xff3a404c));
        g.drawLine (x1, y1, x2, y2, (i == 0 || i == numTicks - 1 || i == numTicks / 2) ? 2.0f : 1.2f);
    }

    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (cx - radius + 1.5f, cy - radius + 2.5f, diameter, diameter);

    juce::ColourGradient bodyGrad (juce::Colour (0xff343944), cx - radius * 0.4f, cy - radius * 0.4f,
                                   juce::Colour (0xff121418), cx + radius * 0.5f, cy + radius * 0.5f, true);
    g.setGradientFill (bodyGrad);
    g.fillEllipse (cx - radius, cy - radius, diameter, diameter);

    g.setColour (juce::Colour (0xff4d5566).withAlpha (0.65f));
    g.drawEllipse (cx - radius + 0.75f, cy - radius + 0.75f, diameter - 1.5f, diameter - 1.5f, 1.2f);

    const float capR = radius * 0.64f;
    g.setColour (juce::Colour (0xff1b1e24));
    g.fillEllipse (cx - capR, cy - capR, capR * 2.0f, capR * 2.0f);

    juce::Path pointer;
    const float pStart = radius * 0.25f;
    const float pEnd   = radius - 3.5f;
    pointer.addRoundedRectangle (-2.0f, -pEnd, 4.0f, pEnd - pStart, 1.5f);
    pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (cx, cy));
    g.setColour (crimson);
    g.fillPath (pointer);
}

void AmpLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                       bool shouldDrawButtonAsHighlighted, bool)
{
    const auto r = button.getLocalBounds().toFloat();
    const bool on = button.getToggleState();

    auto box = r.reduced (2.0f, 3.0f);
    g.setColour (on ? crimson.withAlpha (0.22f) : juce::Colour (0xff14171c));
    g.fillRoundedRectangle (box, 5.0f);

    g.setColour (on ? crimson : (shouldDrawButtonAsHighlighted ? textMuted : panelBorder));
    g.drawRoundedRectangle (box, 5.0f, on ? 1.5f : 1.0f);

    const float ledSize = 8.0f;
    const float ledX = box.getX() + 8.0f;
    const float ledY = box.getCentreY() - ledSize * 0.5f;

    if (on)
    {
        g.setColour (crimson.withAlpha (0.35f));
        g.fillEllipse (ledX - 3.0f, ledY - 3.0f, ledSize + 6.0f, ledSize + 6.0f);
    }
    g.setColour (on ? crimson : juce::Colour (0xff2a2f3a));
    g.fillEllipse (ledX, ledY, ledSize, ledSize);

    g.setColour (on ? textLight : textMuted);
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText (button.getButtonText(),
                box.withTrimmedLeft (ledSize + 14.0f).withTrimmedRight (6.0f),
                juce::Justification::centredLeft, true);
}

void AmpLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                          const juce::Colour& backgroundColour,
                                          bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    auto r = button.getLocalBounds().toFloat().reduced (1.0f);
    auto base = backgroundColour.isTransparent() ? juce::Colour (0xff20242d) : backgroundColour;
    if (shouldDrawButtonAsDown)
        base = crimson.darker (0.2f);
    else if (shouldDrawButtonAsHighlighted)
        base = base.brighter (0.14f);

    g.setColour (base);
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (shouldDrawButtonAsHighlighted ? crimson.withAlpha (0.8f) : panelBorder);
    g.drawRoundedRectangle (r, 5.0f, 1.0f);
}

IronboundEditor::IronboundEditor (IronboundAudioProcessor& p)
    : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&lnf);

    addToggle ("gateOn", "Gate", 0);
    addToggle ("boostOn", "Boost", 0);
    addKnob ("input", "Input", 0);
    addKnob ("gateThresh", "Gate Thr", 0);
    addKnob ("gateRelease", "Gate Rel", 0);
    addKnob ("tight", "Tight", 0);
    addKnob ("boostDrive", "Drive", 0);
    addKnob ("boostTone", "Tone", 0);
    addKnob ("boostLevel", "Level", 0);

    addToggle ("lead", "Lead Ch", 1);
    addKnob ("gain", "Rhy Gain", 1);
    addKnob ("leadGain", "Lead Gain", 1);
    addKnob ("leadVol", "Lead Vol", 1);
    addKnob ("bass", "Bass", 1);
    addKnob ("mid", "Mid", 1);
    addKnob ("treble", "Treble", 1);
    addKnob ("depth", "Depth", 1);
    addKnob ("presence", "Presence", 1);

    addToggle ("irBInvert", "Invert B", 2);
    addKnob ("irALevel", "A Level", 2);
    addKnob ("irALoCut", "A Lo Cut", 2);
    addKnob ("irBlend", "Blend A/B", 2);
    addKnob ("irBLoCut", "B Lo Cut", 2);
    addKnob ("irBLevel", "B Level", 2);
    setupSlot (0);
    setupSlot (1);

    addToggle ("cabOn", "Cab / IR", 3);
    addKnob ("diLevel", "DI Level", 3);
    addKnob ("loCut", "Lo Cut", 3);
    addKnob ("hiCut", "Hi Cut", 3);
    addKnob ("output", "Master", 3);

    const auto& presets = IronboundAudioProcessor::getPresets();
    for (int i = 0; i < (int) presets.size(); ++i)
        presetBox.addItem (presets[(size_t) i].name, i + 1);
    presetBox.setTextWhenNothingSelected ("Factory Presets...");
    presetBox.onChange = [this]
    {
        const int i = presetBox.getSelectedItemIndex();
        if (i >= 0)
            proc.applyPreset (i);
    };
    addAndMakeVisible (presetBox);

    setOpaque (true);
    refreshIRLabels();
    setSize (1040, 750);
    startTimerHz (30);
}

IronboundEditor::~IronboundEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void IronboundEditor::addKnob (const juce::String& id, const juce::String& name, int row)
{
    auto k = std::make_unique<Knob>();
    k->row = row;
    k->slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    k->slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 18);
    k->label.setText (name, juce::dontSendNotification);
    k->label.setJustificationType (juce::Justification::centred);
    k->label.setColour (juce::Label::textColourId, textLight);
    k->label.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    addAndMakeVisible (k->slider);
    addAndMakeVisible (k->label);
    k->attach = std::make_unique<SliderAttachment> (proc.apvts, id, k->slider);
    knobs.push_back (std::move (k));
}

void IronboundEditor::addToggle (const juce::String& id, const juce::String& name, int row)
{
    auto t = std::make_unique<Toggle>();
    t->row = row;
    t->button.setButtonText (name);
    addAndMakeVisible (t->button);
    t->attach = std::make_unique<ButtonAttachment> (proc.apvts, id, t->button);
    toggles.push_back (std::move (t));
}

void IronboundEditor::setupSlot (int index)
{
    auto& s = slots[index];
    const juce::String letter = index == 0 ? "A" : "B";
    s.load.setButtonText ("Load IR " + letter + "...");
    s.clear.setButtonText ("Clear " + letter);
    s.name.setJustificationType (juce::Justification::centred);
    s.name.setColour (juce::Label::textColourId, textMuted);
    s.name.setFont (juce::FontOptions (11.0f));
    s.name.setMinimumHorizontalScale (0.6f);
    addAndMakeVisible (s.load);
    addAndMakeVisible (s.clear);
    addAndMakeVisible (s.name);

    s.load.onClick = [this, index]
    {
        chooser = std::make_unique<juce::FileChooser> ("Select an impulse response for slot " + juce::String (index == 0 ? "A" : "B"),
                                                       juce::File::getSpecialLocation (juce::File::userHomeDirectory),
                                                       "*.wav;*.aif;*.aiff");

        juce::Component::SafePointer<IronboundEditor> safeThis (this);

        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [safeThis, index] (const juce::FileChooser& fc)
                              {
                                  auto* ed = safeThis.getComponent();
                                  const auto f = fc.getResult();
                                  if (ed == nullptr || ! f.existsAsFile())
                                      return;

                                  if (ed->proc.loadIR (index, f))
                                      ed->refreshIRLabels();
                                  else
                                      ed->slots[index].name.setText ("Could not read that audio file", juce::dontSendNotification);
                              });
    };

    s.clear.onClick = [this, index] { proc.clearIR (index); refreshIRLabels(); };
}

void IronboundEditor::refreshIRLabels()
{
    for (int i = 0; i < 2; ++i)
        slots[i].name.setText (proc.getIRName (i), juce::dontSendNotification);
}

void IronboundEditor::timerCallback()
{
    const int rev = proc.getIRRevision();
    if (rev != lastIRRevision)
    {
        lastIRRevision = rev;
        refreshIRLabels();
    }

    const float g = proc.gateMeter.load();
    const float pk = proc.outputPeak.load();
    const bool needRepaint = std::abs (g - ledLevel) > 0.02f || std::abs (pk - peakLevel) > 0.02f;

    if (needRepaint)
    {
        ledLevel = g;
        peakLevel = pk;
        repaint (gateLedArea.getUnion (clipLedArea).expanded (6));
    }
}

void IronboundEditor::drawTolexAndChassis (juce::Graphics& g)
{
    g.fillAll (tolexDark);

    g.setColour (tolexGrain);
    for (int y = 0; y < getHeight(); y += 6)
        g.drawHorizontalLine (y, 0.0f, (float) getWidth());

    const auto cb = chassisBounds.toFloat();
    g.setColour (juce::Colours::black.withAlpha (0.65f));
    g.fillRoundedRectangle (cb.translated (0.0f, 3.0f), 12.0f);

    g.setColour (juce::Colour (0xff272b35));
    g.fillRoundedRectangle (cb, 12.0f);
    g.setColour (juce::Colour (0xff474e5e));
    g.drawRoundedRectangle (cb.reduced (0.5f), 12.0f, 1.5f);

    const float screwOffset = 14.0f;
    const juce::Point<float> screws[4] =
    {
        { cb.getX() + screwOffset, cb.getY() + screwOffset },
        { cb.getRight() - screwOffset, cb.getY() + screwOffset },
        { cb.getX() + screwOffset, cb.getBottom() - screwOffset },
        { cb.getRight() - screwOffset, cb.getBottom() - screwOffset }
    };
    for (const auto& pt : screws)
    {
        g.setColour (juce::Colour (0xff0e1014));
        g.fillEllipse (pt.x - 5.0f, pt.y - 5.0f, 10.0f, 10.0f);
        g.setColour (juce::Colour (0xff70798c));
        g.drawLine (pt.x - 2.5f, pt.y - 2.5f, pt.x + 2.5f, pt.y + 2.5f, 1.3f);
    }
}

void IronboundEditor::drawFrontHeader (juce::Graphics& g)
{
    const auto hb = headerBounds.toFloat();
    juce::ColourGradient grad (faceplateTop, hb.getX(), hb.getY(), faceplateBot, hb.getX(), hb.getBottom(), false);
    g.setGradientFill (grad);
    g.fillRoundedRectangle (hb, 8.0f);

    g.setColour (panelBorder);
    g.drawRoundedRectangle (hb, 8.0f, 1.0f);

    g.setColour (crimson);
    g.fillRect (hb.getX() + 14.0f, hb.getBottom() - 3.0f, hb.getWidth() - 28.0f, 2.0f);

    g.setColour (textLight);
    g.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    g.drawText ("IRONBOUND", (int) hb.getX() + 26, (int) hb.getY() + 6, 220, 34, juce::Justification::centredLeft);

    g.setColour (crimson);
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText ("HIGH-GAIN AMP HEAD // DUAL IR & DI BLEND", (int) hb.getX() + 225, (int) hb.getY() + 15, 340, 20, juce::Justification::centredLeft);
}

void IronboundEditor::drawModulePanels (juce::Graphics& g)
{
    for (int i = 0; i < 4; ++i)
    {
        const auto sb = sections[i].toFloat();
        g.setColour (panelBg);
        g.fillRoundedRectangle (sb, 8.0f);
        g.setColour (panelBorder);
        g.drawRoundedRectangle (sb, 8.0f, 1.0f);

        auto titleBar = sb.withHeight (24.0f);
        g.setColour (juce::Colour (0xff21252e));
        g.fillRoundedRectangle (titleBar, 8.0f);
        g.fillRect (titleBar.withTop (titleBar.getCentreY()));

        g.setColour (amber.withAlpha (0.9f));
        g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
        g.drawText (sectionNames[i], titleBar.reduced (12.0f, 2.0f).toNearestInt(), juce::Justification::centredLeft);
    }
}

void IronboundEditor::drawStatusLeds (juce::Graphics& g)
{
    auto gArea = gateLedArea.toFloat();
    auto gDot = gArea.removeFromLeft (12.0f).withSizeKeepingCentre (10.0f, 10.0f);
    g.setColour (juce::Colour (0xff272b34));
    g.fillEllipse (gDot);
    const float gateAlpha = juce::jlimit (0.0f, 1.0f, ledLevel);
    if (gateAlpha > 0.05f)
    {
        g.setColour (ledGreen.withAlpha (gateAlpha * 0.35f));
        g.fillEllipse (gDot.expanded (3.0f));
        g.setColour (ledGreen.withAlpha (gateAlpha));
        g.fillEllipse (gDot);
    }
    g.setColour (textMuted);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText ("GATE", gArea.withTrimmedLeft (4.0f).toNearestInt(), juce::Justification::centredLeft);

    auto cArea = clipLedArea.toFloat();
    auto cDot = cArea.removeFromLeft (12.0f).withSizeKeepingCentre (10.0f, 10.0f);
    const bool hot = peakLevel > 0.95f;
    const bool active = peakLevel > 0.015f;
    g.setColour (juce::Colour (0xff272b34));
    g.fillEllipse (cDot);
    if (hot)
    {
        g.setColour (crimson.withAlpha (0.4f));
        g.fillEllipse (cDot.expanded (3.0f));
        g.setColour (crimson);
        g.fillEllipse (cDot);
    }
    else if (active)
    {
        g.setColour (amber.withAlpha (juce::jlimit (0.2f, 0.9f, peakLevel)));
        g.fillEllipse (cDot);
    }
    g.setColour (hot ? crimson : textMuted);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText (hot ? "CLIP" : "SIG", cArea.withTrimmedLeft (4.0f).toNearestInt(), juce::Justification::centredLeft);
}

void IronboundEditor::paint (juce::Graphics& g)
{
    drawTolexAndChassis (g);
    drawFrontHeader (g);
    drawModulePanels (g);
    drawStatusLeds (g);
}

void IronboundEditor::resized()
{
    chassisBounds = getLocalBounds().reduced (10);
    auto area = chassisBounds.reduced (12);

    headerBounds = area.removeFromTop (48);
    auto hInner = headerBounds.reduced (10, 8);
    hInner.removeFromLeft (545);
    presetBox.setBounds (hInner.removeFromRight (250).reduced (0, 2));

    area.removeFromTop (8);
    const int rowH = area.getHeight() / 4;

    for (int row = 0; row < 4; ++row)
    {
        auto r = area.removeFromTop (rowH).reduced (0, 4);
        sections[row] = r;
        r = r.reduced (8, 6);
        r.removeFromTop (20);

        if (row == 2)
        {
            auto colA = r.removeFromLeft (195).reduced (4, 2);
            auto colB = r.removeFromRight (195).reduced (4, 2);
            for (int i = 0; i < 2; ++i)
            {
                auto& col = (i == 0) ? colA : colB;
                slots[i].load.setBounds (col.removeFromTop (28).reduced (2));
                slots[i].clear.setBounds (col.removeFromTop (26).reduced (2));
                if (i == 1)
                    for (auto& t : toggles)
                        if (t->row == 2)
                            t->button.setBounds (col.removeFromTop (26).reduced (2));
                slots[i].name.setBounds (col);
            }
        }
        else
        {
            bool hasToggles = false;
            for (auto& t : toggles) if (t->row == row) hasToggles = true;
            if (hasToggles)
            {
                auto tcol = r.removeFromLeft (120);
                tcol.removeFromTop (6);
                for (auto& t : toggles)
                    if (t->row == row)
                        t->button.setBounds (tcol.removeFromTop (30).reduced (2));

                if (row == 0)
                    gateLedArea = tcol.removeFromTop (20).reduced (4, 0);
                else if (row == 3)
                    clipLedArea = tcol.removeFromTop (20).reduced (4, 0);
            }
        }

        int count = 0;
        for (auto& k : knobs) if (k->row == row) ++count;
        const int w = r.getWidth() / juce::jmax (1, count);

        for (auto& k : knobs)
        {
            if (k->row != row) continue;
            auto kr = r.removeFromLeft (w);
            k->label.setBounds (kr.removeFromTop (18));
            k->slider.setBounds (kr.reduced (4, 0));
        }
    }
}
