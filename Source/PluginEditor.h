#pragma once

#include <JuceHeader.h>

#include <array>

#include "PluginProcessor.h"

class IndianShrutiPluginAudioProcessorEditor final : public juce::AudioProcessorEditor,
                                                    private juce::Timer
{
public:
    explicit IndianShrutiPluginAudioProcessorEditor(IndianShrutiPluginAudioProcessor& processor);
    ~IndianShrutiPluginAudioProcessorEditor() override = default;

    void paint(juce::Graphics& graphics) override;
    void resized() override;
    bool keyPressed(const juce::KeyPress& key) override;
    bool keyStateChanged(bool isKeyDown) override;
    void mouseDown(const juce::MouseEvent& event) override;

private:
    void timerCallback() override;
    void updateToggleText();
    bool isPcKeyboardEnabled() const;
    int midiNoteForKeyPress(const juce::KeyPress& key) const;
    int midiNoteForKeyCode(int keyCode) const;
    void releaseInactiveComputerKeys();

    IndianShrutiPluginAudioProcessor& audioProcessor;

    juce::Label titleLabel;
    juce::Label subtitleLabel;
    juce::Label instrumentSectionLabel;
    juce::Label tuningSectionLabel;
    juce::Label expressionSectionLabel;
    juce::Label outputSectionLabel;
    juce::Label keyboardSectionLabel;
    juce::Label instrumentLabel;
    juce::Label ragaLabel;
    juce::Label tuningLabel;
    juce::Label baseFrequencyLabel;
    juce::Label glideTimeLabel;
    juce::Label gamakaDepthLabel;
    juce::Label gamakaRateLabel;
    juce::Label droneLevelLabel;
    juce::Label dronePatternLabel;
    juce::Label droneMotionLabel;
    juce::Label droneBrightnessLabel;
    juce::Label outputLevelLabel;
    juce::Label baseFrequencyHintLabel;
    juce::Label glideTimeHintLabel;
    juce::Label gamakaHintLabel;
    juce::Label droneHintLabel;
    juce::Label keyboardHintLabel;
    juce::Label outputLevelHintLabel;
    juce::Label shrutiStripLabel;

    juce::ComboBox instrumentSelector;
    juce::ComboBox ragaSelector;
    juce::ComboBox tuningSelector;
    juce::ComboBox dronePatternSelector;
    juce::ToggleButton monoLegatoButton;
    juce::ToggleButton tanpuraDroneButton;
    juce::ToggleButton pcKeyboardButton;
    juce::Slider baseFrequencySlider;
    juce::Slider glideTimeSlider;
    juce::Slider gamakaDepthSlider;
    juce::Slider gamakaRateSlider;
    juce::Slider droneLevelSlider;
    juce::Slider droneMotionSlider;
    juce::Slider droneBrightnessSlider;
    juce::Slider outputLevelSlider;

    using ComboAttachment = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<ComboAttachment> instrumentAttachment;
    std::unique_ptr<ComboAttachment> ragaAttachment;
    std::unique_ptr<ComboAttachment> tuningAttachment;
    std::unique_ptr<ComboAttachment> dronePatternAttachment;
    std::unique_ptr<ButtonAttachment> monoLegatoAttachment;
    std::unique_ptr<ButtonAttachment> tanpuraDroneAttachment;
    std::unique_ptr<ButtonAttachment> pcKeyboardAttachment;
    std::unique_ptr<SliderAttachment> baseFrequencyAttachment;
    std::unique_ptr<SliderAttachment> glideTimeAttachment;
    std::unique_ptr<SliderAttachment> gamakaDepthAttachment;
    std::unique_ptr<SliderAttachment> gamakaRateAttachment;
    std::unique_ptr<SliderAttachment> droneLevelAttachment;
    std::unique_ptr<SliderAttachment> droneMotionAttachment;
    std::unique_ptr<SliderAttachment> droneBrightnessAttachment;
    std::unique_ptr<SliderAttachment> outputLevelAttachment;
    std::array<bool, 128> activeComputerNotes {};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(IndianShrutiPluginAudioProcessorEditor)
};
