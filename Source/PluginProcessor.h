#pragma once

#include <JuceHeader.h>

#include <array>

class IndianShrutiPluginAudioProcessor final : public juce::AudioProcessor
{
public:
    IndianShrutiPluginAudioProcessor();
    ~IndianShrutiPluginAudioProcessor() override = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return true; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState& getValueTreeState() { return parameters; }
    void enqueueKeyboardNoteOn(int midiNote, float velocity);
    void enqueueKeyboardNoteOff(int midiNote);
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

private:
    void addQueuedKeyboardMidi(juce::MidiBuffer& midiMessages);
    void processMonoLegatoMidi(juce::MidiBuffer& midiMessages);
    void resetMonoLegatoState();
    void renderTanpuraDrone(juce::AudioBuffer<float>& buffer);
    void applySmoothedOutputGain(juce::AudioBuffer<float>& buffer);

    juce::AudioProcessorValueTreeState parameters;
    juce::Synthesiser synth;
    juce::CriticalSection keyboardMidiLock;
    juce::MidiBuffer queuedKeyboardMidi;
    std::array<int, 16> monoCurrentNotes {};
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> outputGain;
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> droneGain;
    double tanpuraPhaseSa = 0.0;
    double tanpuraPhasePa = 0.0;
    double tanpuraPhaseHighSa = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IndianShrutiPluginAudioProcessor)
};
