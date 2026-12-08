#include "PluginEditor.h"

namespace {
class HoverHelpListener : public juce::MouseListener {
public:
    HoverHelpListener (juce::String& targetStr, juce::String textToShow)
        : target (targetStr), text (std::move (textToShow)) {}

    void mouseEnter (const juce::MouseEvent&) override { target = text; }
    void mouseExit  (const juce::MouseEvent&) override { target.clear(); }

private:
    juce::String& target;
    juce::String text;
};

static std::vector<std::unique_ptr<HoverHelpListener>> gHoverListeners;

ThemePalette getThemePalette (int idx) {
    switch (idx) {
        case 1: // Classic API 2500 (Azul marino y rojo/azul estudio)
            return {
                juce::Colour (0xff121926), juce::Colour (0xff1a2436), juce::Colour (0xff1e293d), juce::Colour (0xff151e2e),
                juce::Colour (0xff3b82f6), juce::Colour (0xffef4444), juce::Colour (0xfff59e0b), juce::Colour (0xff60a5fa),
                juce::Colour (0xfff3e5ab), juce::Colour (0xffe2e8f0), juce::Colour (0xff94a3b8)
            };
        case 2: // Midnight Emerald (Carbon y verde esmeralda)
            return {
                juce::Colour (0xff111815), juce::Colour (0xff18231e), juce::Colour (0xff1c2923), juce::Colour (0xff131c18),
                juce::Colour (0xff10b981), juce::Colour (0xff34d399), juce::Colour (0xfffbbf24), juce::Colour (0xff6ee7b7),
                juce::Colour (0xffe6dec8), juce::Colour (0xffecfdf5), juce::Colour (0xff86efac)
            };
        case 3: // Warm Vintage Console (Marron calido y ambar)
            return {
                juce::Colour (0xff211915), juce::Colour (0xff2c211c), juce::Colour (0xff332721), juce::Colour (0xff241b17),
                juce::Colour (0xffd97706), juce::Colour (0xfff59e0b), juce::Colour (0xffef4444), juce::Colour (0xfffbbf24),
                juce::Colour (0xfff5deb3), juce::Colour (0xfffef3c7), juce::Colour (0xffd6c2a8)
            };
        case 4: // Stealth Neon (Grafito mate con cian y magenta)
            return {
                juce::Colour (0xff121216), juce::Colour (0xff1a1a22), juce::Colour (0xff20202a), juce::Colour (0xff16161d),
                juce::Colour (0xff06b6d4), juce::Colour (0xffec4899), juce::Colour (0xffa855f7), juce::Colour (0xff22d3ee),
                juce::Colour (0xffdcd6c8), juce::Colour (0xfff8fafc), juce::Colour (0xff94a3b8)
            };
        default: // 0: Lilac Pro (Original)
            return {
                juce::Colour (0xff1a1724), juce::Colour (0xff231f32), juce::Colour (0xff242030), juce::Colour (0xff1c1928),
                juce::Colour (0xffb191ec), juce::Colour (0xff5ec3e2), juce::Colour (0xffe1af55), juce::Colour (0xffe17d9b),
                juce::Colour (0xffe8c691), juce::Colour (0xffdcd7f0), juce::Colour (0xffb9afd7)
            };
    }
}
}

void LilacLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float rotaryStartAngle,
                                         float rotaryEndAngle, juce::Slider& slider)
{
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);
    auto radius = (float)juce::jmin (width / 2, height / 2) - 6.0f;
    auto centreX = (float)x + (float)width * 0.5f;
    auto centreY = (float)y + (float)height * 0.5f;
    auto rx = centreX - radius;
    auto ry = centreY - radius;
    auto rw = radius * 2.0f;
    auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setColour (palette.bgSubPanel.brighter (0.18f));
    g.fillEllipse (rx, ry, rw, rw);

    auto ringCol = slider.findColour (juce::Slider::rotarySliderOutlineColourId);
    g.setColour (ringCol.withAlpha (0.35f));
    g.drawEllipse (rx, ry, rw, rw, 2.4f);

    juce::Path valueArc;
    valueArc.addCentredArc (centreX, centreY, radius, radius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour (ringCol);
    g.strokePath (valueArc, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path p;
    auto pointerLength = radius * 0.68f;
    auto pointerThickness = 2.6f;
    p.addRoundedRectangle (-pointerThickness * 0.5f, -radius + 3.0f, pointerThickness, pointerLength, 1.2f);
    p.applyTransform (juce::AffineTransform::rotation (angle).translated (centreX, centreY));
    g.setColour (juce::Colours::white);
    g.fillPath (p);
}

void API2500XAudioProcessorEditor::bindHoverHelp (juce::Component& comp, const juce::String& helpText) {
    auto listener = std::make_unique<HoverHelpListener> (hoverInfoText, helpText);
    comp.addMouseListener (listener.get(), true);
    gHoverListeners.push_back (std::move (listener));
}

API2500XAudioProcessorEditor::API2500XAudioProcessorEditor (API2500XAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    gHoverListeners.clear();
    setLookAndFeel (&lilacLNF);
    setWantsKeyboardFocus (true);

    addAndMakeVisible (contentContainer);
    contentContainer.setSize (kBaseW, kBaseH);

    // Redimensionado libre con proporcion bloqueada desde esquina inferior derecha
    resizeConstrainer = std::make_unique<juce::ComponentBoundsConstrainer>();
    resizeConstrainer->setFixedAspectRatio ((double)kBaseW / (double)kBaseH);
    resizeConstrainer->setSizeLimits ((int)(kBaseW * 0.80), (int)(kBaseH * 0.80),
                                      (int)(kBaseW * 1.60), (int)(kBaseH * 1.60));
    resizerCorner = std::make_unique<juce::ResizableCornerComponent> (this, resizeConstrainer.get());
    addAndMakeVisible (*resizerCorner);
    setResizable (true, true);
    setResizeLimits ((int)(kBaseW * 0.80), (int)(kBaseH * 0.80),
                     (int)(kBaseW * 1.60), (int)(kBaseH * 1.60));

    const char* bankNames[4] = { "A", "B", "C", "D" };
    for (int i = 0; i < 4; ++i) {
        bankBtns[i].setButtonText (bankNames[i]);
        bankBtns[i].onClick = [this, i] { audioProcessor.switchBank (i); repaint(); };
        bindHoverHelp (bankBtns[i], "Banco " + juce::String (bankNames[i]) + ": cambia entre 4 memorias A/B/C/D independientes.");
        contentContainer.addAndMakeVisible (bankBtns[i]);
    }

    undoBtn.onClick = [this] { audioProcessor.undoHistory(); repaint(); };
    redoBtn.onClick = [this] { audioProcessor.redoHistory(); repaint(); };
    bindHoverHelp (undoBtn, "UNDO (Ctrl+Z): deshace el ultimo ajuste realizado.");
    bindHoverHelp (redoBtn, "REDO (Ctrl+Y): rehace el ajuste deshecho.");
    contentContainer.addAndMakeVisible (undoBtn);
    contentContainer.addAndMakeVisible (redoBtn);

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
    bindHoverHelp (historyBtn, "HISTORIAL: despliega los ultimos 25 cambios para volver a cualquier punto.");
    contentContainer.addAndMakeVisible (historyBtn);

    lockBtn.setClickingTogglesState (true);
    bindHoverHelp (lockBtn, "LOCK: mantiene Mix, SC HPF y Width fijos al cambiar de banco o preset.");
    contentContainer.addAndMakeVisible (lockBtn);

    refreshPresetList();
    presetBox.onChange = [this] {
        int selId = presetBox.getSelectedId();
        if (selId >= 1 && selId <= API2500XAudioProcessor::kNumPresets) {
            audioProcessor.setCurrentProgram (selId - 1);
        } else if (selId >= 100) {
            auto txt = presetBox.getText();
            if (txt.startsWith ("[USER] "))
                audioProcessor.loadUserPreset (txt.substring (7));
        }
        repaint();
    };
    bindHoverHelp (presetBox, "PRESETS: 26 presets de fabrica por categoria + tus presets personalizados.");
    contentContainer.addAndMakeVisible (presetBox);

    savePresetBtn.onClick = [this] { promptSaveUserPreset(); };
    delPresetBtn.onClick = [this] {
        auto txt = presetBox.getText();
        if (txt.startsWith ("[USER] ")) {
            audioProcessor.deleteUserPreset (txt.substring (7));
            refreshPresetList();
        } else {
            audioProcessor.setInfoText ("Selecciona un preset [USER] para poder eliminarlo.");
        }
    };
    bindHoverHelp (savePresetBtn, "SAVE: guarda el ajuste actual como preset de usuario en Documentos.");
    bindHoverHelp (delPresetBtn,  "DEL: borra el preset de usuario [USER] seleccionado.");
    contentContainer.addAndMakeVisible (savePresetBtn);
    contentContainer.addAndMakeVisible (delPresetBtn);

    themeBox.addItemList ({ "Tema: Lilac Pro", "Tema: Classic 2500", "Tema: Emerald", "Tema: Warm Vintage", "Tema: Stealth Neon" }, 1);
    bindHoverHelp (themeBox, "TEMAS DE COLOR: cambia la paleta visual del compresor (5 estilos disponibles).");
    contentContainer.addAndMakeVisible (themeBox);

    activeBtn.setClickingTogglesState (true);
    bindHoverHelp (activeBtn, "IN / ACTIVE: activa o pone en bypass general todo el procesamiento.");
    contentContainer.addAndMakeVisible (activeBtn);

    setupKnob (inputSlider,   inputLbl,   "INPUT",     "INPUT (-18 a +18 dB): ganancia de entrada antes del detector y VCA.", 0);
    setupKnob (threshSlider,  threshLbl,  "THRESHOLD", "THRESHOLD (-40 a 0 dB): nivel a partir del cual empieza la compresion.", 1);
    setupKnob (ratioSlider,   ratioLbl,   "RATIO",     "RATIO: relacion de compresion (1.5:1 hasta 10:1).", 0);
    setupKnob (attackSlider,  attackLbl,  "ATTACK",    "ATTACK: velocidad de reaccion ante transitorios (0.1 ms a 30 ms).", 1);
    setupKnob (releaseSlider, releaseLbl, "RELEASE",   "RELEASE: tiempo de recuperacion (50 ms a 1000 ms o modo Auto).", 1);
    setupKnob (holdSlider,    holdLbl,    "HOLD",      "HOLD (0-20 ms): retiene la reduccion antes de soltar para evitar distorsion en graves.", 2);

    setupKnob (scHpfSlider,   scHpfLbl,   "SC HPF",    "SC HPF (20-250 Hz): filtra graves en el detector para evitar bombeo.", 1);
    setupKnob (linkSlider,    linkLbl,    "L/R LINK",  "L/R LINK (0-100%): 0% dual-mono independiente, 100% estereo enlazado.", 0);
    setupKnob (widthSlider,   widthLbl,   "WIDTH",     "WIDTH (0-200%): estrecha o abre la imagen estereo / canal Side.", 0);
    setupKnob (driveSlider,   driveLbl,   "2520 DRIVE","2520 DRIVE (0-100%): saturacion armonica analogica tipo op-amp API 2520.", 2);
    setupKnob (biasSlider,    biasLbl,    "VCA BIAS",  "VCA BIAS (0-100%): asimetria armonica y calidez del circuito VCA.", 3);
    setupKnob (scTiltSlider,  scTiltLbl,  "SC TILT",   "SC TILT (-12 a +12 dB): inclina el detector hacia graves o agudos.", 1);

    setupKnob (makeupSlider,  makeupLbl,  "MAKEUP",    "MAKEUP (-18 a +18 dB): ganancia manual de compensacion de salida.", 3);
    setupKnob (mixSlider,     mixLbl,     "MIX",       "MIX (0-100%): mezcla paralela entre senal limpia (Dry) y comprimida (Wet).", 0);

    kneeBox.addItemList     ({ "Knee: Hard", "Knee: Med", "Knee: Soft" }, 1);
    typeBox.addItemList     ({ "New (FF)", "Old (FB)" }, 1);
    modeBox.addItemList     ({ "Stereo", "M/S" }, 1);
    coreBox.addItemList     ({ "Core: Steel", "Core: Nickel", "Core: Hybrid" }, 1);
    oversBox.addItemList    ({ "Overs: Off", "Overs: 2x", "Overs: 4x", "Overs: 8x" }, 1);
    phaseBox.addItemList    ({ "Min-Phase", "Lin-Phase" }, 1);
    thrustBox.addItemList   ({ "Thrust: Norm", "Thrust: Med", "Thrust: Loud" }, 1);
    headroomBox.addItemList ({ "Cal: -18dB", "Cal: -14dB", "Cal: -10dB" }, 1);
    trafoBox.addItemList    ({ "Trafo: Clean", "Trafo: Iron", "Trafo: Warm" }, 1);

    bindHoverHelp (kneeBox,     "KNEE: curvatura de entrada en compresion (Hard, Med o Soft).");
    bindHoverHelp (typeBox,     "TOPOLOGY: New (Feed-Forward preciso) u Old (Feed-Back clasico y musical).");
    bindHoverHelp (modeBox,     "MODE: Stereo tradicional o Mid/Side (procesa centro y lados por separado).");
    bindHoverHelp (coreBox,     "2520 CORE: nucleo Steel (pegada), Nickel (suave) o Hybrid.");
    bindHoverHelp (oversBox,    "OVERSAMPLING: antialiasing polifasico real (Off, 2x, 4x, 8x).");
    bindHoverHelp (phaseBox,    "OS PHASE: filtro Min-Phase (baja latencia) o Lin-Phase (fase lineal).");
    bindHoverHelp (thrustBox,   "THRUST: circuito de enfasis en agudos del detector para mantener graves firmes.");
    bindHoverHelp (headroomBox, "HEADROOM: calibracion de referencia (-18, -14 o -10 dBFS) para la saturacion.");
    bindHoverHelp (trafoBox,    "OUT TRAFO: transformador de salida Clean, Iron (firme) o Warm (calido).");

    for (auto* cb : { &kneeBox, &typeBox, &modeBox, &coreBox, &oversBox, &phaseBox, &thrustBox, &headroomBox, &trafoBox }) {
        cb->setScrollWheelEnabled (true);
        contentContainer.addAndMakeVisible (*cb);
    }

    bindHoverHelp (deltaBtn,      "DELTA: escucha unicamente la diferencia que esta comprimiendo o anadiendo.");
    bindHoverHelp (softClipBtn,   "SOFT CLIP: limitador suave de salida para controlar picos rapidos.");
    bindHoverHelp (autoTargetBtn, "AUTO-TARGET: adapta dinamicamente el Threshold al nivel de la senal.");
    bindHoverHelp (scListenBtn,   "SC LISTEN: monitoriza la senal filtrada que llega al detector.");
    bindHoverHelp (toneBtn,       "TONE 2520: activa o desactiva la etapa de saturacion del op-amp 2520.");
    bindHoverHelp (extScBtn,      "EXT SC: activa la entrada de Sidechain externo enviada desde el DAW.");
    bindHoverHelp (autoGainBtn,   "AUTO GAIN: compensacion automatica estimada segun Threshold y Ratio.");
    bindHoverHelp (gainMatchBtn,  "GAIN MATCH: iguala automaticamente el volumen RMS de salida con el de entrada.");

    for (auto* b : { &deltaBtn, &softClipBtn, &autoTargetBtn, &scListenBtn, &toneBtn, &extScBtn, &autoGainBtn, &gainMatchBtn }) {
        b->setClickingTogglesState (true);
        contentContainer.addAndMakeVisible (*b);
    }

    resetMaxGrBtn.onClick = [this] { audioProcessor.resetMaxGR(); };
    bindHoverHelp (resetMaxGrBtn, "MAX GR: pico maximo de reduccion y picos IN/OUT; pulsa para reiniciar a 0.");
    contentContainer.addAndMakeVisible (resetMaxGrBtn);

    for (int s = 5; s <= 15; ++s)
        anTimeBox.addItem (juce::String (s) + " sec", s);
    anGoalBox.addItemList ({ "Glue / Bus", "Punch", "Leveling" }, 1);
    analyzeBtn.onClick = [this] { audioProcessor.startAnalyzer(); };

    bindHoverHelp (anTimeBox,  "ANALYZER TIME: tiempo de escucha (5 a 15 s) para analizar la pista.");
    bindHoverHelp (anGoalBox,  "ANALYZER GOAL: objetivo del ajuste automatico (Glue/Bus, Punch o Leveling).");
    bindHoverHelp (analyzeBtn, "ANALYZE: analiza la dinamica de la pista y configura Threshold, Ratio y Attack.");

    anTimeBox.setScrollWheelEnabled (true);
    anGoalBox.setScrollWheelEnabled (true);
    contentContainer.addAndMakeVisible (anTimeBox);
    contentContainer.addAndMakeVisible (anGoalBox);
    contentContainer.addAndMakeVisible (analyzeBtn);

    inputAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "input", inputSlider);
    threshAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "thresh", threshSlider);
    ratioAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "ratio", ratioSlider);
    attackAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "attack", attackSlider);
    releaseAtt = std::make_unique<SliderAtt> (audioProcessor.apvts, "release", releaseSlider);
    holdAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "hold", holdSlider);

    scHpfAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "schpf", scHpfSlider);
    linkAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "link", linkSlider);
    widthAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "width", widthSlider);
    driveAtt   = std::make_unique<SliderAtt> (audioProcessor.apvts, "drive", driveSlider);
    biasAtt    = std::make_unique<SliderAtt> (audioProcessor.apvts, "bias", biasSlider);
    scTiltAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "sctilt", scTiltSlider);

    makeupAtt  = std::make_unique<SliderAtt> (audioProcessor.apvts, "makeup", makeupSlider);
    mixAtt     = std::make_unique<SliderAtt> (audioProcessor.apvts, "mix", mixSlider);

    kneeAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "knee", kneeBox);
    typeAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "type", typeBox);
    modeAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "mode", modeBox);
    coreAtt     = std::make_unique<ComboAtt> (audioProcessor.apvts, "core2520", coreBox);
    oversAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "overs", oversBox);
    phaseAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "os_phase", phaseBox);
    thrustAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "thrust", thrustBox);
    headroomAtt = std::make_unique<ComboAtt> (audioProcessor.apvts, "headroom", headroomBox);
    trafoAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "trafo", trafoBox);
    anTimeAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "an_time", anTimeBox);
    anGoalAtt   = std::make_unique<ComboAtt> (audioProcessor.apvts, "an_goal", anGoalBox);
    themeAtt    = std::make_unique<ComboAtt> (audioProcessor.apvts, "theme", themeBox);

    deltaAtt      = std::make_unique<BtnAtt> (audioProcessor.apvts, "delta", deltaBtn);
    softClipAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "softclip", softClipBtn);
    autoTargetAtt = std::make_unique<BtnAtt> (audioProcessor.apvts, "autotarget", autoTargetBtn);
    scListenAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "sclisten", scListenBtn);
    toneAtt       = std::make_unique<BtnAtt> (audioProcessor.apvts, "tone2520", toneBtn);
    extScAtt      = std::make_unique<BtnAtt> (audioProcessor.apvts, "extsc", extScBtn);
    autoGainAtt   = std::make_unique<BtnAtt> (audioProcessor.apvts, "autogain", autoGainBtn);
    gainMatchAtt  = std::make_unique<BtnAtt> (audioProcessor.apvts, "gainmatch", gainMatchBtn);
    activeAtt     = std::make_unique<BtnAtt> (audioProcessor.apvts, "active", activeBtn);
    lockAtt       = std::make_unique<BtnAtt> (audioProcessor.apvts, "lock", lockBtn);

    applyTheme (0);
    setSize (kBaseW, kBaseH);
    startTimerHz (30);
}

API2500XAudioProcessorEditor::~API2500XAudioProcessorEditor() {
    setLookAndFeel (nullptr);
    gHoverListeners.clear();
}

void API2500XAudioProcessorEditor::refreshPresetList() {
    int prevId = presetBox.getSelectedId();
    presetBox.clear (juce::dontSendNotification);
    for (int i = 0; i < API2500XAudioProcessor::kNumPresets; ++i)
        presetBox.addItem (API2500XAudioProcessor::kFactoryPresets[i].name, i + 1);

    auto userNames = audioProcessor.getUserPresetNames();
    if (userNames.size() > 0) {
        presetBox.addSeparator();
        for (int i = 0; i < userNames.size(); ++i)
            presetBox.addItem ("[USER] " + userNames[i], 100 + i);
    }
    presetBox.setSelectedId (prevId > 0 ? prevId : 1, juce::dontSendNotification);
}

void API2500XAudioProcessorEditor::promptSaveUserPreset() {
    auto* aw = new juce::AlertWindow ("Guardar Preset de Usuario",
                                      "Escribe un nombre para guardar este ajuste:",
                                      juce::MessageBoxIconType::NoIcon);
    aw->addTextEditor ("name", "Mi Preset", "Nombre:");
    aw->addButton ("Guardar", 1, juce::KeyPress (juce::KeyPress::returnKey));
    aw->addButton ("Cancelar", 0, juce::KeyPress (juce::KeyPress::escapeKey));
    aw->enterModalState (true, juce::ModalCallbackFunction::create ([this, aw] (int res) {
        if (res == 1) {
            auto name = aw->getTextEditorContents ("name");
            if (audioProcessor.saveUserPreset (name)) {
                refreshPresetList();
                for (int i = 0; i < presetBox.getNumItems(); ++i) {
                    if (presetBox.getItemText (i) == "[USER] " + name.trim()) {
                        presetBox.setSelectedItemIndex (i, juce::dontSendNotification);
                        break;
                    }
                }
            }
        }
        delete aw;
    }));
}

void API2500XAudioProcessorEditor::applyTheme (int themeIdx) {
    if (themeIdx == lastThemeIdx) return;
    lastThemeIdx = themeIdx;
    currentPalette = getThemePalette (themeIdx);
    lilacLNF.setPalette (currentPalette);

    auto getCol = [this] (int role) {
        if (role == 1) return currentPalette.accentSecondary;
        if (role == 2) return currentPalette.accentWarm;
        if (role == 3) return currentPalette.accentPink;
        return currentPalette.accentPrimary;
    };

    inputSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    threshSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    ratioSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    attackSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    releaseSlider.setColour (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    holdSlider.setColour    (juce::Slider::rotarySliderOutlineColourId, getCol (2));
    scHpfSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    linkSlider.setColour    (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    widthSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (0));
    driveSlider.setColour   (juce::Slider::rotarySliderOutlineColourId, getCol (2));
    biasSlider.setColour    (juce::Slider::rotarySliderOutlineColourId, getCol (3));
    scTiltSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (1));
    makeupSlider.setColour  (juce::Slider::rotarySliderOutlineColourId, getCol (3));
    mixSlider.setColour     (juce::Slider::rotarySliderOutlineColourId, getCol (0));

    repaint();
}

void API2500XAudioProcessorEditor::setupKnob (juce::Slider& s, juce::Label& l, const juce::String& name,
                                               const juce::String& helpText, int colorRole) {
    juce::ignoreUnused (colorRole);
    s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 17);
    s.setScrollWheelEnabled (true);
    s.onDragEnd = [this, name] { audioProcessor.pushHistory (name); };
    s.onValueChange = [this, &s, name] {
        if (!s.isMouseButtonDown())
            audioProcessor.pushHistory (name);
    };
    bindHoverHelp (s, helpText);
    contentContainer.addAndMakeVisible (s);

    l.setText (name, juce::dontSendNotification);
    l.setJustificationType (juce::Justification::centred);
    l.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    bindHoverHelp (l, helpText);
    contentContainer.addAndMakeVisible (l);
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
    int th = (int)*audioProcessor.apvts.getRawParameterValue ("theme");
    applyTheme (th);

    undoBtn.setEnabled (audioProcessor.canUndo());
    redoBtn.setEnabled (audioProcessor.canRedo());

    // Balistica real del VU (subida rapida, caida suave + peak hold)
    float rawGr = std::abs (audioProcessor.currentGR_dB.load());
    if (rawGr > smoothVuGr)
        smoothVuGr = 0.65f * rawGr + 0.35f * smoothVuGr;
    else
        smoothVuGr = 0.86f * smoothVuGr + 0.14f * rawGr;

    if (smoothVuGr >= vuPeakHold) {
        vuPeakHold = smoothVuGr;
        vuPeakHoldFrames = 45;
    } else if (vuPeakHoldFrames > 0) {
        vuPeakHoldFrames--;
    } else {
        vuPeakHold = std::max (smoothVuGr, vuPeakHold - 0.25f);
    }

    float maxGr = audioProcessor.maxGR_dB.load();
    resetMaxGrBtn.setButtonText ("MAX GR: -" + juce::String (maxGr, 1) + " dB");
    repaint();
}

void API2500XAudioProcessorEditor::paint (juce::Graphics& g) {
    g.setImageResamplingQuality (juce::Graphics::highResamplingQuality);

    float scaleX = (float)getWidth() / (float)kBaseW;
    float scaleY = (float)getHeight() / (float)kBaseH;
    g.addTransform (juce::AffineTransform::scale (scaleX, scaleY));

    g.fillAll (currentPalette.bgMain);

    // Cabecera
    g.setColour (currentPalette.bgHeader);
    g.fillRoundedRectangle (8.0f, 8.0f, (float)kBaseW - 16.0f, 48.0f, 5.0f);

    g.setColour (currentPalette.accentPrimary.darker (0.15f));
    g.fillRoundedRectangle (16.0f, 14.0f, 44.0f, 34.0f, 5.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f, juce::Font::bold));
    g.drawText ("API", 16, 14, 44, 34, juce::Justification::centred);

    g.setFont (juce::FontOptions (17.0f, juce::Font::bold));
    g.drawText ("2500-X", 68, 12, 100, 22, juce::Justification::left);
    g.setColour (currentPalette.textDim);
    g.setFont (juce::FontOptions (9.8f));
    g.drawText ("LILAC PRO v3.1 • M/S, DUAL 2520 & 8x OS", 68, 32, 215, 16, juce::Justification::left);

    // 3 Paneles principales
    g.setColour (currentPalette.bgPanel);
    g.fillRoundedRectangle (12.0f, 64.0f, 352.0f, 474.0f, 6.0f);
    g.fillRoundedRectangle (376.0f, 64.0f, 392.0f, 474.0f, 6.0f);
    g.fillRoundedRectangle (780.0f, 64.0f, 388.0f, 474.0f, 6.0f);

    g.setColour (currentPalette.textMain);
    g.setFont (juce::FontOptions (11.5f, juce::Font::bold));
    g.drawText ("COMPRESSOR & SSL-STYLE RATIO", 12, 72, 352, 20, juce::Justification::centred);
    g.drawText ("SIDECHAIN, DUAL 2520 & ANALYZER", 376, 72, 392, 20, juce::Justification::centred);
    g.drawText ("TRANSFER CURVE, VU & OUTPUT", 780, 72, 388, 20, juce::Justification::centred);

    // Subpanel Analyzer
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (390.0f, 408.0f, 364.0f, 118.0f, 5.0f);
    g.setColour (currentPalette.accentSecondary);
    g.setFont (juce::FontOptions (10.5f, juce::Font::bold));
    g.drawText ("SMART TRACK ANALYZER v3.1 (5s - 15s)", 390, 413, 364, 16, juce::Justification::centred);

    g.setColour (currentPalette.bgPanel.brighter (0.15f));
    g.fillRect (402, 470, 340, 8);
    if (audioProcessor.isAnalyzerActive()) {
        g.setColour (juce::Colour (0xff41c37d));
        g.fillRect (402.0f, 470.0f, 340.0f * audioProcessor.getAnalyzerProgress(), 8.0f);
    }
    g.setColour (currentPalette.textDim);
    g.setFont (juce::FontOptions (10.2f));
    g.drawText (audioProcessor.getAnalyzerStatus(), 402, 483, 340, 34, juce::Justification::left);

    // --- 1. GRAFICA DE CURVA CON AREA DE REDUCCION Y UNIDADES dB ---
    juce::Rectangle<float> curveRect (796.0f, 100.0f, 150.0f, 142.0f);
    g.setColour (currentPalette.bgSubPanel);
    g.fillRect (curveRect);
    g.setColour (currentPalette.accentPrimary.withAlpha (0.4f));
    g.drawRect (curveRect, 1.0f);

    g.setFont (juce::FontOptions (8.5f));
    const float dbTicks[3] = { -40.0f, -20.0f, 0.0f };
    for (float tDb : dbTicks) {
        float norm = (tDb + 40.0f) / 40.0f;
        float gy = curveRect.getBottom() - norm * curveRect.getHeight();
        float gx = curveRect.getX() + norm * curveRect.getWidth();
        g.setColour (currentPalette.bgPanel.brighter (0.1f));
        g.drawHorizontalLine ((int)gy, curveRect.getX() + 1.0f, curveRect.getRight() - 1.0f);
        g.drawVerticalLine ((int)gx, curveRect.getY() + 1.0f, curveRect.getBottom() - 1.0f);
        g.setColour (currentPalette.textDim);
        g.drawText (juce::String ((int)tDb), (int)curveRect.getX() + 3, (int)gy - 10, 26, 10, juce::Justification::left);
    }

    // Linea vertical de Threshold en la curva
    float thresh = *audioProcessor.apvts.getRawParameterValue ("thresh");
    float thNorm = juce::jlimit (0.0f, 1.0f, (thresh + 40.0f) / 40.0f);
    float thX = curveRect.getX() + thNorm * curveRect.getWidth();
    g.setColour (currentPalette.accentWarm.withAlpha (0.45f));
    g.drawVerticalLine ((int)thX, curveRect.getY() + 1.0f, curveRect.getBottom() - 1.0f);

    // Linea de referencia 1:1
    g.setColour (currentPalette.textDim.withAlpha (0.35f));
    g.drawLine (curveRect.getX(), curveRect.getBottom(), curveRect.getRight(), curveRect.getY(), 1.0f);

    int rIdx = (int)*audioProcessor.apvts.getRawParameterValue ("ratio");
    float ratio = API2500XAudioProcessor::kRatioVals[juce::jlimit (0, 5, rIdx)];
    juce::Path curvePath;
    juce::Path shadePath;
    shadePath.startNewSubPath (curveRect.getX(), curveRect.getBottom());

    for (int step = 0; step <= 150; ++step) {
        float inDB = -40.0f + ((float)step / 150.0f) * 40.0f;
        float gr = (inDB > thresh) ? (inDB - thresh) * (1.0f / ratio - 1.0f) : 0.0f;
        float outDB = inDB + gr;
        float px = curveRect.getX() + (float)step;
        float py = curveRect.getBottom() - ((outDB + 40.0f) / 40.0f) * curveRect.getHeight();
        py = juce::jlimit (curveRect.getY(), curveRect.getBottom(), py);
        if (step == 0) curvePath.startNewSubPath (px, py);
        else curvePath.lineTo (px, py);
        shadePath.lineTo (px, py);
    }
    shadePath.lineTo (curveRect.getRight(), curveRect.getY());
    shadePath.closeSubPath();

    g.setColour (currentPalette.accentPrimary.withAlpha (0.16f));
    g.fillPath (shadePath);

    g.setColour (currentPalette.accentPrimary);
    g.strokePath (curvePath, juce::PathStrokeType (2.0f));

    float envDB = juce::jlimit (-40.0f, 0.0f, audioProcessor.currentEnv_dB.load());
    float grDB  = audioProcessor.currentGR_dB.load();
    float outLiveDB = juce::jlimit (-40.0f, 0.0f, envDB + grDB);
    float dotX = curveRect.getX() + ((envDB + 40.0f) / 40.0f) * curveRect.getWidth();
    float dotY = curveRect.getBottom() - ((outLiveDB + 40.0f) / 40.0f) * curveRect.getHeight();
    g.setColour (juce::Colour (0xff5fe19b));
    g.fillEllipse (dotX - 4.0f, dotY - 4.0f, 8.0f, 8.0f);

    float absGr = std::abs (grDB);
    g.setColour (juce::Colour (0xff5fe19b));
    g.setFont (juce::FontOptions (9.2f, juce::Font::bold));
    g.drawText ("GR: -" + juce::String (absGr, 1) + " dB", (int)curveRect.getRight() - 62, (int)curveRect.getY() + 3, 59, 13, juce::Justification::right);

    // --- 2. VUMETRO ANALOGICO CON INDICADOR DE COMPRESION, LED ACTIVO Y AGUJA DE PICO ---
    juce::Rectangle<float> vuRect (954.0f, 100.0f, 156.0f, 106.0f);
    g.setColour (currentPalette.vuFace);
    g.fillRoundedRectangle (vuRect, 4.0f);
    g.setColour (juce::Colour (0xff5c4932));
    g.drawRoundedRectangle (vuRect, 4.0f, 1.2f);

    // LED indicador de actividad de compresion dentro del vumetro
    bool isCompressing = absGr > 0.15f;
    juce::Colour ledCol = !isCompressing ? juce::Colour (0xff6b5e4c)
                        : (absGr > 8.0f ? juce::Colour (0xffdc2626) : juce::Colour (0xff16a34a));
    g.setColour (ledCol);
    g.fillEllipse (vuRect.getX() + 8.0f, vuRect.getY() + 7.0f, 8.0f, 8.0f);
    g.setColour (juce::Colour (0xff2d2319));
    g.setFont (juce::FontOptions (8.0f, juce::Font::bold));
    g.drawText (isCompressing ? "COMP" : "IDLE", (int)vuRect.getX() + 19, (int)vuRect.getY() + 5, 34, 12, juce::Justification::left);

    float pivX = vuRect.getCentreX();
    float pivY = vuRect.getBottom() - 15.0f;
    const int vuScaleDb[6] = { 0, 2, 5, 10, 15, 20 };
    g.setFont (juce::FontOptions (8.2f, juce::Font::bold));

    for (int d : vuScaleDb) {
        float frac = juce::jlimit (0.0f, 1.0f, (float)d / 20.0f);
        float ang = (-0.72f + frac * 0.44f) * juce::MathConstants<float>::pi;
        float x1 = pivX + std::cos (ang) * 52.0f;
        float y1 = pivY + std::sin (ang) * 52.0f;
        float x2 = pivX + std::cos (ang) * 59.0f;
        float y2 = pivY + std::sin (ang) * 59.0f;

        g.setColour (d >= 10 ? juce::Colour (0xffb92323) : juce::Colour (0xff2d2319));
        g.drawLine (x1, y1, x2, y2, 1.4f);

        float tx = pivX + std::cos (ang) * 67.0f;
        float ty = pivY + std::sin (ang) * 67.0f;
        g.drawText (d == 0 ? "0" : ("-" + juce::String (d)), (int)tx - 11, (int)ty - 6, 22, 12, juce::Justification::centred);
    }

    // Aguja fantasma de Peak Hold en el vumetro
    if (vuPeakHold > 0.2f) {
        float pkAngle = (-0.72f + juce::jlimit (0.0f, 1.0f, vuPeakHold / 20.0f) * 0.44f) * juce::MathConstants<float>::pi;
        g.setColour (juce::Colour (0xffd97706).withAlpha (0.75f));
        g.drawLine (pivX, pivY, pivX + std::cos (pkAngle) * 60.0f, pivY + std::sin (pkAngle) * 60.0f, 1.3f);
    }

    // Aguja principal balistica del VU
    float vuAngle = (-0.72f + juce::jlimit (0.0f, 1.0f, smoothVuGr / 20.0f) * 0.44f) * juce::MathConstants<float>::pi;
    g.setColour (juce::Colour (0xffb92323));
    g.drawLine (pivX, pivY, pivX + std::cos (vuAngle) * 62.0f, pivY + std::sin (vuAngle) * 62.0f, 2.2f);
    g.fillEllipse (pivX - 3.5f, pivY - 3.5f, 7.0f, 7.0f);

    g.setColour (juce::Colour (0xff2d2319));
    g.setFont (juce::FontOptions (9.2f, juce::Font::bold));
    g.drawText ("GR: -" + juce::String (smoothVuGr, 1) + " dB", (int)vuRect.getX(), (int)vuRect.getBottom() - 14, (int)vuRect.getWidth(), 13, juce::Justification::centred);

    // --- 3. BARRAS LED VERTICALES IN / GR / OUT CON PEAK HOLD ---
    float inDb  = juce::jlimit (-60.0f, 0.0f, audioProcessor.inLevel_dB.load());
    float outDb = juce::jlimit (-60.0f, 0.0f, audioProcessor.outLevel_dB.load());
    float inPk  = juce::jlimit (-60.0f, 0.0f, audioProcessor.inPeak_dB.load());
    float outPk = juce::jlimit (-60.0f, 0.0f, audioProcessor.outPeak_dB.load());

    auto drawVertMeter = [&] (float mx, float my, float mw, float mh, float normVal, float normPeak, juce::Colour fillCol, const juce::String& tag) {
        g.setColour (currentPalette.bgSubPanel);
        g.fillRoundedRectangle (mx, my, mw, mh, 2.0f);
        float fillH = juce::jlimit (0.0f, 1.0f, normVal) * mh;
        g.setColour (fillCol);
        g.fillRect (mx + 1.0f, my + mh - fillH, mw - 2.0f, fillH);
        if (normPeak > 0.02f) {
            float pkY = my + mh - juce::jlimit (0.0f, 1.0f, normPeak) * mh;
            g.setColour (juce::Colours::white);
            g.fillRect (mx + 1.0f, pkY, mw - 2.0f, 1.5f);
        }
        g.setColour (currentPalette.textDim);
        g.setFont (juce::FontOptions (7.5f, juce::Font::bold));
        g.drawText (tag, (int)mx - 2, (int)(my + mh + 2.0f), (int)mw + 4, 10, juce::Justification::centred);
    };

    float inNorm  = (inDb + 60.0f) / 60.0f;
    float outNorm = (outDb + 60.0f) / 60.0f;
    float grBarNorm = juce::jlimit (0.0f, 1.0f, smoothVuGr / 20.0f);

    drawVertMeter (1116.0f, 100.0f, 11.0f, 128.0f, inNorm,  (inPk + 60.0f) / 60.0f,  currentPalette.accentSecondary, "IN");
    drawVertMeter (1131.0f, 100.0f, 11.0f, 128.0f, grBarNorm, vuPeakHold / 20.0f,     currentPalette.accentWarm,      "GR");
    drawVertMeter (1146.0f, 100.0f, 11.0f, 128.0f, outNorm, (outPk + 60.0f) / 60.0f, currentPalette.accentPrimary,   "OUT");

    // --- BARRA DE CORRELACION DE FASE (-1 a +1) ---
    float corr = audioProcessor.phaseCorrelation.load();
    juce::Rectangle<float> phaseRect (664.0f, 204.0f, 88.0f, 10.0f);
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (phaseRect, 2.0f);
    float midX = phaseRect.getCentreX();
    float barW = std::abs (corr) * (phaseRect.getWidth() * 0.48f);
    g.setColour (corr >= 0.0f ? juce::Colour (0xff41c37d) : juce::Colour (0xffef4444));
    if (corr >= 0.0f) g.fillRect (midX, phaseRect.getY() + 1.0f, barW, phaseRect.getHeight() - 2.0f);
    else              g.fillRect (midX - barW, phaseRect.getY() + 1.0f, barW, phaseRect.getHeight() - 2.0f);
    g.setColour (currentPalette.textDim);
    g.setFont (juce::FontOptions (7.5f));
    g.drawText ("PHASE: " + juce::String (corr, 2), (int)phaseRect.getX(), (int)phaseRect.getBottom() + 1, (int)phaseRect.getWidth(), 10, juce::Justification::centred);

    // --- LECTURA NUMERICA IN / OUT EN dB ---
    g.setColour (currentPalette.bgSubPanel);
    g.fillRoundedRectangle (796.0f, 488.0f, 356.0f, 26.0f, 4.0f);
    g.setColour (currentPalette.textMain);
    g.setFont (juce::FontOptions (10.2f, juce::Font::bold));
    g.drawText ("IN: " + juce::String (inDb, 1) + " dB   |   GR: -" + juce::String (smoothVuGr, 1) + " dB   |   OUT: " + juce::String (outDb, 1) + " dB",
                800, 491, 348, 20, juce::Justification::centred);

    // --- BARRA INFERIOR DE AYUDA CONTEXTUAL ---
    g.setColour (currentPalette.bgHeader);
    g.fillRoundedRectangle (8.0f, (float)kBaseH - 36.0f, (float)kBaseW - 16.0f, 28.0f, 4.0f);
    g.setColour (currentPalette.accentPrimary.darker (0.15f));
    g.fillRoundedRectangle (14.0f, (float)kBaseH - 31.0f, 38.0f, 18.0f, 3.0f);
    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
    g.drawText ("INFO", 14, kBaseH - 31, 38, 18, juce::Justification::centred);

    juce::String bottomText = hoverInfoText.isNotEmpty() ? hoverInfoText : audioProcessor.getInfoText();
    g.setColour (hoverInfoText.isNotEmpty() ? currentPalette.textMain : currentPalette.textDim);
    g.setFont (juce::FontOptions (11.0f));
    g.drawText (bottomText, 62, kBaseH - 31, kBaseW - 95, 18, juce::Justification::left);
}

void API2500XAudioProcessorEditor::resized() {
    float scaleX = (float)getWidth() / (float)kBaseW;
    float scaleY = (float)getHeight() / (float)kBaseH;
    contentContainer.setTransform (juce::AffineTransform::scale (scaleX, scaleY));
    contentContainer.setBounds (0, 0, kBaseW, kBaseH);

    if (resizerCorner != nullptr)
        resizerCorner->setBounds (getWidth() - 16, getHeight() - 16, 16, 16);

    // Barra superior
    for (int i = 0; i < 4; ++i)
        bankBtns[i].setBounds (288 + i * 26, 18, 23, 26);

    undoBtn.setBounds       (398, 18, 46, 26);
    redoBtn.setBounds       (447, 18, 46, 26);
    historyBtn.setBounds    (496, 18, 44, 26);
    lockBtn.setBounds       (543, 18, 46, 26);
    presetBox.setBounds     (595, 18, 182, 26);
    savePresetBtn.setBounds (780, 18, 44, 26);
    delPresetBtn.setBounds  (827, 18, 36, 26);
    themeBox.setBounds      (870, 18, 168, 26);
    activeBtn.setBounds     (1046, 18, 118, 26);

    // Panel Izquierdo: Compresor + Hold
    inputLbl.setBounds   (26,  100, 78, 15); inputSlider.setBounds   (26,  115, 78, 84);
    threshLbl.setBounds  (148, 100, 78, 15); threshSlider.setBounds  (148, 115, 78, 84);
    ratioLbl.setBounds   (270, 100, 78, 15); ratioSlider.setBounds   (270, 115, 78, 84);

    attackLbl.setBounds  (26,  214, 78, 15); attackSlider.setBounds  (26,  229, 78, 84);
    releaseLbl.setBounds (148, 214, 78, 15); releaseSlider.setBounds (148, 229, 78, 84);
    holdLbl.setBounds    (270, 214, 78, 15); holdSlider.setBounds    (270, 229, 78, 84);

    kneeBox.setBounds    (26,  338, 102, 26);
    typeBox.setBounds    (137, 338, 102, 26);
    modeBox.setBounds    (248, 338, 102, 26);

    deltaBtn.setBounds      (26,  380, 102, 28);
    softClipBtn.setBounds   (137, 380, 102, 28);
    autoTargetBtn.setBounds (248, 380, 102, 28);

    // Panel Central: Sidechain, Dual 2520, Headroom, Trafo y Analyzer
    scHpfLbl.setBounds   (394, 100, 78, 15); scHpfSlider.setBounds   (394, 115, 78, 84);
    linkLbl.setBounds    (532, 100, 78, 15); linkSlider.setBounds    (532, 115, 78, 84);
    widthLbl.setBounds   (670, 100, 78, 15); widthSlider.setBounds   (670, 115, 78, 84);

    driveLbl.setBounds   (394, 218, 78, 15); driveSlider.setBounds   (394, 233, 78, 84);
    biasLbl.setBounds    (532, 218, 78, 15); biasSlider.setBounds    (532, 233, 78, 84);
    scTiltLbl.setBounds  (670, 218, 78, 15); scTiltSlider.setBounds  (670, 233, 78, 84);

    coreBox.setBounds     (390, 326, 116, 22);
    oversBox.setBounds    (514, 326, 116, 22);
    phaseBox.setBounds    (638, 326, 116, 22);

    thrustBox.setBounds   (390, 352, 116, 22);
    headroomBox.setBounds (514, 352, 116, 22);
    trafoBox.setBounds    (638, 352, 116, 22);

    extScBtn.setBounds    (390, 378, 116, 22);
    scListenBtn.setBounds (514, 378, 116, 22);
    toneBtn.setBounds     (638, 378, 116, 22);

    anTimeBox.setBounds  (402, 434, 86, 26);
    anGoalBox.setBounds  (496, 434, 118, 26);
    analyzeBtn.setBounds (622, 434, 120, 26);

    // Panel Derecho: Curva, VU, Barras LED y Output
    resetMaxGrBtn.setBounds (954, 212, 156, 26);

    makeupLbl.setBounds (832, 286, 92, 16); makeupSlider.setBounds (832, 303, 92, 98);
    mixLbl.setBounds    (1018, 286, 92, 16); mixSlider.setBounds   (1018, 303, 92, 98);

    autoGainBtn.setBounds  (796, 444, 170, 28);
    gainMatchBtn.setBounds (982, 444, 170, 28);
}
