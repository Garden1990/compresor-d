#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

const FactoryPreset API2500XAudioProcessor::kFactoryPresets[API2500XAudioProcessor::kNumPresets] = {
    // --- MIX BUS & MASTERING ---
    { "Mix Bus",  "[Mix Bus] 01. Mix Bus Glue",       "Glue de bus general: Ratio 2:1, ataque 10ms, Steel 2520.",     0.0f, -10.0f, 1, 4, 5, 1, 0, 0,  65.0f,  0.0f,  85.0f, 100.0f, 22.0f, 35.0f, 1, 1, 0, true,  0, 0.0f, 100.0f, false, true },
    { "Mix Bus",  "[Mix Bus] 02. Punchy Bus",         "Pegada en transitorios: Ratio 4:1, Thrust Loud, ataque 3ms.",     0.5f, -13.0f, 3, 3, 2, 0, 0, 0,  80.0f,  2.0f,  95.0f, 105.0f, 38.0f, 42.0f, 2, 1, 0, true,  0, 0.0f, 100.0f, true,  true },
    { "Mix Bus",  "[Mix Bus] 03. Mastering Silk",     "Mastering transparente y sedoso: M/S, Ratio 1.5:1, Nickel.",  0.0f,  -8.0f, 0, 4, 5, 2, 0, 1,  55.0f,  1.0f,  80.0f, 102.0f, 12.0f, 25.0f, 1, 2, 1, true,  1, 0.0f, 100.0f, false, true },
    { "Mix Bus",  "[Mix Bus] 04. Wide Stereo Bus",    "Realce estereo controlado cuidando el centro en M/S.",          0.0f, -11.0f, 1, 4, 4, 2, 0, 1,  90.0f,  2.0f,  75.0f, 122.0f, 18.0f, 30.0f, 1, 2, 1, true,  1, 0.0f, 100.0f, false, true },
    { "Mix Bus",  "[Mix Bus] 05. Parallel NY Bus",    "Compresion paralela agresiva (ajusta Mix al gusto).",           2.0f, -22.0f, 5, 1, 1, 0, 0, 0,  70.0f,  3.0f,  95.0f, 100.0f, 52.0f, 50.0f, 2, 2, 0, true,  2, 0.0f,  55.0f, true,  true },

    // --- BATERIA (PIEZAS Y CONJUNTO) ---
    { "Bateria",  "[Bateria] 06. Drum Bus Glue",      "Une toda la bateria con cohesion y movimiento natural.",       0.0f, -12.0f, 2, 3, 5, 1, 0, 0,  75.0f,  1.5f,  92.0f, 102.0f, 28.0f, 38.0f, 1, 1, 0, true,  0, 0.0f, 100.0f, false, true },
    { "Bateria",  "[Bateria] 07. Drum Bus Crush",     "Compresion mas marcada para dar garra al kit completo.",        1.0f, -15.0f, 3, 2, 2, 0, 0, 0,  85.0f,  2.5f,  95.0f, 108.0f, 46.0f, 45.0f, 2, 2, 0, true,  0, 0.0f, 100.0f, true,  true },
    { "Bateria",  "[Bateria] 08. Kick Punch",         "Ataque controlado (3ms) para marcar el golpe del bombo.",       0.5f, -13.0f, 3, 3, 1, 1, 0, 0,  90.0f, -1.5f, 100.0f,  95.0f, 34.0f, 40.0f, 1, 1, 0, true,  0, 0.0f, 100.0f, true,  true },
    { "Bateria",  "[Bateria] 09. Kick Sub & Body",    "Mantiene grave firme y redondo con HPF suave en sidechain.",   0.0f, -14.0f, 2, 4, 2, 2, 1, 0,  55.0f, -2.5f, 100.0f,  95.0f, 30.0f, 42.0f, 1, 1, 0, true,  2, 0.0f, 100.0f, true,  true },
    { "Bateria",  "[Bateria] 10. Snare Snap",         "Resalta el chasquido y ataque de la caja (Ratio 6:1).",        1.0f, -15.0f, 4, 2, 1, 0, 0, 0, 120.0f,  3.5f,  90.0f, 100.0f, 40.0f, 35.0f, 2, 1, 0, true,  0, 0.0f, 100.0f, true,  true },
    { "Bateria",  "[Bateria] 11. Snare Fat",          "Aporta cuerpo y pegada en el medio-grave de la caja.",         0.5f, -14.0f, 3, 3, 2, 1, 1, 0,  95.0f,  1.0f,  95.0f, 105.0f, 36.0f, 42.0f, 1, 1, 0, true,  2, 0.0f, 100.0f, true,  true },
    { "Bateria",  "[Bateria] 12. HH & Overheads",     "Controla picos de platos y hi-hat con Thrust Loud y HPF alto.", 0.0f, -15.0f, 2, 1, 1, 1, 0, 0, 180.0f,  4.0f,  85.0f, 115.0f, 20.0f, 25.0f, 2, 2, 0, true,  1, 0.0f, 100.0f, true,  true },
    { "Bateria",  "[Bateria] 13. Toms & OH Balance",  "Equilibra timbales y aereos sin aplastar transitorios.",        0.0f, -13.0f, 2, 3, 3, 2, 0, 0, 110.0f,  2.0f,  90.0f, 110.0f, 25.0f, 32.0f, 1, 1, 0, true,  1, 0.0f, 100.0f, false, true },

    // --- BAJO ---
    { "Bajo",     "[Bajo] 14. Bass Even & Solid",     "Nivela dinamicas para mantener presencia constante.",           0.0f, -15.0f, 2, 3, 2, 2, 1, 0,  85.0f, -1.5f, 100.0f, 100.0f, 26.0f, 40.0f, 1, 1, 0, true,  2, 0.0f, 100.0f, false, true },
    { "Bajo",     "[Bajo] 15. Bass Punch & Growl",   "Caracter y definicion en medios con saturacion 2520.",          1.0f, -16.0f, 3, 2, 2, 1, 0, 0,  95.0f,  2.0f, 100.0f, 100.0f, 44.0f, 45.0f, 1, 2, 0, true,  0, 0.0f, 100.0f, true,  true },
    { "Bajo",     "[Bajo] 16. Sub Bass Control",    "Domina picos en graves profundos de forma estable.",            0.0f, -14.0f, 3, 3, 3, 2, 1, 0,  45.0f, -3.0f, 100.0f,  90.0f, 20.0f, 35.0f, 0, 1, 0, true,  1, 0.0f, 100.0f, true,  true },

    // --- GUITARRA ELECTRICA ---
    { "Guit. Elec.","[Guit. Elec.] 17. Clean Guitar Level","Mantiene estables guitarras limpias y arpegios.",             0.0f, -16.0f, 2, 3, 3, 2, 1, 0,  75.0f,  1.0f,  85.0f, 105.0f, 16.0f, 28.0f, 0, 1, 0, true,  1, 0.0f, 100.0f, false, true },
    { "Guit. Elec.","[Guit. Elec.] 18. Crunch Rhythm",   "Cuerpo y consistencia para guitarras ritmicas con drive.",     0.5f, -14.0f, 2, 2, 2, 1, 0, 0,  85.0f,  2.0f,  85.0f, 110.0f, 34.0f, 36.0f, 1, 1, 0, true,  0, 0.0f, 100.0f, false, true },
    { "Guit. Elec.","[Guit. Elec.] 19. Lead & Sustain",  "Sostiene notas y suaviza picos en solos y melodias.",           0.5f, -15.0f, 3, 2, 3, 2, 1, 0,  90.0f,  2.5f,  85.0f, 112.0f, 32.0f, 35.0f, 1, 1, 0, true,  2, 0.0f, 100.0f, false, true },
    { "Guit. Elec.","[Guit. Elec.] 20. Metal & Canera",  "Agresividad controlada para riffs caneros y metal (Steel).",     1.5f, -15.0f, 4, 1, 1, 0, 0, 0, 105.0f,  3.5f,  95.0f, 108.0f, 56.0f, 48.0f, 2, 2, 0, true,  0, 0.0f, 100.0f, true,  true },

    // --- GUITARRA ACUSTICA ---
    { "Acustica", "[Acustica] 21. Acoustic Finger",   "Respeta detalle y dinamica de dedos en guitarra acustica.",     0.0f, -18.0f, 1, 3, 3, 2, 1, 0,  70.0f,  1.5f,  85.0f, 105.0f, 14.0f, 25.0f, 0, 1, 0, true,  1, 0.0f, 100.0f, false, true },
    { "Acustica", "[Acustica] 22. Acoustic Strum",    "Suaviza rasgueos irregulares manteniendo brillo natural.",      0.0f, -15.0f, 2, 2, 2, 2, 0, 0,  85.0f,  2.5f,  88.0f, 108.0f, 22.0f, 30.0f, 1, 1, 0, true,  1, 0.0f, 100.0f, false, true },

    // --- VOZ ---
    { "Voz",      "[Voz] 23. Vocal Smooth",           "Control musical y discreto para voces principales.",             0.0f, -16.0f, 2, 2, 3, 2, 1, 0,  95.0f,  1.5f,  90.0f, 100.0f, 18.0f, 30.0f, 1, 1, 0, true,  1, 0.0f, 100.0f, false, true },
    { "Voz",      "[Voz] 24. Vocal Forward & Peaks",  "Presencia y freno rapido de picos vocales explosivos.",         0.5f, -14.0f, 3, 1, 2, 1, 0, 0, 110.0f,  2.5f,  90.0f, 102.0f, 26.0f, 35.0f, 1, 1, 0, true,  2, 0.0f, 100.0f, true,  true },

    // --- TECLADOS & SINTES ---
    { "Teclados", "[Teclados] 25. Keys & Piano",      "Mantiene expresion dinamica de piano y teclados.",             0.0f, -17.0f, 1, 3, 3, 2, 1, 0,  60.0f,  1.0f,  85.0f, 108.0f, 15.0f, 25.0f, 0, 1, 0, true,  1, 0.0f, 100.0f, false, true },
    { "Teclados", "[Teclados] 26. Synth & Pads Glue", "Estabiliza colchones, sintes y arps en la mezcla.",             0.0f, -15.0f, 2, 4, 3, 2, 1, 0,  65.0f,  0.5f,  90.0f, 115.0f, 22.0f, 30.0f, 0, 1, 0, true,  1, 0.0f, 100.0f, false, true }
};

juce::AudioProcessorValueTreeState::ParameterLayout API2500XAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.push_back (std::make_unique<juce::AudioParameterFloat>("input", "Input Gain", -18.0f, 18.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("thresh", "Threshold", -40.0f, 0.0f, -10.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("ratio", "Ratio", juce::StringArray{"1.5:1", "2:1", "3:1", "4:1", "6:1", "10:1"}, 1));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("attack", "Attack", juce::StringArray{"0.1 ms", "0.3 ms", "1 ms", "3 ms", "10 ms", "30 ms"}, 4));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("release", "Release", juce::StringArray{"50 ms", "100 ms", "250 ms", "500 ms", "1000 ms", "Auto"}, 5));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("hold", "Hold", 0.0f, 20.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("knee", "Knee", juce::StringArray{"Hard", "Med", "Soft"}, 1));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("type", "Topology", juce::StringArray{"New (FF)", "Old (FB)"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("mode", "Mode", juce::StringArray{"Stereo", "M/S"}, 0));

    p.push_back (std::make_unique<juce::AudioParameterFloat>("schpf", "SC HPF", 20.0f, 250.0f, 65.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("sctilt", "SC Tilt EQ", -12.0f, 12.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("link", "L/R Link", 0.0f, 100.0f, 85.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("width", "Stereo Width", 0.0f, 200.0f, 100.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("drive", "2520 Drive", 0.0f, 100.0f, 25.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("bias", "VCA Bias", 0.0f, 100.0f, 35.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("thrust", "Thrust", juce::StringArray{"Normal", "Med", "Loud"}, 1));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("overs", "Oversampling", juce::StringArray{"Off", "2x", "4x", "8x"}, 1));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("os_phase", "OS Phase", juce::StringArray{"Min-Phase", "Lin-Phase"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterBool>("tone2520", "Tone 2520", true));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("core2520", "2520 Core", juce::StringArray{"Steel", "Nickel", "Hybrid"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("headroom", "Headroom", juce::StringArray{"-18 dBFS", "-14 dBFS", "-10 dBFS"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("trafo", "Out Trafo", juce::StringArray{"Clean", "Iron", "Warm"}, 1));

    p.push_back (std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup Gain", -18.0f, 18.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("mix", "Mix", 0.0f, 100.0f, 100.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>("autogain", "Auto Gain", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("gainmatch", "Gain Match", true));
    p.push_back (std::make_unique<juce::AudioParameterBool>("softclip", "Soft Clip", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("delta", "Delta Listen", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("sclisten", "SC Listen", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("extsc", "External SC", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("active", "In / Active", true));
    p.push_back (std::make_unique<juce::AudioParameterBool>("lock", "Param Lock", false));
    p.push_back (std::make_unique<juce::AudioParameterInt>("an_time", "Analyzer Time", 5, 15, 10));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("an_goal", "Analyzer Goal", juce::StringArray{"Glue / Bus", "Punch", "Leveling"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterBool>("autotarget", "Dynamic Auto-Target", false));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("theme", "UI Theme", juce::StringArray{"Lilac Pro", "Classic 2500", "Emerald", "Warm Vintage", "Stealth Neon"}, 0));

    return { p.begin(), p.end() };
}

API2500XAudioProcessor::API2500XAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
        .withInput  ("Sidechain", juce::AudioChannelSet::stereo(), false)),
      apvts (*this, nullptr, "PARAMETERS", createParameterLayout())
{
    for (int i = 0; i < 4; ++i)
        banks[i] = apvts.copyState();

    // Inicializar filtros polifasicos reales de oversampling (2x, 4x, 8x)
    for (int stage = 0; stage < 3; ++stage) {
        osMin[stage] = std::make_unique<juce::dsp::Oversampling<float>> (
            2, stage + 1, juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR, true);
        osLin[stage] = std::make_unique<juce::dsp::Oversampling<float>> (
            2, stage + 1, juce::dsp::Oversampling<float>::filterHalfBandFIREquiripple, true);
    }

    pushHistory ("Inicio");
}

API2500XAudioProcessor::~API2500XAudioProcessor() {}

void API2500XAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    envL = envR = fbL = fbR = 0.0f;
    holdCounterL = holdCounterR = 0;
    scHpZ1L = scHpZ1R = scTiltL = scTiltR = 0.0f;
    thrustZ1L = thrustZ1R = 0.0f;

    for (int stage = 0; stage < 3; ++stage) {
        if (osMin[stage]) osMin[stage]->initProcessing ((size_t)std::max (16, samplesPerBlock));
        if (osLin[stage]) osLin[stage]->initProcessing ((size_t)std::max (16, samplesPerBlock));
    }
}

void API2500XAudioProcessor::releaseResources() {
    for (int stage = 0; stage < 3; ++stage) {
        if (osMin[stage]) osMin[stage]->reset();
        if (osLin[stage]) osLin[stage]->reset();
    }
}

bool API2500XAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const {
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    if (layouts.getMainInputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return true;
}

float API2500XAudioProcessor::sat2520 (float x, float drive, int coreType, float bias) {
    float d = 1.0f + drive * 0.025f;
    float asym = bias * 0.0015f;
    float y = x;
    if (coreType == 0) {
        y = x * d + asym * x * x;
        y = y / (1.0f + std::abs (y) * 0.35f);
        y += 0.04f * std::sin (y * 2.2f);
    } else if (coreType == 1) {
        y = x * (1.0f + drive * 0.012f) + asym * 0.4f * x * x;
        y = y / std::sqrt (1.0f + y * y * 0.18f);
    } else {
        y = x * (1.0f + drive * 0.018f) + asym * 0.7f * x * x;
        y = y / (1.0f + std::abs (y) * 0.25f);
    }
    return y;
}

float API2500XAudioProcessor::satOutputTrafo (float x, int trafoMode) {
    if (trafoMode == 0) return x;
    if (trafoMode == 1) {
        // Iron: saturacion firme de nucleo de hierro
        float y = x * 1.08f;
        return std::tanh (y * 0.85f) / 0.85f;
    }
    // Warm: armonicos pares suaves
    float y = x + 0.035f * x * x;
    return y / (1.0f + std::abs (y) * 0.12f);
}

float API2500XAudioProcessor::computeGainDB (float inDB, float thresh, float ratio, int kneeMode) {
    float kneeW = (kneeMode == 0) ? 0.0f : ((kneeMode == 1) ? 6.0f : 12.0f);
    float over = inDB - thresh;
    if (kneeW > 0.0f && over > -kneeW * 0.5f && over < kneeW * 0.5f) {
        float t = over + kneeW * 0.5f;
        return ((1.0f / ratio - 1.0f) * t * t) / (2.0f * kneeW);
    } else if (over >= kneeW * 0.5f) {
        return over * (1.0f / ratio - 1.0f);
    }
    return 0.0f;
}

void API2500XAudioProcessor::startAnalyzer() {
    int sec = (int)*apvts.getRawParameterValue ("an_time");
    analyzerSamplesTotal = (int)(sec * currentSampleRate);
    analyzerSamplesDone.store (0);
    anPeak = 0.0f;
    anRmsSum = anLowSum = anTransSum = 0.0;
    anPrevEnv = 0.0f;
    analyzerStatus = "Escuchando pista (" + juce::String (sec) + "s)...";
    analyzerActive.store (true);
}

float API2500XAudioProcessor::getAnalyzerProgress() const {
    if (!analyzerActive.load() || analyzerSamplesTotal <= 0) return 0.0f;
    return juce::jlimit (0.0f, 1.0f, (float)analyzerSamplesDone.load() / (float)analyzerSamplesTotal);
}

void API2500XAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    auto mainBus = getBusBuffer (buffer, true, 0);
    const int numSamples = mainBus.getNumSamples();
    if (numSamples == 0 || mainBus.getNumChannels() < 2) return;

    auto* chL = mainBus.getWritePointer (0);
    auto* chR = mainBus.getWritePointer (1);

    // Bus de Sidechain Externo (si esta conectado en el DAW)
    bool extScOn = *apvts.getRawParameterValue ("extsc") > 0.5f;
    const float* extL = nullptr;
    const float* extR = nullptr;
    if (extScOn && getBusCount (true) > 1 && getBus (true, 1)->isEnabled()) {
        auto scBus = getBusBuffer (buffer, true, 1);
        if (scBus.getNumChannels() >= 2 && scBus.getNumSamples() == numSamples) {
            extL = scBus.getReadPointer (0);
            extR = scBus.getReadPointer (1);
        } else if (scBus.getNumChannels() == 1 && scBus.getNumSamples() == numSamples) {
            extL = scBus.getReadPointer (0);
            extR = scBus.getReadPointer (0);
        }
    }

    bool active = *apvts.getRawParameterValue ("active") > 0.5f;
    if (!active) {
        currentGR_dB.store (0.0f);
        return;
    }

    float inGain   = juce::Decibels::decibelsToGain ((float)*apvts.getRawParameterValue ("input"));
    float thresh   = *apvts.getRawParameterValue ("thresh");
    int ratioIdx   = (int)*apvts.getRawParameterValue ("ratio");
    int attIdx     = (int)*apvts.getRawParameterValue ("attack");
    int relIdx     = (int)*apvts.getRawParameterValue ("release");
    float holdMs   = *apvts.getRawParameterValue ("hold");
    int kneeMode   = (int)*apvts.getRawParameterValue ("knee");
    int topoMode   = (int)*apvts.getRawParameterValue ("type");
    int msMode     = (int)*apvts.getRawParameterValue ("mode");

    float scHpfHz  = *apvts.getRawParameterValue ("schpf");
    float scTiltDB = *apvts.getRawParameterValue ("sctilt");
    float linkPct  = *apvts.getRawParameterValue ("link") * 0.01f;
    float widthPct = *apvts.getRawParameterValue ("width") * 0.01f;
    float drive    = *apvts.getRawParameterValue ("drive");
    float bias     = *apvts.getRawParameterValue ("bias");
    int thrustMode = (int)*apvts.getRawParameterValue ("thrust");
    int oversMode  = (int)*apvts.getRawParameterValue ("overs");
    int osPhase    = (int)*apvts.getRawParameterValue ("os_phase");
    bool toneOn    = *apvts.getRawParameterValue ("tone2520") > 0.5f;
    int coreType   = (int)*apvts.getRawParameterValue ("core2520");
    int headroomIdx= (int)*apvts.getRawParameterValue ("headroom");
    int trafoMode  = (int)*apvts.getRawParameterValue ("trafo");

    float mkGain   = juce::Decibels::decibelsToGain ((float)*apvts.getRawParameterValue ("makeup"));
    float wetMix   = *apvts.getRawParameterValue ("mix") * 0.01f;
    bool autoGain  = *apvts.getRawParameterValue ("autogain") > 0.5f;
    bool gainMatch = *apvts.getRawParameterValue ("gainmatch") > 0.5f;
    bool softClip  = *apvts.getRawParameterValue ("softclip") > 0.5f;
    bool deltaMode = *apvts.getRawParameterValue ("delta") > 0.5f;
    bool scListen  = *apvts.getRawParameterValue ("sclisten") > 0.5f;
    bool autoTgt   = *apvts.getRawParameterValue ("autotarget") > 0.5f;

    float ratioVal = kRatioVals[juce::jlimit (0, 5, ratioIdx)];
    float attMs    = kAttVals[juce::jlimit (0, 5, attIdx)];
    float attC     = std::exp (-1.0f / (attMs * 0.001f * (float)currentSampleRate));
    int holdSamples= (int)(holdMs * 0.001f * (float)currentSampleRate);
    float hpA      = std::exp (-2.0f * juce::MathConstants<float>::pi * scHpfHz / (float)currentSampleRate);
    float tiltG    = scTiltDB * 0.08f;
    float thAmt    = (thrustMode == 1) ? 0.25f : ((thrustMode == 2) ? 0.55f : 0.0f);
    float hrScale  = (headroomIdx == 0) ? 1.0f : ((headroomIdx == 1) ? 0.63f : 0.40f);

    if (autoGain)
        mkGain *= juce::Decibels::decibelsToGain (std::abs (thresh) * (1.0f - 1.0f / ratioVal) * 0.45f);

    juce::AudioBuffer<float> dryBuf (2, numSamples);
    dryBuf.copyFrom (0, 0, chL, numSamples);
    dryBuf.copyFrom (1, 0, chR, numSamples);

    float blockGR = 0.0f;
    float blockEnv = -60.0f;
    double inSum = 0.0, outSum = 0.0;
    float inPk = 0.0f, outPk = 0.0f;
    double corrNum = 0.0, corrDenL = 0.0, corrDenR = 0.0;

    // 1) Etapa de deteccion y compresion VCA
    for (int i = 0; i < numSamples; ++i) {
        float dryL = chL[i];
        float dryR = chR[i];
        inSum += 0.5 * (dryL * dryL + dryR * dryR);
        inPk = std::max (inPk, std::max (std::abs (dryL), std::abs (dryR)));

        float sL = dryL * inGain;
        float sR = dryR * inGain;

        float c1 = sL, c2 = sR;
        if (msMode == 1) {
            c1 = (sL + sR) * 0.70710678f;
            c2 = (sL - sR) * 0.70710678f;
        }

        float sc1 = (extL != nullptr) ? extL[i] : ((topoMode == 1) ? fbL : c1);
        float sc2 = (extR != nullptr) ? extR[i] : ((topoMode == 1) ? fbR : c2);

        scHpZ1L = hpA * scHpZ1L + (1.0f - hpA) * sc1;
        scHpZ1R = hpA * scHpZ1R + (1.0f - hpA) * sc2;
        float sc1F = sc1 - scHpZ1L;
        float sc2F = sc2 - scHpZ1R;

        scTiltL = 0.85f * scTiltL + 0.15f * sc1F;
        scTiltR = 0.85f * scTiltR + 0.15f * sc2F;
        sc1F += (sc1F - scTiltL) * tiltG;
        sc2F += (sc2F - scTiltR) * tiltG;

        if (thrustMode > 0) {
            thrustZ1L = 0.92f * thrustZ1L + 0.08f * sc1F;
            thrustZ1R = 0.92f * thrustZ1R + 0.08f * sc2F;
            sc1F += (sc1F - thrustZ1L) * thAmt;
            sc2F += (sc2F - thrustZ1R) * thAmt;
        }

        if (analyzerActive.load()) {
            float anSig = std::max (std::abs (sc1F), std::abs (sc2F));
            anPeak = std::max (anPeak, anSig);
            anRmsSum += (double)anSig * (double)anSig;
            anLowSum += (double)scHpZ1L * (double)scHpZ1L;
            anTransSum += (double)std::abs (anSig - anPrevEnv);
            anPrevEnv = anSig;

            int done = analyzerSamplesDone.fetch_add (1) + 1;
            if (done >= analyzerSamplesTotal) {
                analyzerActive.store (false);
                float rmsVal = (float)std::sqrt (anRmsSum / std::max (1, done)) + 1e-6f;
                float crestDB = 20.0f * std::log10 ((anPeak + 1e-6f) / rmsVal);
                float rmsDB = 20.0f * std::log10 (rmsVal);
                float lowRatio = (float)std::sqrt (anLowSum / std::max (1, done)) / rmsVal;
                float transIdx = (float)(anTransSum / std::max (1, done)) / rmsVal;

                int goal = (int)*apvts.getRawParameterValue ("an_goal");
                int sec  = (int)*apvts.getRawParameterValue ("an_time");
                juce::String matType = "Voz / Instrumento";

                if (crestDB > 13.5f && transIdx > 0.25f) {
                    matType = "Bateria / Percusion";
                    apvts.getParameter ("attack")->setValueNotifyingHost (4.0f / 5.0f);
                    apvts.getParameter ("thrust")->setValueNotifyingHost (1.0f);
                    apvts.getParameter ("core2520")->setValueNotifyingHost (0.0f);
                } else if (lowRatio > 0.65f) {
                    matType = "Bajo / Sub-Graves";
                    apvts.getParameter ("schpf")->setValueNotifyingHost ((90.0f - 20.0f) / 230.0f);
                    apvts.getParameter ("core2520")->setValueNotifyingHost (0.0f);
                } else if (crestDB < 9.5f) {
                    matType = "Mix Bus / Master";
                    apvts.getParameter ("attack")->setValueNotifyingHost (4.0f / 5.0f);
                    apvts.getParameter ("core2520")->setValueNotifyingHost (0.5f);
                } else {
                    apvts.getParameter ("attack")->setValueNotifyingHost (2.0f / 5.0f);
                    apvts.getParameter ("core2520")->setValueNotifyingHost (0.5f);
                }

                float newThresh = rmsDB + (goal == 0 ? 3.0f : (goal == 1 ? 1.0f : -2.0f));
                newThresh = juce::jlimit (-38.0f, -2.0f, newThresh);
                apvts.getParameter ("thresh")->setValueNotifyingHost ((newThresh + 40.0f) / 40.0f);

                int targetRatioIdx = (goal == 0) ? 1 : ((goal == 1) ? 3 : 4);
                apvts.getParameter ("ratio")->setValueNotifyingHost ((float)targetRatioIdx / 5.0f);

                analyzerStatus = "Detectado (" + juce::String (sec) + "s): " + matType + " | Cresta " + juce::String (crestDB, 1) + " dB";
                infoText = analyzerStatus;
            }
        }

        float relMs = (relIdx == 5) ? (120.0f + autoRelEnv * 450.0f) : kRelVals[juce::jlimit (0, 5, relIdx)];
        float relC  = std::exp (-1.0f / (relMs * 0.001f * (float)currentSampleRate));

        float a1 = std::abs (sc1F), a2 = std::abs (sc2F);
        if (a1 > envL) {
            envL = attC * envL + (1.0f - attC) * a1;
            holdCounterL = holdSamples;
        } else if (holdCounterL > 0) {
            holdCounterL--;
        } else {
            envL = relC * envL + (1.0f - relC) * a1;
        }

        if (a2 > envR) {
            envR = attC * envR + (1.0f - attC) * a2;
            holdCounterR = holdSamples;
        } else if (holdCounterR > 0) {
            holdCounterR--;
        } else {
            envR = relC * envR + (1.0f - relC) * a2;
        }

        float envMax = std::max (envL, envR);
        float det1 = envL * (1.0f - linkPct) + envMax * linkPct;
        float det2 = envR * (1.0f - linkPct) + envMax * linkPct;

        float db1 = 20.0f * std::log10 (det1 + 1e-7f);
        float db2 = 20.0f * std::log10 (det2 + 1e-7f);

        if (autoTgt) {
            float targetTh = juce::jlimit (-38.0f, -2.0f, db1 + 2.5f);
            thresh += (targetTh - thresh) * 0.00005f;
        }

        float gr1 = computeGainDB (db1, thresh, ratioVal, kneeMode);
        float gr2 = computeGainDB (db2, thresh, ratioVal, kneeMode);
        float grAvg = (gr1 + gr2) * 0.5f;

        blockGR = grAvg;
        blockEnv = std::max (db1, db2);
        if (std::abs (grAvg) > maxGR_dB.load())
            maxGR_dB.store (std::abs (grAvg));

        autoRelEnv = 0.9995f * autoRelEnv + 0.0005f * std::min (1.0f, std::abs (grAvg) / 12.0f);

        if (scListen) {
            chL[i] = sc1F;
            chR[i] = sc2F;
        } else {
            chL[i] = c1 * juce::Decibels::decibelsToGain (gr1);
            chR[i] = c2 * juce::Decibels::decibelsToGain (gr2);
        }
    }

    // 2) Etapa no lineal 2520 + Transformador con Antialiasing Polifasico Real (2x / 4x / 8x)
    if (!scListen && (toneOn || trafoMode > 0)) {
        auto applyNonlinearBlock = [&] (juce::dsp::AudioBlock<float>& blk) {
            auto* bL = blk.getChannelPointer (0);
            auto* bR = blk.getChannelPointer (1);
            int n = (int)blk.getNumSamples();
            for (int k = 0; k < n; ++k) {
                float x1 = bL[k] * hrScale;
                float x2 = bR[k] * hrScale;
                if (toneOn) {
                    x1 = sat2520 (x1, drive, coreType, bias);
                    x2 = sat2520 (x2, drive, coreType, bias);
                }
                if (trafoMode > 0) {
                    x1 = satOutputTrafo (x1, trafoMode);
                    x2 = satOutputTrafo (x2, trafoMode);
                }
                bL[k] = x1 / hrScale;
                bR[k] = x2 / hrScale;
            }
        };

        juce::dsp::AudioBlock<float> baseBlock (mainBus);
        if (oversMode > 0 && oversMode <= 3) {
            int stage = oversMode - 1;
            auto* osObj = (osPhase == 1) ? osLin[stage].get() : osMin[stage].get();
            if (osObj != nullptr) {
                auto osBlock = osObj->processSamplesUp (baseBlock);
                applyNonlinearBlock (osBlock);
                osObj->processSamplesDown (baseBlock);
            } else {
                applyNonlinearBlock (baseBlock);
            }
        } else {
            applyNonlinearBlock (baseBlock);
        }
    }

    // 3) Decodificacion M/S, Width, Gain Match, Soft Clip y Mix
    const auto* dryPtrL = dryBuf.getReadPointer (0);
    const auto* dryPtrR = dryBuf.getReadPointer (1);

    for (int i = 0; i < numSamples; ++i) {
        if (scListen) {
            outSum += 0.5 * (chL[i] * chL[i] + chR[i] * chR[i]);
            outPk = std::max (outPk, std::max (std::abs (chL[i]), std::abs (chR[i])));
            continue;
        }

        float c1 = chL[i];
        float c2 = chR[i];
        fbL = c1;
        fbR = c2;

        float outL, outR;
        if (msMode == 1) {
            c2 *= widthPct;
            outL = (c1 + c2) * 0.70710678f;
            outR = (c1 - c2) * 0.70710678f;
        } else {
            float mid  = (c1 + c2) * 0.5f;
            float side = (c1 - c2) * 0.5f * widthPct;
            outL = mid + side;
            outR = mid - side;
        }

        outL *= mkGain;
        outR *= mkGain;

        float dL = dryPtrL[i];
        float dR = dryPtrR[i];
        inRmsAcc  = 0.999f * inRmsAcc  + 0.001f * (dL * dL + dR * dR);
        outRmsAcc = 0.999f * outRmsAcc + 0.001f * (outL * outL + outR * outR);
        if (gainMatch) {
            float tgtGm = juce::jlimit (0.25f, 4.0f, std::sqrt ((inRmsAcc + 1e-6f) / (outRmsAcc + 1e-6f)));
            gainMatchMult = 0.998f * gainMatchMult + 0.002f * tgtGm;
            outL *= gainMatchMult;
            outR *= gainMatchMult;
        }

        if (softClip) {
            outL = outL / std::sqrt (1.0f + outL * outL * 0.4f);
            outR = outR / std::sqrt (1.0f + outR * outR * 0.4f);
        }

        if (deltaMode) {
            chL[i] = dL - outL;
            chR[i] = dR - outR;
        } else {
            chL[i] = dL * (1.0f - wetMix) + outL * wetMix;
            chR[i] = dR * (1.0f - wetMix) + outR * wetMix;
        }

        outSum += 0.5 * (chL[i] * chL[i] + chR[i] * chR[i]);
        outPk = std::max (outPk, std::max (std::abs (chL[i]), std::abs (chR[i])));
        corrNum  += chL[i] * chR[i];
        corrDenL += chL[i] * chL[i];
        corrDenR += chR[i] * chR[i];
    }

    currentGR_dB.store (blockGR);
    currentEnv_dB.store (blockEnv);
    inLevel_dB.store (20.0f * std::log10 ((float)std::sqrt (inSum / numSamples) + 1e-6f));
    outLevel_dB.store (20.0f * std::log10 ((float)std::sqrt (outSum / numSamples) + 1e-6f));
    inPeak_dB.store (std::max (inPeak_dB.load() * 0.995f, 20.0f * std::log10 (inPk + 1e-6f)));
    outPeak_dB.store (std::max (outPeak_dB.load() * 0.995f, 20.0f * std::log10 (outPk + 1e-6f)));
    float denom = (float)std::sqrt (corrDenL * corrDenR) + 1e-6f;
    phaseCorrelation.store (juce::jlimit (-1.0f, 1.0f, (float)(corrNum / denom)));
}

void API2500XAudioProcessor::switchBank (int newBank) {
    if (newBank < 0 || newBank > 3 || newBank == currentBank) return;
    banks[currentBank] = apvts.copyState();
    currentBank = newBank;

    bool locked = *apvts.getRawParameterValue ("lock") > 0.5f;
    float oldMix = *apvts.getRawParameterValue ("mix");
    float oldHp  = *apvts.getRawParameterValue ("schpf");
    float oldWid = *apvts.getRawParameterValue ("width");

    apvts.replaceState (banks[currentBank].createCopy());

    if (locked) {
        apvts.getParameter ("mix")->setValueNotifyingHost (oldMix / 100.0f);
        apvts.getParameter ("schpf")->setValueNotifyingHost ((oldHp - 20.0f) / 230.0f);
        apvts.getParameter ("width")->setValueNotifyingHost (oldWid / 200.0f);
    }

    char bankChar = (char)('A' + currentBank);
    infoText = "[BANCO " + juce::String::charToString (bankChar) + "] Cargado.";
    pushHistory ("Banco " + juce::String::charToString (bankChar));
}

void API2500XAudioProcessor::pushHistory (const juce::String& label) {
    if (historyPos < (int)historyStack.size() - 1)
        historyStack.erase (historyStack.begin() + historyPos + 1, historyStack.end());
    if (historyStack.size() >= 25)
        historyStack.erase (historyStack.begin());

    historyStack.push_back ({ apvts.copyState(), label });
    historyPos = (int)historyStack.size() - 1;
}

void API2500XAudioProcessor::undoHistory() {
    if (historyPos > 0) {
        historyPos--;
        apvts.replaceState (historyStack[historyPos].state.createCopy());
        infoText = "Deshacer: " + historyStack[historyPos].description;
    }
}

void API2500XAudioProcessor::redoHistory() {
    if (historyPos < (int)historyStack.size() - 1) {
        historyPos++;
        apvts.replaceState (historyStack[historyPos].state.createCopy());
        infoText = "Rehacer: " + historyStack[historyPos].description;
    }
}

void API2500XAudioProcessor::jumpToHistory (int index) {
    if (index >= 0 && index < (int)historyStack.size()) {
        historyPos = index;
        apvts.replaceState (historyStack[historyPos].state.createCopy());
        infoText = "Historial #" + juce::String (index + 1) + ": " + historyStack[historyPos].description;
    }
}

juce::String API2500XAudioProcessor::getHistoryLabel (int index) const {
    if (index >= 0 && index < (int)historyStack.size())
        return "#" + juce::String (index + 1) + " - " + historyStack[index].description;
    return "";
}

juce::File API2500XAudioProcessor::getUserPresetsFolder() const {
    auto dir = juce::File::getSpecialLocation (juce::File::userDocumentsDirectory)
                   .getChildFile ("CustomStudioDSP")
                   .getChildFile ("API2500X_Presets");
    if (!dir.exists())
        dir.createDirectory();
    return dir;
}

juce::StringArray API2500XAudioProcessor::getUserPresetNames() const {
    juce::StringArray names;
    auto files = getUserPresetsFolder().findChildFiles (juce::File::findFiles, false, "*.xml");
    files.sort();
    for (const auto& f : files)
        names.add (f.getFileNameWithoutExtension());
    return names;
}

bool API2500XAudioProcessor::saveUserPreset (const juce::String& presetName) {
    auto cleanName = juce::File::createLegalFileName (presetName.trim());
    if (cleanName.isEmpty()) return false;
    auto file = getUserPresetsFolder().getChildFile (cleanName + ".xml");
    std::unique_ptr<juce::XmlElement> xml (apvts.copyState().createXml());
    if (xml != nullptr && xml->writeTo (file)) {
        infoText = "[USER PRESET] Guardado: " + cleanName;
        return true;
    }
    return false;
}

bool API2500XAudioProcessor::loadUserPreset (const juce::String& presetName) {
    auto file = getUserPresetsFolder().getChildFile (presetName + ".xml");
    if (!file.existsAsFile()) return false;
    std::unique_ptr<juce::XmlElement> xml (juce::XmlDocument::parse (file));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType())) {
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
        infoText = "[USER PRESET] Cargado: " + presetName;
        pushHistory ("User: " + presetName);
        return true;
    }
    return false;
}

bool API2500XAudioProcessor::deleteUserPreset (const juce::String& presetName) {
    auto file = getUserPresetsFolder().getChildFile (presetName + ".xml");
    if (file.existsAsFile() && file.deleteFile()) {
        infoText = "[USER PRESET] Eliminado: " + presetName;
        return true;
    }
    return false;
}

void API2500XAudioProcessor::setCurrentProgram (int index) {
    currentProgramIdx = juce::jlimit (0, kNumPresets - 1, index);
    const auto& pr = kFactoryPresets[currentProgramIdx];

    apvts.getParameter ("input")->setValueNotifyingHost ((pr.input + 18.0f) / 36.0f);
    apvts.getParameter ("thresh")->setValueNotifyingHost ((pr.thresh + 40.0f) / 40.0f);
    apvts.getParameter ("ratio")->setValueNotifyingHost ((float)pr.ratioIdx / 5.0f);
    apvts.getParameter ("attack")->setValueNotifyingHost ((float)pr.attIdx / 5.0f);
    apvts.getParameter ("release")->setValueNotifyingHost ((float)pr.relIdx / 5.0f);
    apvts.getParameter ("knee")->setValueNotifyingHost ((float)pr.kneeMode / 2.0f);
    apvts.getParameter ("type")->setValueNotifyingHost ((float)pr.topoMode);
    apvts.getParameter ("mode")->setValueNotifyingHost ((float)pr.msMode);
    apvts.getParameter ("schpf")->setValueNotifyingHost ((pr.schpf - 20.0f) / 230.0f);
    apvts.getParameter ("sctilt")->setValueNotifyingHost ((pr.sctilt + 12.0f) / 24.0f);
    apvts.getParameter ("link")->setValueNotifyingHost (pr.link / 100.0f);
    apvts.getParameter ("width")->setValueNotifyingHost (pr.width / 200.0f);
    apvts.getParameter ("drive")->setValueNotifyingHost (pr.drive / 100.0f);
    apvts.getParameter ("bias")->setValueNotifyingHost (pr.bias / 100.0f);
    apvts.getParameter ("thrust")->setValueNotifyingHost ((float)pr.thrustMode / 2.0f);
    apvts.getParameter ("overs")->setValueNotifyingHost ((float)pr.oversMode / 3.0f);
    apvts.getParameter ("os_phase")->setValueNotifyingHost ((float)pr.osPhase);
    apvts.getParameter ("tone2520")->setValueNotifyingHost (pr.toneOn ? 1.0f : 0.0f);
    apvts.getParameter ("core2520")->setValueNotifyingHost ((float)pr.coreType / 2.0f);
    apvts.getParameter ("makeup")->setValueNotifyingHost ((pr.makeup + 18.0f) / 36.0f);
    apvts.getParameter ("mix")->setValueNotifyingHost (pr.mix / 100.0f);
    apvts.getParameter ("softclip")->setValueNotifyingHost (pr.softClip ? 1.0f : 0.0f);
    apvts.getParameter ("gainmatch")->setValueNotifyingHost (pr.gainMatch ? 1.0f : 0.0f);

    infoText = juce::String (pr.name) + ": " + juce::String (pr.info);
    pushHistory (pr.name);
}

const juce::String API2500XAudioProcessor::getProgramName (int index) {
    int safeIdx = juce::jlimit (0, kNumPresets - 1, index);
    return kFactoryPresets[safeIdx].name;
}

void API2500XAudioProcessor::getStateInformation (juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void API2500XAudioProcessor::setStateInformation (const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessorEditor* API2500XAudioProcessor::createEditor() {
    return new API2500XAudioProcessorEditor (*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new API2500XAudioProcessor();
}
