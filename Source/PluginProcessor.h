#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <array>
#include <vector>

struct PresetState {
    juce::ValueTree state;
    juce::String description;
};

struct FactoryPreset {
    const char* category;
    const char* name;
    const char* info;
    float input;
    float thresh;
    int ratioIdx;
    int attIdx;
    int relIdx;
    int kneeMode;
    int topoMode;
    int msMode;
    float schpf;
    float sctilt;
    float link;
    float width;
    float drive;
    float bias;
    int thrustMode;
    int oversMode;
    int osPhase;
    bool toneOn;
    int coreType;
    float makeup;
    float mix;
    bool softClip;
    bool gainMatch;
};

class API2500XAudioProcessor : public juce::AudioProcessor {
public:
    static constexpr float kRatioVals[6] = { 1.5f, 2.0f, 3.0f, 4.0f, 6.0f, 10.0f };
    static constexpr float kAttVals[6]   = { 0.1f, 0.3f, 1.0f, 3.0f, 10.0f, 30.0f };
    static constexpr float kRelVals[6]   = { 50.0f, 100.0f, 250.0f, 500.0f, 1000.0f, 250.0f };
    static constexpr int kNumPresets = 26;
    static const FactoryPreset kFactoryPresets[kNumPresets];

    API2500XAudioProcessor();
    ~API2500XAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return kNumPresets; }
    int getCurrentProgram() override { return currentProgramIdx; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override { juce::ignoreUnused (index, newName); }

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void switchBank (int newBank);
    int getCurrentBank() const { return currentBank; }
    void pushHistory (const juce::String& label = "Ajuste");
    void undoHistory();
    void redoHistory();
    bool canUndo() const { return historyPos > 0; }
    bool canRedo() const { return historyPos < (int)historyStack.size() - 1; }
    void jumpToHistory (int index);
    int getHistoryCount() const { return (int)historyStack.size(); }
    int getHistoryPos() const { return historyPos; }
    juce::String getHistoryLabel (int index) const;

    // Presets de usuario (.xml)
    juce::File getUserPresetsFolder() const;
    juce::StringArray getUserPresetNames() const;
    bool saveUserPreset (const juce::String& presetName);
    bool loadUserPreset (const juce::String& presetName);
    bool deleteUserPreset (const juce::String& presetName);

    void startAnalyzer();
    bool isAnalyzerActive() const { return analyzerActive.load(); }
    float getAnalyzerProgress() const;
    juce::String getAnalyzerStatus() const { return analyzerStatus; }
    juce::String getInfoText() const { return infoText; }
    void setInfoText (const juce::String& txt) { infoText = txt; }

    std::atomic<float> currentGR_dB { 0.0f };
    std::atomic<float> maxGR_dB { 0.0f };
    std::atomic<float> currentEnv_dB { -60.0f };
    std::atomic<float> inLevel_dB { -60.0f };
    std::atomic<float> outLevel_dB { -60.0f };
    std::atomic<float> inPeak_dB { -60.0f };
    std::atomic<float> outPeak_dB { -60.0f };
    std::atomic<float> phaseCorrelation { 1.0f };
    void resetMaxGR() { maxGR_dB.store (0.0f); inPeak_dB.store (-60.0f); outPeak_dB.store (-60.0f); }

    juce::AudioProcessorValueTreeState apvts;
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    float sat2520 (float x, float drive, int coreType, float bias);
    float satOutputTrafo (float x, int trafoMode);
    float computeGainDB (float inDB, float thresh, float ratio, int kneeMode);

    double currentSampleRate = 44100.0;
    int currentProgramIdx = 0;
    int currentBank = 0;

    std::array<juce::ValueTree, 4> banks;
    std::vector<PresetState> historyStack;
    int historyPos = -1;

    // Sobremuestreo polifasico real JUCE (2x, 4x, 8x) - Min-Phase y Lin-Phase
    std::unique_ptr<juce::dsp::Oversampling<float>> osMin[3];
    std::unique_ptr<juce::dsp::Oversampling<float>> osLin[3];

    float envL = 0.0f, envR = 0.0f;
    float fbL = 0.0f, fbR = 0.0f;
    int holdCounterL = 0, holdCounterR = 0;
    float autoRelEnv = 0.25f;
    float scHpZ1L = 0.0f, scHpZ1R = 0.0f;
    float scTiltL = 0.0f, scTiltR = 0.0f;
    float thrustZ1L = 0.0f, thrustZ1R = 0.0f;
    float inRmsAcc = 0.0f, outRmsAcc = 0.0f;
    float gainMatchMult = 1.0f;

    std::atomic<bool> analyzerActive { false };
    std::atomic<int> analyzerSamplesDone { 0 };
    int analyzerSamplesTotal = 441000;
    float anPeak = 0.0f;
    double anRmsSum = 0.0;
    double anLowSum = 0.0;
    double anTransSum = 0.0;
    float anPrevEnv = 0.0f;
    juce::String analyzerStatus = "Listo: elige duracion (5-15s) y pulsa ANALYZE.";
    juce::String infoText = "[BANCO A] API 2500-X Lilac Pro v3.1 VST3 listo.";

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (API2500XAudioProcessor)
};
