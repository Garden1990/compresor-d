#pragma once
#include "PluginProcessor.h"

class LilacLookAndFeel : public juce::LookAndFeel_V4 {
public:
    void drawRotarySlider (juce::Graphics&, int x, int y, int width, int height,
                           float sliderPosProportional, float rotaryStartAngle,
                           float rotaryEndAngle, juce::Slider&) override;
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
    void setupKnob (juce::Slider& s, juce::Label& l, const juce::String& name, juce::Colour ringCol);

    API2500XAudioProcessor& audioProcessor;
    LilacLookAndFeel lilacLNF;

    juce::TextButton bankBtns[4];
    juce::TextButton historyBtn { "HISTORY" };
    juce::TextButton lockBtn { "LOCK" };
    juce::ComboBox presetBox;
    juce::TextButton activeBtn { "IN / ACTIVE" };

    juce::Slider inputSlider, threshSlider, ratioSlider, attackSlider, releaseSlider;
    juce::Slider scHpfSlider, linkSlider, widthSlider, driveSlider, biasSlider, scTiltSlider;
    juce::Slider makeupSlider, mixSlider;

    juce::Label inputLbl, threshLbl, ratioLbl, attackLbl, releaseLbl;
    juce::Label scHpfLbl, linkLbl, widthLbl, driveLbl, biasLbl, scTiltLbl;
    juce::Label makeupLbl, mixLbl;

    juce::ComboBox kneeBox, typeBox, modeBox, coreBox, oversBox, phaseBox, thrustBox;
    juce::TextButton deltaBtn { "DELTA" }, softClipBtn { "SOFT CLIP" }, autoTargetBtn { "AUTO-TARGET" };
    juce::TextButton scListenBtn { "SC LISTEN" }, toneBtn { "TONE 2520" };
    juce::TextButton autoGainBtn { "AUTO GAIN" }, gainMatchBtn { "GAIN MATCH" }, resetMaxGrBtn { "MAX GR: 0.0 dB" };

    juce::ComboBox anTimeBox, anGoalBox;
    juce::TextButton analyzeBtn { "ANALYZE" };

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using BtnAtt    = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAtt> inputAtt, threshAtt, ratioAtt, attackAtt, releaseAtt;
    std::unique_ptr<SliderAtt> scHpfAtt, linkAtt, widthAtt, driveAtt, biasAtt, scTiltAtt;
    std::unique_ptr<SliderAtt> makeupAtt, mixAtt;

    std::unique_ptr<ComboAtt> kneeAtt, typeAtt, modeAtt, coreAtt, oversAtt, phaseAtt, thrustAtt;
    std::unique_ptr<ComboAtt> anTimeAtt, anGoalAtt;
    std::unique_ptr<BtnAtt> deltaAtt, softClipAtt, autoTargetAtt, scListenAtt, toneAtt, autoGainAtt, gainMatchAtt, activeAtt, lockAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (API2500XAudioProcessorEditor)
};
