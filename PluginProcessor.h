#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <atomic>
#include <memory>
#include <vector>
#include "Biquad.h"
#include "FastMath.h"
#include "Preamp.h"

class IronboundAudioProcessor : public juce::AudioProcessor
{
public:
    IronboundAudioProcessor();
    ~IronboundAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    void reset() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    using AudioProcessor::processBlock;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 1.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    bool loadIR (int slot, const juce::File& file);
    void clearIR (int slot);
    juce::String getIRName (int slot) const;
    int getIRRevision() const noexcept { return irRevision.load(); }

    struct Preset { juce::String name; std::vector<std::pair<juce::String, float>> values; };
    static const std::vector<Preset>& getPresets();
    void applyPreset (int index);

    static juce::AudioProcessorValueTreeState::ParameterLayout createLayout();
    juce::AudioProcessorValueTreeState apvts;

    std::atomic<float> gateMeter { 1.0f };
    std::atomic<float> outputPeak { 0.0f };

private:
    struct ParamRefs
    {
        std::atomic<float> *input = nullptr, *diLevel = nullptr,
                           *gateOn = nullptr, *gateThresh = nullptr, *gateRelease = nullptr,
                           *boostOn = nullptr, *tight = nullptr, *boostDrive = nullptr, *boostTone = nullptr, *boostLevel = nullptr,
                           *lead = nullptr, *gain = nullptr, *leadGain = nullptr, *leadVol = nullptr,
                           *bass = nullptr, *mid = nullptr, *treble = nullptr, *depth = nullptr, *presence = nullptr,
                           *cabOn = nullptr, *irALevel = nullptr, *irALoCut = nullptr, *irBLevel = nullptr, *irBLoCut = nullptr,
                           *irBlend = nullptr, *irBInvert = nullptr, *loCut = nullptr, *hiCut = nullptr, *output = nullptr;
    } par;

    struct FilterCache
    {
        float tight = 0.0f, boostTone = 0.0f, bass = 0.0f, mid = 0.0f, treble = 0.0f, depth = 0.0f, presence = 0.0f,
              irALo = 0.0f, irBLo = 0.0f, loCut = 0.0f, hiCut = 0.0f;
    } last;
    bool filtersDirty = true;

    struct AmpCtl
    {
        bool boostOn = true;
        float bDrive = 1.0f, bLevel = 1.0f, g1R = 1.0f, g2R = 1.0f, g1L = 1.0f, g2L = 1.0f;
        float leadVolTarget = 1.0f, chTarget = 0.0f, chStep = 0.0f;
    };

    void updateFilters();
    void resetFilters();
    void runAmp (float* x, size_t num, const AmpCtl& a) noexcept;

    double sr = 44100.0, osRate = 176400.0;
    int osStages = 2;
    bool prepared = false;
    juce::AudioBuffer<float> mono, monoB, dryBuf;
    std::unique_ptr<juce::dsp::Oversampling<float>> os;

    std::vector<float> gateGainBuf;
    float gateEnv = 0.0f, gateGainState = 1.0f, detAtk = 0.0f, detRel = 0.0f, gateAtkCoef = 0.0f;
    int gateHold = 0, holdSamples = 0;
    bool gateIsOpen = true;

    Biquad bTight, bMid, bTone;
    Preamp rhythmAmp, leadAmp;
    float chMix = 0.0f, leadVolCur = 1.0f;
    Biquad tBass, tMid, tTreble, pDepth, pPresence;
    Biquad cHp, cPeak, cNotch, cLp1, cLp2;
    juce::dsp::Convolution conv[2];
    std::atomic<bool> irLoaded[2];
    std::atomic<int> irRevision { 0 };
    mutable juce::CriticalSection irLock;
    juce::File irFile[2];
    Biquad irALo, irBLo;
    juce::SmoothedValue<float> blendSm { 0.5f };
    Biquad loCut, hiCut;

    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Multiplicative> inGain { 1.0f }, outGain { 1.0f };
    juce::SmoothedValue<float> diGain { 0.0f };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (IronboundAudioProcessor)
};
