#include "PluginProcessor.h"

#include "IndianSynthSound.h"
#include "IndianSynthVoice.h"
#include "PluginEditor.h"

#include <cmath>

IndianShrutiPluginAudioProcessor::IndianShrutiPluginAudioProcessor()
    : AudioProcessor(BusesProperties()
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "Parameters", createParameterLayout())
{
    resetMonoLegatoState();

    for (int voice = 0; voice < 12; ++voice)
        synth.addVoice(new IndianSynthVoice(parameters));

    synth.addSound(new IndianSynthSound());
}

void IndianShrutiPluginAudioProcessor::prepareToPlay(double sampleRate, int)
{
    synth.allNotesOff(0, false);
    synth.setCurrentPlaybackSampleRate(sampleRate);
    outputGain.reset(sampleRate, 0.02);
    outputGain.setCurrentAndTargetValue(parameters.getRawParameterValue("outputLevel")->load());
    droneGain.reset(sampleRate, 0.035);
    droneGain.setCurrentAndTargetValue(
        parameters.getRawParameterValue("tanpuraDrone")->load() > 0.5f
            ? parameters.getRawParameterValue("droneLevel")->load()
            : 0.0f);
    resetMonoLegatoState();
    tanpuraPhaseSa = 0.0;
    tanpuraPhasePa = 0.0;
    tanpuraPhaseHighSa = 0.0;
}

void IndianShrutiPluginAudioProcessor::releaseResources()
{
}

bool IndianShrutiPluginAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& output = layouts.getMainOutputChannelSet();
    return output == juce::AudioChannelSet::mono() || output == juce::AudioChannelSet::stereo();
}

void IndianShrutiPluginAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                                    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;

    buffer.clear();
    addQueuedKeyboardMidi(midiMessages);

    if (parameters.getRawParameterValue("monoLegato")->load() > 0.5f)
        processMonoLegatoMidi(midiMessages);
    else
        resetMonoLegatoState();

    synth.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());
    renderTanpuraDrone(buffer);
    applySmoothedOutputGain(buffer);
}

void IndianShrutiPluginAudioProcessor::enqueueKeyboardNoteOn(int midiNote, float velocity)
{
    const juce::ScopedLock lock(keyboardMidiLock);
    queuedKeyboardMidi.addEvent(juce::MidiMessage::noteOn(1, midiNote, velocity), 0);
}

void IndianShrutiPluginAudioProcessor::enqueueKeyboardNoteOff(int midiNote)
{
    const juce::ScopedLock lock(keyboardMidiLock);
    queuedKeyboardMidi.addEvent(juce::MidiMessage::noteOff(1, midiNote), 0);
}

void IndianShrutiPluginAudioProcessor::addQueuedKeyboardMidi(juce::MidiBuffer& midiMessages)
{
    const juce::ScopedLock lock(keyboardMidiLock);
    for (const auto metadata : queuedKeyboardMidi)
        midiMessages.addEvent(metadata.getMessage(), metadata.samplePosition);
    queuedKeyboardMidi.clear();
}

void IndianShrutiPluginAudioProcessor::processMonoLegatoMidi(juce::MidiBuffer& midiMessages)
{
    juce::MidiBuffer processed;

    for (const auto metadata : midiMessages)
    {
        auto message = metadata.getMessage();
        const auto samplePosition = metadata.samplePosition;
        const auto channelIndex = juce::jlimit(0, 15, message.getChannel() - 1);
        auto& currentNote = monoCurrentNotes[static_cast<size_t>(channelIndex)];

        if (message.isNoteOn())
        {
            if (currentNote >= 0)
                processed.addEvent(juce::MidiMessage::noteOff(message.getChannel(), currentNote), samplePosition);

            currentNote = message.getNoteNumber();
            processed.addEvent(message, samplePosition);
        }
        else if (message.isNoteOff())
        {
            if (message.getNoteNumber() == currentNote)
            {
                processed.addEvent(message, samplePosition);
                currentNote = -1;
            }
        }
        else if (message.isAllNotesOff() || message.isAllSoundOff())
        {
            currentNote = -1;
            processed.addEvent(message, samplePosition);
        }
        else
        {
            processed.addEvent(message, samplePosition);
        }
    }

    midiMessages.swapWith(processed);
}

void IndianShrutiPluginAudioProcessor::resetMonoLegatoState()
{
    monoCurrentNotes.fill(-1);
}

void IndianShrutiPluginAudioProcessor::renderTanpuraDrone(juce::AudioBuffer<float>& buffer)
{
    const auto sampleRate = getSampleRate();
    if (sampleRate <= 0.0)
        return;

    const auto baseFrequency = static_cast<double>(parameters.getRawParameterValue("baseFrequency")->load());
    const auto targetLevel = parameters.getRawParameterValue("tanpuraDrone")->load() > 0.5f
        ? parameters.getRawParameterValue("droneLevel")->load()
        : 0.0f;
    droneGain.setTargetValue(targetLevel);

    if (targetLevel <= 0.0f && ! droneGain.isSmoothing())
        return;

    const auto pattern = static_cast<int>(std::round(parameters.getRawParameterValue("dronePattern")->load()));
    const auto motion = static_cast<double>(parameters.getRawParameterValue("droneMotion")->load());
    const auto brightness = static_cast<double>(parameters.getRawParameterValue("droneBrightness")->load());
    auto middleRatio = 1.5;
    auto upperRatio = 2.0;

    if (pattern == 1)
        middleRatio = 4.0 / 3.0;
    else if (pattern == 2)
        middleRatio = 15.0 / 8.0;
    else if (pattern == 3)
    {
        middleRatio = 1.5;
        upperRatio = 15.0 / 8.0;
    }

    const auto paFrequency = baseFrequency * middleRatio;
    const auto upperFrequency = baseFrequency * upperRatio;
    const auto saDelta = (baseFrequency / sampleRate) * juce::MathConstants<double>::twoPi;
    const auto paDelta = (paFrequency / sampleRate) * juce::MathConstants<double>::twoPi;
    const auto highSaDelta = (upperFrequency / sampleRate) * juce::MathConstants<double>::twoPi;

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto level = static_cast<double>(droneGain.getNextValue());
        const auto shimmer = 0.72 + motion * 0.28 * std::sin(tanpuraPhaseHighSa * 0.5);
        const auto jawari = brightness
            * (0.10 * std::sin(tanpuraPhaseSa * 3.0)
               + 0.07 * std::sin(tanpuraPhasePa * 4.0)
               + 0.05 * std::sin(tanpuraPhaseHighSa * 5.0));
        const auto drone = level * shimmer
            * (0.48 * std::sin(tanpuraPhaseSa)
               + 0.28 * std::sin(tanpuraPhasePa)
               + 0.18 * std::sin(tanpuraPhaseHighSa)
               + 0.08 * std::sin(tanpuraPhaseSa * 2.0)
               + jawari);

        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.addSample(channel, sample, static_cast<float>(drone));

        tanpuraPhaseSa += saDelta;
        tanpuraPhasePa += paDelta;
        tanpuraPhaseHighSa += highSaDelta;
    }
}

void IndianShrutiPluginAudioProcessor::applySmoothedOutputGain(juce::AudioBuffer<float>& buffer)
{
    outputGain.setTargetValue(parameters.getRawParameterValue("outputLevel")->load());

    if (! outputGain.isSmoothing())
    {
        buffer.applyGain(outputGain.getCurrentValue());
        return;
    }

    for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
    {
        const auto gain = outputGain.getNextValue();
        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
            buffer.setSample(channel, sample, buffer.getSample(channel, sample) * gain);
    }
}

juce::AudioProcessorEditor* IndianShrutiPluginAudioProcessor::createEditor()
{
    return new IndianShrutiPluginAudioProcessorEditor(*this);
}

void IndianShrutiPluginAudioProcessor::setCurrentProgram(int)
{
}

const juce::String IndianShrutiPluginAudioProcessor::getProgramName(int)
{
    return {};
}

void IndianShrutiPluginAudioProcessor::changeProgramName(int, const juce::String&)
{
}

void IndianShrutiPluginAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    juce::MemoryOutputStream stream(destData, false);
    parameters.state.writeToStream(stream);
}

void IndianShrutiPluginAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (auto tree = juce::ValueTree::readFromData(data, static_cast<size_t>(sizeInBytes)); tree.isValid())
        parameters.replaceState(tree);
}

juce::AudioProcessorValueTreeState::ParameterLayout
IndianShrutiPluginAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("instrument", 1),
        "Instrument",
        juce::StringArray {
            "Sitar",
            "Bansuri",
            "Tanpura",
            "Santoor",
            "Shehnai",
            "Sarod" },
        0));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("raga", 1),
        "Raga",
        juce::StringArray {
            "Chromatic",
            "Bhairav",
            "Bhairavi",
            "Todi",
            "Kalyani / Yaman",
            "Darbari" },
        0));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("monoLegato", 1),
        "Mono Legato",
        false));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("pcKeyboard", 1),
        "PC Keyboard",
        false));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("tuning", 1),
        "Tuning",
        juce::StringArray {
            "22 Shruti",
            "5-Limit Just Intonation",
            "4-TET",
            "12-TET",
            "19-TET",
            "24-TET",
            "Pythagorean" },
        0));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("baseFrequency", 1),
        "Base Frequency",
        juce::NormalisableRange<float>(220.0f, 880.0f, 0.01f),
        261.625565f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("glideTime", 1),
        "Glide Time",
        juce::NormalisableRange<float>(0.0f, 850.0f, 1.0f),
        90.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("gamakaDepth", 1),
        "Gamaka Depth",
        juce::NormalisableRange<float>(0.0f, 85.0f, 0.1f),
        14.0f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("gamakaRate", 1),
        "Gamaka Rate",
        juce::NormalisableRange<float>(0.1f, 9.0f, 0.01f),
        4.2f));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID("tanpuraDrone", 1),
        "Tanpura Drone",
        false));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID("dronePattern", 1),
        "Drone Pattern",
        juce::StringArray {
            "Sa Pa Sa",
            "Sa Ma Sa",
            "Sa Ni Sa",
            "Sa Pa Ni" },
        0));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("droneLevel", 1),
        "Drone Level",
        juce::NormalisableRange<float>(0.0f, 0.35f, 0.001f),
        0.08f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("droneMotion", 1),
        "Drone Motion",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
        0.55f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("droneBrightness", 1),
        "Drone Brightness",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
        0.42f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID("outputLevel", 1),
        "Output Level",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.001f),
        0.85f));

    return { params.begin(), params.end() };
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new IndianShrutiPluginAudioProcessor();
}
