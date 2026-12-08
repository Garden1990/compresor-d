#include "PluginEditor.h"

void LilacLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle,
                                         float rotaryEndAngle, juce::Slider& slider)
{
    auto radius = (float)juce::jmin (width / 2, height / 2) - 6.0f;
    auto centreX = (float)x + (float)width * 0.5f;
    auto centreY = (float)y + (float)height * 0.5f;
    auto rx = centreX - radius;
    auto ry = centreY - radius;
    auto rw = radius * 2.0f;
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setColour (juce::Colour (0xff2a2638));
    g.fillEllipse (rx, ry, rw, rw);

    auto ringCol = slider.findColour (juce::Slider::rotarySliderOutlineColourId);
    g.setColour (ringCol.withAlpha (0.35f));
    g.drawEllipse (rx, ry, rw, rw, 2.5f);

    juce::Path valueArc;
    valueArc.addCentredArc (centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour (ringCol);
    g.strokePath (valueArc, juce::PathStrokeType (3.0f));

    juce::Path p;
    auto pointerLength = radius * 0.68f;
    auto pointerThickness = 2.6f;
    p.addRectangle (-pointerThickness * 0.5f, -radius + 3.0f, pointerThickness, pointerLength);
    p.applyTransform (juce::AffineTransform::rotation (angle).translated (centreX, centreY));
    g.setColour (juce::Colours::white);
    g.fillPath (p);
}

API2500XAudioProcessorEditor::API2500XAudioProcessorEditor (API2500XAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&lilacLNF);
    setWantsKeyboardFocus (true);
    setSize (1140, 560);

    const char* bankNames[4] = { "A", "B", "C", "D" };
    for (int i = 0; i < 4; ++i) {
        bankBtns[i].setButtonText (bankNames[i]);
        bankBtns[i].onClick = [this, i] { audioProcessor.switchBank (i); repaint(); };
        addAndMakeVisible (bankBtns[i]);
    }

    historyBtn.onClick = [this] {
        juce::PopupMenu menu;
        int cnt = audioProcessor.getHistoryCount();
        for (int i = 0; i < cnt; ++i)
            menu.addItem (i + 1, audioProcessor.getHistoryLabel (i), true, i == audioProcessor.getHistoryPos());
        menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&historyBtn), [this] (int res) {
            if (res > 0) {
                audioProcessor.jumpToHistory (res - 1);
                repaint();
            }
        });
    };
    addAndMakeVisible (historyBtn);

    lockBtn.setClickingTogglesState (true);
    addAndMakeVisible (lockBtn);

    presetBox.addItemList ({ "Mix Bus Glue", "Drum Bus Punch", "Vocal Control", "Mastering Silk" }, 1);
    presetBox.setSelectedId (1, juce::dontSendNotification);
    presetBox.onChange = [this] {
        audioProcessor.setCurrentProgram (presetBox.getSelectedId() - 1);
        repaint();
    };
    addAndMakeVisible (presetBox);

    activeBtn.setClickingTogglesState (true);
    addAndMakeVisible (activeBtn);

    juce::Colour cLilac (0xffb191ec);
    juce::Colour cCyan  (0xff5ec3e2);
    juce::Colour cGold  (0xffe1af55);
    juce::Colour cPink  (0xffe17d9b);

    setupKnob (inputSlider,   inputLbl,   "INPUT",     cLilac);
    setupKnob (threshSlider,  threshLbl,  "THRESHOLD", cCyan);
    setupKnob (ratioSlider,   ratioLbl,   "RATIO",     cLilac);
    setupKnob (attackSlider,  attackLbl,  "ATTACK",    cCyan);
    setupKnob (releaseSlider, releaseLbl, "RELEASE",   cCyan);

    setupKnob (scHpfSlider,   scHpfLbl,   "SC HPF",    cCyan);
    setupKnob (linkSlider,    linkLbl,    "L/R LINK",  cLilac);
    setupKnob (widthSlider,   widthLbl,   "WIDTH",     cLilac);
    setupKnob (driveSlider,   driveLbl,   "2520 DRIVE",cGold);
    setupKnob (biasSlider,    biasLbl,    "VCA BIAS",  cPink);
    setupKnob (scTiltSlider,  scTiltLbl,  "SC TILT",   cCyan);

    setupKnob (makeupSlider,  makeupLbl,  "MAKEUP",    cPink);
    setupKnob (mixSlider,     mixLbl,     "MIX",       cLilac);

    kneeBox.addItemList  ({ "Knee: Hard", "Knee: Med", "Knee: Soft" }, 1);
    typeBox.addItemList  ({ "New (FF)", "Old (FB)" }, 1);
    modeBox.addItemList  ({ "Stereo", "M/S" }, 1);
    coreBox.addItemList  ({ "Core: Steel", "Core: Nickel", "Core: Hybrid" }, 1);
    oversBox.addItemList ({ "Overs: Off", "Overs: 2x", "Overs: 4x" }, 1);
    phaseBox.addItemList ({ "Min-Phase", "Lin-Phase" }, 1);
    thrustBox.addItemList({ "Thrust: Norm", "Thrust: Med", "Thrust: Loud" }, 1);

    for (auto* cb : { &kneeBox, &typeBox, &modeBox, &coreBox, &oversBox, &phaseBox, &thrustBox }) {
        cb->setScrollWheelEnabled (true);
        addAndMakeVisible (*cb);
    }

    for (auto* b : { &deltaBtn, &softClipBtn, &autoTargetBtn, &scListenBtn, &toneBtn, &autoGainBtn, &gainMatchBtn }) {
        b->setClickingTogglesState (true);
        addAndMakeVisible (*b);
    }

    resetMaxGrBtn.onClick = [this] { audioProcessor.resetMaxGR(); };
    addAndMakeVisible (resetMaxGrBtn);

    for (int s = 5; s <= 15; ++s)
        anTimeBox.addItem (juce::String (s) + " sec", s);
    anGoalBox.addItemList ({ "Glue / Bus", "Punch", "Leveling" }, 1);
    analyzeBtn.onClick = [this] { audioProcessor.startAnalyzer(); };
    anTimeBox.setScrollWheelEnabled (true);
    anGoalBox.setScrollWheelEnabled (true);
    addAndMakeVisible (anTimeBox);
    addAndMakeVisible (anGoalBox);
    addAndMakeVisible (analyzeBtn);

    inputAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "input", inputSlider);
    threshAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "thresh", threshSlider);
    ratioAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "ratio", ratioSlider);
    attackAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "attack", attackSlider);
    releaseAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "release", releaseSlider);

    scHpfAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "schpf", scHpfSlider);
    linkAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "link", linkSlider);
    widthAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "width", widthSlider);
    driveAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "drive", driveSlider);
    biasAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "bias", biasSlider);
    scTiltAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "sctilt", scTiltSlider);

    makeupAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "makeup", makeupSlider);
    mixAtt     = std::make_unique<SliderAtt> (audioProcessor.apvts, "mix", mixSlider);

    kneeAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "knee", kneeBox);
    typeAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "type", typeBox);
    modeAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "mode", modeBox);
    coreAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "core2520", coreBox);
    oversAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "overs", oversBox);
    phaseAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "os_phase", phaseBox);
    thrustAtt  = std::make_unique<ComboAtt> (audioProcessor.apvts, "thrust", thrustBox);
    anTimeAtt  = std::make_unique<ComboAtt> (audioProcessor.apvts, "an_time", anTimeBox);
    anGoalAtt  = std::make_unique<ComboAtt> (audioProcessor.apvts, "an_goal", anGoalBox);

    deltaAtt      = std::make_unique<BtnAtt> (audioProcessor.apvts, "delta", deltaBtn);
    softClipAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "softclip", softClipBtn);
    autoTargetAtt = std::make_unique<BtnAtt> (audioProcessor.apvts, "autotarget", autoTargetBtn);
    scListenAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "sclisten", scListenBtn);
    toneAtt       = std::make_unique<BtnAtt> (audioProcessor.apvts, "tone2520", toneBtn);
    autoGainAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "autogain", autoGainBtn);
    gainMatchAtt  = std::make_unique<BtnAtt> (audioProcessor.apvts, "gainmatch", gainMatchBtn);
    activeAtt     = std::make_unique<BtnAtt> (audioProcessor.apvts, "active", activeBtn);
    lockAtt       = std::make_unique<BtnAtt> (audioProcessor.apvts, "lock", lockBtn);

    startTimerHz (30);
}

API2500XAudioProcessorEditor::~API2500XAudioProcessorEditor() {
    setLookAndFeel (nullptr);
}

void API2500XAudioProcessorEditor::setupKnob (juce::Slider& s, juce::Label& l, const juce::String& name, juce::Colour ringCol) {
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 72, 18);
    s.setColour (juce::Slider::rotarySliderOutlineColourId, ringCol);
    s.setScrollWheelEnabled (true);
    s.onDragEnd = [this, name] { audioProcessor.pushHistory (name); };
    s.onValueChange = [this, &s, name] {
        if (!s.isMouseButtonDown())
            audioProcessor.pushHistory (name);
    };
    addAndMakeVisible (s);

    l.setText (name, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setFont (juce::FontOptions (11.0f, juce::Font::bold));
    addAndMakeVisible (l);
}

bool API2500XAudioProcessorEditor::keyPressed (const juce::KeyPress& key) {
    if (key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier, 0)) {
        audioProcessor.undoHistory();
        repaint();
        return true;
    }
    if (key == juce::KeyPress ('y', juce::ModifierKeys::commandModifier, 0) ||
        key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier | juce::ModifierKeys::shiftModifier, 0)) {
        audioProcessor.redoHistory();
        repaint();
        return true;
    }
    return false;
}

void API2500XAudioProcessorEditor::timerCallback() {
    float maxGr = audioProcessor.maxGR_dB.load();
    resetMaxGrBtn.setButtonText ("MAX GR: -" + juce::String (maxGr, 1) + " dB");
    repaint();
}

void API2500XAudioProcessorEditor::paint (juce::Graphics& g) {
    g.fillAll (juce::Colour (0xff1a1724));

    g.setColour (juce::Colour (0xff231f32));
    g.fillRect (8, 8, getWidth() - 16, 48);

    g.setColour (juce::Colour (0xff8a6cd6));
    g.fillRoundedRectangle (18, 14, 48, 34, 5.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (16.0f, juce::Font::bold));
    g.drawText ("API", 18, 14, 48, 34, juce::Justification::centred);

    g.setFont (juce::FontOptions (18.0f, juce::Font::bold));
    g.drawText ("2500-X", 76, 12, 120, 22, juce::Justification::left);
    g.setColour (juce::Colour (0xffb9afd7));
    g.setFont (juce::FontOptions (10.5f));
    g.drawText ("LILAC PRO v3.0 • M/S, DUAL 2520 & LIN-PHASE", 76, 32, 260, 16, juce::Justification::left);

    g.setColour (juce::Colour (0xff242030));
    g.fillRoundedRectangle (12, 64, 340, 446, 6.0f);
    g.fillRoundedRectangle (364, 64, 385, 446, 6.0f);
    g.fillRoundedRectangle (761, 64, 367, 446, 6.0f);

    g.setColour (juce::Colour (0xffdcd7f0));
    g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText ("COMPRESSOR & SSL-STYLE RATIO", 12, 72, 340, 20, juce::Justification::centred);
    g.drawText ("SIDECHAIN, DUAL 2520 & ANALYZER", 364, 72, 385, 20, juce::Justification::centred);
    g.drawText ("TRANSFER CURVE, VU & OUTPUT", 761, 72, 367, 20, juce::Justification::centred);

    g.setColour (juce::Colour (0xff1c1928));
    g.fillRoundedRectangle (378, 378, 357, 120, 5.0f);
    g.setColour (juce::Colour (0xffa5b9e1));
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText ("SMART TRACK ANALYZER v3.0 (5s - 15s)", 378, 383, 357, 16, juce::Justification::centred);

    g.setColour (juce::Colour (0xff322e44));
    g.fillRect (390, 442, 332, 8);
    if (audioProcessor.isAnalyzerActive()) {
        g.setColour (juce::Colour (0xff41c37d));
        g.fillRect (390.0f, 442.0f, 332.0f * audioProcessor.getAnalyzerProgress(), 8.0f);
    }
    g.setColour (juce::Colour (0xffb9b4d2));
    g.setFont (juce::FontOptions (10.5f));
    g.drawText (audioProcessor.getAnalyzerStatus(), 390, 456, 332, 32, juce::Justification::left);

    juce::Rectangle<float> curveRect (780.0f, 100.0f, 155.0f, 135.0f);
    g.setColour (juce::Colour (0xff181522));
    g.fillRect (curveRect);
    g.setColour (juce::Colour (0xff413c58));
    g.drawRect (curveRect, 1.0f);

    g.setColour (juce::Colour (0xff46425c));
    g.drawLine (curveRect.getX(), curveRect.getBottom(), curveRect.getRight(), curveRect.getY(), 1.0f);

    float thresh = *audioProcessor.apvts.getRawParameterValue ("thresh");
    int rIdx = (int)*audioProcessor.apvts.getRawParameterValue ("ratio");
    float ratio = API2500XAudioProcessor::kRatioVals[juce::jlimit (0, 5, rIdx)];
    juce::Path curvePath;
    for (int step = 0; step <= 155; ++step) {
        float inDB = -40.0f + ((float)step / 155.0f) * 40.0f;
        float gr = (inDB > thresh) ? (inDB - thresh) * (1.0f / ratio - 1.0f) : 0.0f;
        float outDB = inDB + gr;
        float px = curveRect.getX() + (float)step;
        float py = curveRect.getBottom() - ((outDB + 40.0f) / 40.0f) * curveRect.getHeight();
        py = juce::jlimit (curveRect.getY(), curveRect.getBottom(), py);
        if (step == 0) curvePath.startNewSubPath (px, py);
        else curvePath.lineTo (px, py);
    }
    g.setColour (juce::Colour (0xffa582f5));
    g.strokePath (curvePath, juce::PathStrokeType (2.0f));

    float envDB = juce::jlimit (-40.0f, 0.0f, audioProcessor.currentEnv_dB.load());
    float grDB  = audioProcessor.currentGR_dB.load();
    float outLiveDB = juce::jlimit (-40.0f, 0.0f, envDB + grDB);
    float dotX = curveRect.getX() + ((envDB + 40.0f) / 40.0f) * curveRect.getWidth();
    float dotY = curveRect.getBottom() - ((outLiveDB + 40.0f) / 40.0f) * curveRect.getHeight();
    g.setColour (juce::Colour (0xff5fe19b));
    g.fillEllipse (dotX - 4.0f, dotY - 4.0f, 8.0f, 8.0f);

    juce::Rectangle<float> vuRect (950.0f, 100.0f, 160.0f, 100.0f);
    g.setColour (juce::Colour (0xffe8c691));
    g.fillRoundedRectangle (vuRect, 4.0f);
    g.setColour (juce::Colour (0xff2d2319));
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText ("VU GAIN REDUCTION", vuRect.toNearestInt(), juce::Justification::centredBottom);

    float vuAngle = -0.72f * juce::MathConstants<float>::pi +
                    juce::jlimit (0.0f, 1.0f, std::abs (grDB) / 20.0f) * (0.44f * juce::MathConstants<float>::pi);
    float pivX = vuRect.getCentreX();
    float pivY = vuRect.getBottom() - 8.0f;
    g.setColour (juce::Colour (0xffb92323));
    g.drawLine (pivX, pivY, pivX + std::cos (vuAngle) * 74.0f, pivY + std::sin (vuAngle) * 74.0f, 2.0f);

    g.setColour (juce::Colour (0xff201c2d));
    g.fillRect (8, getHeight() - 36, getWidth() - 16, 28);
    g.setColour (juce::Colour (0xff8a6cd6));
    g.fillRoundedRectangle (14, getHeight() - 31, 38, 18, 3.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawText ("INFO", 14, getHeight() - 31, 38, 18, juce::Justification::centred);
    g.setColour (juce::Colour (0xffd2cde6));
    g.setFont (juce::FontOptions (11.0f));
    g.drawText (audioProcessor.getInfoText(), 62, getHeight() - 31, getWidth() - 80, 18, juce::Justification::left);
}

void API2500XAudioProcessorEditor::resized() {
    for (int i = 0; i < 4; ++i)
        bankBtns[i].setBounds (345 + i * 30, 18, 26, 26);

    historyBtn.setBounds (470, 18, 72, 26);
    lockBtn.setBounds    (548, 18, 56, 26);
    presetBox.setBounds  (612, 18, 155, 26);
    activeBtn.setBounds  (995, 18, 120, 26);

    inputLbl.setBounds   (28,  100, 80, 16); inputSlider.setBounds   (28,  116, 80, 86);
    threshLbl.setBounds  (142, 100, 80, 16); threshSlider.setBounds  (142, 116, 80, 86);
    ratioLbl.setBounds   (256, 100, 80, 16); ratioSlider.setBounds   (256, 116, 80, 86);

    attackLbl.setBounds  (80,  212, 80, 16); attackSlider.setBounds  (80,  228, 80, 86);
    releaseLbl.setBounds (200, 212, 80, 16); releaseSlider.setBounds (200, 228, 80, 86);

    kneeBox.setBounds    (28,  334, 94, 26);
    typeBox.setBounds    (134, 334, 96, 26);
    modeBox.setBounds    (242, 334, 94, 26);

    deltaBtn.setBounds      (28,  378, 94, 28);
    softClipBtn.setBounds   (134, 378, 96, 28);
    autoTargetBtn.setBounds (242, 378, 94, 28);

    scHpfLbl.setBounds   (382, 100, 80, 16); scHpfSlider.setBounds   (382, 116, 80, 86);
    linkLbl.setBounds    (516, 100, 80, 16); linkSlider.setBounds    (516, 116, 80, 86);
    widthLbl.setBounds   (650, 100, 80, 16); widthSlider.setBounds   (650, 116, 80, 86);

    driveLbl.setBounds   (382, 206, 80, 16); driveSlider.setBounds   (382, 222, 80, 86);
    biasLbl.setBounds    (516, 206, 80, 16); biasSlider.setBounds    (516, 222, 80, 86);
    scTiltLbl.setBounds  (650, 206, 80, 16); scTiltSlider.setBounds  (650, 222, 80, 86);

    coreBox.setBounds    (380, 314, 112, 24);
    oversBox.setBounds   (500, 314, 112, 24);
    phaseBox.setBounds   (620, 314, 112, 24);

    thrustBox.setBounds   (380, 344, 112, 24);
    scListenBtn.setBounds (500, 344, 112, 24);
    toneBtn.setBounds     (620, 344, 112, 24);

    anTimeBox.setBounds  (390, 405, 84, 26);
    anGoalBox.setBounds  (482, 405, 114, 26);
    analyzeBtn.setBounds (604, 405, 118, 26);

    resetMaxGrBtn.setBounds (950, 208, 160, 26);

    makeupLbl.setBounds (810, 265, 90, 16); makeupSlider.setBounds (810, 282, 90, 96);
    mixLbl.setBounds    (985, 265, 90, 16); mixSlider.setBounds    (985, 282, 90, 96);

    autoGainBtn.setBounds  (780, 405, 160, 28);
    gainMatchBtn.setBounds (950, 405, 160, 28);
}
