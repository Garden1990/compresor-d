#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <cmath>

juce::AudioProcessorValueTreeState::ParameterLayout API2500XAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> p;

    p.push_back (std::make_unique<juce::AudioParameterFloat>("input", "Input Gain", -18.0f, 18.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("thresh", "Threshold", -40.0f, 0.0f, -10.0f));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("ratio", "Ratio", juce::StringArray{"1.5:1", "2:1", "3:1", "4:1", "6:1", "10:1"}, 1));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("attack", "Attack", juce::StringArray{"0.1 ms", "0.3 ms", "1 ms", "3 ms", "10 ms", "30 ms"}, 4));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("release", "Release", juce::StringArray{"50 ms", "100 ms", "250 ms", "500 ms", "1000 ms", "Auto"}, 5));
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
    p.push_back (std::make_unique<juce::AudioParameterChoice>("overs", "Oversampling", juce::StringArray{"Off", "2x", "4x"}, 1));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("os_phase", "OS Phase", juce::StringArray{"Min-Phase", "Lin-Phase"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterBool>("tone2520", "Tone 2520", true));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("core2520", "2520 Core", juce::StringArray{"Steel", "Nickel", "Hybrid"}, 0));

    p.push_back (std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup Gain", -18.0f, 18.0f, 0.0f));
    p.push_back (std::make_unique<juce::AudioParameterFloat>("mix", "Mix", 0.0f, 100.0f, 100.0f));
    p.push_back (std::make_unique<juce::AudioParameterBool>("autogain", "Auto Gain", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("gainmatch", "Gain Match", true));
    p.push_back (std::make_unique<juce::AudioParameterBool>("softclip", "Soft Clip", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("delta", "Delta Listen", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("sclisten", "SC Listen", false));
    p.push_back (std::make_unique<juce::AudioParameterBool>("active", "In / Active", true));
    p.push_back (std::make_unique<juce::AudioParameterBool>("lock", "Param Lock", false));
    p.push_back (std::make_unique<juce::AudioParameterInt>("an_time", "Analyzer Time", 5, 15, 10));
    p.push_back (std::make_unique<juce::AudioParameterChoice>("an_goal", "Analyzer Goal", juce::StringArray{"Glue / Bus", "Punch", "Leveling"}, 0));
    p.push_back (std::make_unique<juce::AudioParameterBool>("autotarget", "Dynamic Auto-Target", false));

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

    const float pi = juce::MathConstants<float>::pi;
    for (int i = 0; i < firTaps; ++i) {
        float x = (float)i - (firTaps - 1) * 0.5f;
        float w = 0.54f - 0.46f * std::cos (2.0f * pi * (float)i / (float)(firTaps - 1));
        float h = (x == 0.0f) ? 0.5f : std::sin (pi * 0.5f * x) / (pi * x);
        firCoeff[i] = h * w;
    }

    pushHistory ("Inicio");
}

API2500XAudioProcessor::~API2500XAudioProcessor() {}

void API2500XAudioProcessor::prepareToPlay (double sampleRate, int) {
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    envL = envR = fbL = fbR = 0.0f;
    scHpZ1L = scHpZ1R = scTiltL = scTiltR = 0.0f;
    thrustZ1L = thrustZ1R = 0.0f;
    firBufL.fill (0.0f);
    firBufR.fill (0.0f);
}

void API2500XAudioProcessor::releaseResources() {}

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

    const int numSamples = buffer.getNumSamples();
    if (numSamples == 0 || buffer.getNumChannels() < 2) return;

    auto* chL = buffer.getWritePointer (0);
    auto* chR = buffer.getWritePointer (1);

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
    float hpA      = std::exp (-2.0f * juce::MathConstants<float>::pi * scHpfHz / (float)currentSampleRate);
    float tiltG    = scTiltDB * 0.08f;
    float thAmt    = (thrustMode == 1) ? 0.25f : ((thrustMode == 2) ? 0.55f : 0.0f);
    int osFactor   = (oversMode == 0) ? 1 : ((oversMode == 1) ? 2 : 4);

    if (autoGain)
        mkGain *= juce::Decibels::decibelsToGain (std::abs (thresh) * (1.0f - 1.0f / ratioVal) * 0.45f);

    float blockGR = 0.0f;
    float blockEnv = -60.0f;
    double rmsSum = 0.0;
    double corrNum = 0.0, corrDenL = 0.0, corrDenR = 0.0;

    for (int i = 0; i < numSamples; ++i) {
        float dryL = chL[i];
        float dryR = chR[i];

        float sL = dryL * inGain;
        float sR = dryR * inGain;

        float c1 = sL, c2 = sR;
        if (msMode == 1) {
            c1 = (sL + sR) * 0.70710678f;
            c2 = (sL - sR) * 0.70710678f;
        }

        float sc1 = (topoMode == 1) ? fbL : c1;
        float sc2 = (topoMode == 1) ? fbR : c2;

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
        envL = (a1 > envL) ? (attC * envL + (1.0f - attC) * a1) : (relC * envL + (1.0f - relC) * a1);
        envR = (a2 > envR) ? (attC * envR + (1.0f - attC) * a2) : (relC * envR + (1.0f - relC) * a2);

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

        c1 *= juce::Decibels::decibelsToGain (gr1);
        c2 *= juce::Decibels::decibelsToGain (gr2);

        if (toneOn) {
            if (osPhase == 1 && osFactor > 1) {
                for (int k = firTaps - 1; k > 0; --k) {
                    firBufL[k] = firBufL[k - 1];
                    firBufR[k] = firBufR[k - 1];
                }
                firBufL[0] = c1;
                firBufR[0] = c2;
                float fl = 0.0f, fr = 0.0f;
                for (int k = 0; k < firTaps; ++k) {
                    fl += firBufL[k] * firCoeff[k];
                    fr += firBufR[k] * firCoeff[k];
                }
                c1 = fl * 1.95f;
                c2 = fr * 1.95f;
            }

            float acc1 = 0.0f, acc2 = 0.0f;
            for (int os = 0; os < osFactor; ++os) {
                acc1 += sat2520 (c1, drive, coreType, bias);
                acc2 += sat2520 (c2, drive, coreType, bias);
            }
            c1 = acc1 / (float)osFactor;
            c2 = acc2 / (float)osFactor;
        }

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

        inRmsAcc  = 0.999f * inRmsAcc  + 0.001f * (dryL * dryL + dryR * dryR);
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

        if (scListen) {
            chL[i] = sc1F;
            chR[i] = sc2F;
        } else if (deltaMode) {
            chL[i] = dryL - outL;
            chR[i] = dryR - outR;
        } else {
            chL[i] = dryL * (1.0f - wetMix) + outL * wetMix;
            chR[i] = dryR * (1.0f - wetMix) + outR * wetMix;
        }

        rmsSum += 0.5 * (chL[i] * chL[i] + chR[i] * chR[i]);
        corrNum  += chL[i] * chR[i];
        corrDenL += chL[i] * chL[i];
        corrDenR += chR[i] * chR[i];
    }

    currentGR_dB.store (blockGR);
    currentEnv_dB.store (blockEnv);
    rmsLevel_dB.store (20.0f * std::log10 ((float)std::sqrt (rmsSum / numSamples) + 1e-6f));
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
    if (historyStack.size() >= 20)
        historyStack.erase (historyStack.begin());

    historyStack.push_back ({ apvts.copyState(), label });
    historyPos = (int)historyStack.size() - 1;
}

void API2500XAudioProcessor::undoHistory() {
    if (historyPos > 0) {
        historyPos--;
        apvts.replaceState (historyStack[historyPos].state.createCopy());
        infoText = "Deshacer (Ctrl+Z): " + historyStack[historyPos].description;
    }
}

void API2500XAudioProcessor::redoHistory() {
    if (historyPos < (int)historyStack.size() - 1) {
        historyPos++;
        apvts.replaceState (historyStack[historyPos].state.createCopy());
        infoText = "Rehacer (Ctrl+Y): " + historyStack[historyPos].description;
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

void API2500XAudioProcessor::setCurrentProgram (int index) {
    currentProgramIdx = juce::jlimit (0, 3, index);
    if (currentProgramIdx == 0) {
        apvts.getParameter ("thresh")->setValueNotifyingHost ((-10.0f + 40.0f) / 40.0f);
        apvts.getParameter ("ratio")->setValueNotifyingHost (1.0f / 5.0f);
        apvts.getParameter ("attack")->setValueNotifyingHost (4.0f / 5.0f);
        apvts.getParameter ("core2520")->setValueNotifyingHost (0.0f);
        infoText = "Preset: Mix Bus Glue (Ratio 2:1, Ataque 10ms, Steel Core).";
    } else if (currentProgramIdx == 1) {
        apvts.getParameter ("thresh")->setValueNotifyingHost ((-14.0f + 40.0f) / 40.0f);
        apvts.getParameter ("ratio")->setValueNotifyingHost (3.0f / 5.0f);
        apvts.getParameter ("thrust")->setValueNotifyingHost (1.0f);
        apvts.getParameter ("core2520")->setValueNotifyingHost (0.0f);
        infoText = "Preset: Drum Bus Punch (Ratio 4:1, Thrust Loud, Steel Core).";
    } else if (currentProgramIdx == 2) {
        apvts.getParameter ("thresh")->setValueNotifyingHost ((-16.0f + 40.0f) / 40.0f);
        apvts.getParameter ("type")->setValueNotifyingHost (1.0f);
        apvts.getParameter ("core2520")->setValueNotifyingHost (0.5f);
        infoText = "Preset: Vocal Control (Topologia Old FB, Nickel Core).";
    } else {
        apvts.getParameter ("thresh")->setValueNotifyingHost ((-8.0f + 40.0f) / 40.0f);
        apvts.getParameter ("mode")->setValueNotifyingHost (1.0f);
        apvts.getParameter ("core2520")->setValueNotifyingHost (0.5f);
        infoText = "Preset: Mastering Silk (Modo M/S, Nickel Core, Ratio 1.5:1).";
    }
    pushHistory (getProgramName (currentProgramIdx));
}

const juce::String API2500XAudioProcessor::getProgramName (int index) {
    switch (index) {
        case 0: return "Mix Bus Glue";
        case 1: return "Drum Bus Punch";
        case 2: return "Vocal Control";
        default: return "Mastering Silk";
    }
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
