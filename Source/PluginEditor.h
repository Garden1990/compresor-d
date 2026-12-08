#pragma once
#include "PluginProcessor.h"

struct ThemePalette {
    juce::Colour bgMain;
    juce::Colour bgHeader;
    juce::Colour bgPanel;
    juce::Colour bgSubPanel;
    juce::Colour accentPrimary;
    juce::Colour accentSecondary;
    juce::Colour accentWarm;
    juce::Colour accentPink;
    juce::Colour vuFace;
    juce::Colour textMain;
    juce::Colour textDim;
};

class LilacLookAndFeel : public juce::LookAndFeel_V4 {
public:
    void setPalette (const ThemePalette& p) { palette = p; }
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override;
private:
    ThemePalette palette;
};

class API2500XAudioProcessorEditor : public juce::AudioProcessorEditor,
                                      private juce::Timer {
public:
    explicit API2500XAudioProcessorEditor (API2500XAudioProcessor&);
    ~API2500XAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress& key) override;

private:
    void timerCallback() override;
    void applyTheme (int themeIdx);
    void refreshPresetList();
    void promptSaveUserPreset();
    void setupKnob (juce::Slider& s, juce::Label& l, const juce::String& name,
                    const juce::String& helpText, int colorRole);
    void bindHoverHelp (juce::Component& comp, const juce::String& helpText);

    static constexpr int kBaseW = 1180;
    static constexpr int kBaseH = 590;

    API2500XAudioProcessor& audioProcessor;
    LilacLookAndFeel lilacLNF;
    ThemePalette currentPalette;
    int lastThemeIdx = -1;

    // Suavizado balistico del VU y medidores LED
    float smoothVuGr = 0.0f;
    float vuPeakHold = 0.0f;
    int vuPeakHoldFrames = 0;

    juce::Component contentContainer;
    std::unique_ptr<juce::ComponentBoundsConstrainer> resizeConstrainer;
    std::unique_ptr<juce::ResizableCornerComponent> resizerCorner;

    juce::String hoverInfoText;

    // Barra superior
    juce::TextButton bankBtns[4];
    juce::TextButton undoBtn { "UNDO" };
    juce::TextButton redoBtn { "REDO" };
    juce::TextButton historyBtn { "HIST" };
    juce::TextButton lockBtn { "LOCK" };
    juce::ComboBox presetBox;
    juce::TextButton savePresetBtn { "SAVE" };
    juce::TextButton delPresetBtn { "DEL" };
    juce::ComboBox themeBox;
    juce::TextButton activeBtn { "IN / ACTIVE" };

    // Potenciometros
    juce::Slider inputSlider, threshSlider, ratioSlider, attackSlider, releaseSlider, holdSlider;
    juce::Slider scHpfSlider, linkSlider, widthSlider, driveSlider, biasSlider, scTiltSlider;
    juce::Slider makeupSlider, mixSlider;

    juce::Label inputLbl, threshLbl, ratioLbl, attackLbl, releaseLbl, holdLbl;
    juce::Label scHpfLbl, linkLbl, widthLbl, driveLbl, biasLbl, scTiltLbl;
    juce::Label makeupLbl, mixLbl;

    // Selectores y botones
    juce::ComboBox kneeBox, typeBox, modeBox, coreBox, oversBox, phaseBox, thrustBox, headroomBox, trafoBox;
    juce::TextButton deltaBtn { "DELTA" }, softClipBtn { "SOFT CLIP" }, autoTargetBtn { "AUTO-TARGET" };
    juce::TextButton scListenBtn { "SC LISTEN" }, toneBtn { "TONE 2520" }, extScBtn { "EXT SC" };
    juce::TextButton autoGainBtn { "AUTO GAIN" }, gainMatchBtn { "GAIN MATCH" }, resetMaxGrBtn { "MAX GR: 0.0 dB" };

    juce::ComboBox anTimeBox, anGoalBox;
    juce::TextButton analyzeBtn { "ANALYZE" };

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using BtnAtt    = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> inputAtt, threshAtt, ratioAtt, attackAtt, releaseAtt, holdAtt;
    std::unique_ptr<SliderAtt> scHpfAtt, linkAtt, widthAtt, driveAtt, biasAtt, scTiltAtt;
    std::unique_ptr<SliderAtt> makeupAtt, mixAtt;

    std::unique_ptr<ComboAtt> kneeAtt, typeAtt, modeAtt, coreAtt, oversAtt, phaseAtt, thrustAtt, headroomAtt, trafoAtt;
    std::unique_ptr<ComboAtt> anTimeAtt, anGoalAtt, themeAtt;
    std::unique_ptr<BtnAtt> deltaAtt, softClipAtt, autoTargetAtt, scListenAtt, toneAtt, extScAtt, autoGainAtt, gainMatchAtt, activeAtt, lockAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (API2500XAudioProcessorEditor)
};
