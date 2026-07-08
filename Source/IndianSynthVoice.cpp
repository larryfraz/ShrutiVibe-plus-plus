#include "IndianSynthVoice.h"

#include <cmath>

double IndianSynthVoice::sharedPreviousFrequency = 0.0;

IndianSynthVoice::IndianSynthVoice(juce::AudioProcessorValueTreeState& stateToUse)
    : state(stateToUse)
{
    adsrParams.attack = 0.01f;
    adsrParams.decay = 0.18f;
    adsrParams.sustain = 0.72f;
    adsrParams.release = 0.45f;
    adsr.setParameters(adsrParams);
}

bool IndianSynthVoice::canPlaySound(juce::SynthesiserSound* sound)
{
    return dynamic_cast<IndianSynthSound*> (sound) != nullptr;
}

void IndianSynthVoice::startNote(int midiNoteNumber,
                                 float velocity,
                                 juce::SynthesiserSound*,
                                 int currentPitchWheelPosition)
{
    pitchWheelMoved(currentPitchWheelPosition);

    targetFrequency = getTargetFrequency(midiNoteNumber);
    const auto glideMilliseconds = state.getRawParameterValue("glideTime")->load();
    const auto glideSamples = static_cast<int>((glideMilliseconds / 1000.0f) * static_cast<float>(getSampleRate()));

    const auto startFrequency = previousFrequency > 0.0 ? previousFrequency : sharedPreviousFrequency;

    if (startFrequency > 0.0 && glideSamples > 0)
    {
        currentFrequency = startFrequency;
        glideSamplesRemaining = glideSamples;
        glideStep = (targetFrequency - currentFrequency) / static_cast<double>(glideSamplesRemaining);
    }
    else
    {
        currentFrequency = targetFrequency;
        glideSamplesRemaining = 0;
        glideStep = 0.0;
    }

    updateAngleDelta();
    level = static_cast<double>(velocity) * 0.18;
    adsr.noteOn();
}

void IndianSynthVoice::stopNote(float, bool allowTailOff)
{
    adsr.noteOff();

    if (! allowTailOff || ! adsr.isActive())
        clearCurrentNote();
}

void IndianSynthVoice::pitchWheelMoved(int newPitchWheelValue)
{
    const auto normalized = (static_cast<float>(newPitchWheelValue) - 8192.0f) / 8192.0f;
    pitchBendSemitones = juce::jlimit(-2.0f, 2.0f, normalized * 2.0f);
    updateAngleDelta();
}

void IndianSynthVoice::controllerMoved(int controllerNumber, int newControllerValue)
{
    if (controllerNumber == 1)
        modWheelAmount = juce::jlimit(0.0f, 1.0f, static_cast<float>(newControllerValue) / 127.0f);
}

void IndianSynthVoice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer,
                                       int startSample,
                                       int numSamples)
{
    if (angleDelta == 0.0)
        return;

    for (int sample = 0; sample < numSamples; ++sample)
    {
        if (glideSamplesRemaining > 0)
        {
            currentFrequency += glideStep;
            --glideSamplesRemaining;
            updateAngleDelta();
        }
        else
        {
            currentFrequency = targetFrequency;
        }

        const auto envelope = adsr.getNextSample();
        const auto instrument = instrumentFromParameter(state.getRawParameterValue("instrument")->load());
        const auto gamakaDepthCents = state.getRawParameterValue("gamakaDepth")->load()
            * (0.35f + 1.65f * modWheelAmount);
        const auto gamakaRate = state.getRawParameterValue("gamakaRate")->load()
            * (1.0f + 0.45f * modWheelAmount);
        const auto gamakaRatio = std::pow(2.0, (std::sin(gamakaPhase) * gamakaDepthCents) / 1200.0);
        angleDelta = ((currentFrequency * gamakaRatio) / getSampleRate()) * juce::MathConstants<double>::twoPi;
        const auto currentSample = static_cast<float>(renderInstrumentSample(instrument) * level * envelope);

        for (int channel = 0; channel < outputBuffer.getNumChannels(); ++channel)
            outputBuffer.addSample(channel, startSample, currentSample);

        currentAngle += angleDelta;
        gamakaPhase += (static_cast<double>(gamakaRate) / getSampleRate()) * juce::MathConstants<double>::twoPi;
        ++startSample;
    }

    if (! adsr.isActive())
        clearCurrentNote();

    previousFrequency = currentFrequency;
    sharedPreviousFrequency = currentFrequency;
}

IndianSynthVoice::InstrumentModel IndianSynthVoice::instrumentFromParameter(float value)
{
    const auto index = juce::jlimit(0, 5, static_cast<int>(std::round(value)));
    return static_cast<InstrumentModel>(index);
}

double IndianSynthVoice::renderInstrumentSample(InstrumentModel instrument)
{
    const auto sine = std::sin(currentAngle);
    const auto breath = (random.nextDouble() * 2.0 - 1.0) * 0.04;

    switch (instrument)
    {
        case InstrumentModel::Sitar:
            return sine
                + 0.55 * std::sin(currentAngle * 2.0)
                + 0.38 * std::sin(currentAngle * 3.0)
                + 0.24 * std::sin(currentAngle * 5.0)
                + 0.12 * std::sin(currentAngle * 8.0);

        case InstrumentModel::Bansuri:
            return 0.95 * sine
                + 0.16 * std::sin(currentAngle * 2.0)
                + breath;

        case InstrumentModel::Tanpura:
            return 0.58 * sine
                + 0.42 * std::sin(currentAngle * 1.5)
                + 0.24 * std::sin(currentAngle * 2.0)
                + 0.18 * std::sin(currentAngle * 3.0);

        case InstrumentModel::Santoor:
            return 0.82 * sine
                + 0.45 * std::sin(currentAngle * 2.0)
                + 0.32 * std::sin(currentAngle * 4.0)
                + 0.16 * std::sin(currentAngle * 7.0);

        case InstrumentModel::Shehnai:
            return 0.78 * sine
                + 0.62 * std::sin(currentAngle * 2.0)
                + 0.45 * std::sin(currentAngle * 3.0)
                + 0.22 * std::sin(currentAngle * 4.0)
                + breath * 1.4;

        case InstrumentModel::Sarod:
            return 0.85 * sine
                + 0.44 * std::sin(currentAngle * 2.0)
                + 0.25 * std::sin(currentAngle * 3.0)
                + 0.18 * std::sin(currentAngle * 6.0);
    }

    return sine;
}

double IndianSynthVoice::getTargetFrequency(int midiNoteNumber) const
{
    const auto tuning = TuningSystem::fromParameterValue(state.getRawParameterValue("tuning")->load());
    const auto baseFrequency = static_cast<double>(state.getRawParameterValue("baseFrequency")->load());
    const auto ragaNote = applyRagaPreset(midiNoteNumber);
    const auto tunedFrequency = TuningSystem::getFrequency(tuning, ragaNote, baseFrequency);
    const auto ragaRatio = std::pow(2.0, getRagaCentsOffset(ragaNote) / 1200.0);
    return tunedFrequency * ragaRatio * std::pow(2.0, pitchBendSemitones / 12.0);
}

int IndianSynthVoice::applyRagaPreset(int midiNoteNumber) const
{
    const auto raga = static_cast<int>(std::round(state.getRawParameterValue("raga")->load()));
    if (raga == 0)
        return midiNoteNumber;

    static constexpr int scaleCount = 7;
    static constexpr int bhairav[scaleCount] = { 0, 1, 4, 5, 7, 8, 11 };
    static constexpr int bhairavi[scaleCount] = { 0, 1, 3, 5, 7, 8, 10 };
    static constexpr int todi[scaleCount] = { 0, 1, 3, 6, 7, 8, 11 };
    static constexpr int kalyani[scaleCount] = { 0, 2, 4, 6, 7, 9, 11 };
    static constexpr int darbari[scaleCount] = { 0, 2, 3, 5, 7, 8, 10 };

    const int* scale = bhairav;
    if (raga == 2) scale = bhairavi;
    if (raga == 3) scale = todi;
    if (raga == 4) scale = kalyani;
    if (raga == 5) scale = darbari;

    const auto relative = midiNoteNumber - 60;
    const auto octave = static_cast<int>(std::floor(relative / 12.0));
    const auto chroma = ((relative % 12) + 12) % 12;
    auto best = scale[0];
    auto bestDistance = 12;

    for (int index = 0; index < scaleCount; ++index)
    {
        const auto distance = std::abs(scale[index] - chroma);
        if (distance < bestDistance)
        {
            best = scale[index];
            bestDistance = distance;
        }
    }

    return 60 + octave * 12 + best;
}

double IndianSynthVoice::getRagaCentsOffset(int midiNoteNumber) const
{
    const auto raga = static_cast<int>(std::round(state.getRawParameterValue("raga")->load()));
    if (raga == 0)
        return 0.0;

    const auto chroma = ((midiNoteNumber - 60) % 12 + 12) % 12;

    if (raga == 1 && (chroma == 1 || chroma == 8))
        return -18.0;
    if (raga == 2 && (chroma == 3 || chroma == 10))
        return -14.0;
    if (raga == 3 && (chroma == 1 || chroma == 3 || chroma == 8))
        return -24.0;
    if (raga == 4 && chroma == 6)
        return 12.0;
    if (raga == 5 && (chroma == 3 || chroma == 10))
        return -22.0;

    return 0.0;
}

void IndianSynthVoice::updateAngleDelta()
{
    if (getSampleRate() > 0.0 && currentFrequency > 0.0)
        angleDelta = (currentFrequency / getSampleRate()) * juce::MathConstants<double>::twoPi;
}
