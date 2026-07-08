#pragma once

#include <JuceHeader.h>

#include "IndianSynthSound.h"
#include "TuningSystem.h"

class IndianSynthVoice final : public juce::SynthesiserVoice
{
public:
    explicit IndianSynthVoice(juce::AudioProcessorValueTreeState& stateToUse);

    bool canPlaySound(juce::SynthesiserSound* sound) override;

    void startNote(int midiNoteNumber,
                   float velocity,
                   juce::SynthesiserSound* sound,
                   int currentPitchWheelPosition) override;

    void stopNote(float velocity, bool allowTailOff) override;
    void pitchWheelMoved(int newPitchWheelValue) override;
    void controllerMoved(int controllerNumber, int newControllerValue) override;

    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer,
                         int startSample,
                         int numSamples) override;

private:
    enum class InstrumentModel
    {
        Sitar = 0,
        Bansuri,
        Tanpura,
        Santoor,
        Shehnai,
        Sarod
    };

    static InstrumentModel instrumentFromParameter(float value);

    double renderInstrumentSample(InstrumentModel instrument);
    double getTargetFrequency(int midiNoteNumber) const;
    int applyRagaPreset(int midiNoteNumber) const;
    double getRagaCentsOffset(int midiNoteNumber) const;
    void updateAngleDelta();

    juce::AudioProcessorValueTreeState& state;
    juce::ADSR adsr;
    juce::ADSR::Parameters adsrParams;
    static double sharedPreviousFrequency;

    double currentAngle = 0.0;
    double angleDelta = 0.0;
    double currentFrequency = 0.0;
    double targetFrequency = 0.0;
    double previousFrequency = 0.0;
    double level = 0.0;
    double glideStep = 0.0;
    double gamakaPhase = 0.0;
    int glideSamplesRemaining = 0;
    float pitchBendSemitones = 0.0f;
    float modWheelAmount = 0.0f;
    juce::Random random;
};
