#include "PluginEditor.h"

#include <cctype>

namespace
{
constexpr auto glassCorner = 18.0f;

void fillLiquidGlassPanel(juce::Graphics& graphics, juce::Rectangle<float> bounds)
{
    juce::DropShadow(juce::Colour(0x55060a18), 18, { 0, 8 }).drawForRectangle(graphics, bounds.toNearestInt());

    juce::ColourGradient panelGradient(juce::Colour(0xc8ffffff),
                                       bounds.getX(), bounds.getY(),
                                       juce::Colour(0x56d8f8ff),
                                       bounds.getRight(), bounds.getBottom(),
                                       false);
    panelGradient.addColour(0.48, juce::Colour(0x76b5f6ff));
    panelGradient.addColour(1.0, juce::Colour(0x40ffffff));

    graphics.setGradientFill(panelGradient);
    graphics.fillRoundedRectangle(bounds, glassCorner);

    graphics.setColour(juce::Colour(0x80ffffff));
    graphics.drawRoundedRectangle(bounds.reduced(0.5f), glassCorner, 1.2f);

    graphics.setColour(juce::Colour(0x28ffffff));
    graphics.fillRoundedRectangle(bounds.reduced(10.0f).withHeight(24.0f), 12.0f);
}

void styleComboBox(juce::ComboBox& box)
{
    box.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0x44ffffff));
    box.setColour(juce::ComboBox::outlineColourId, juce::Colour(0x7dffffff));
    box.setColour(juce::ComboBox::textColourId, juce::Colour(0xfff8fdff));
    box.setColour(juce::ComboBox::arrowColourId, juce::Colour(0xff84f7ff));
}

void styleSlider(juce::Slider& slider)
{
    slider.setColour(juce::Slider::trackColourId, juce::Colour(0xff72f7ff));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xfffff0a6));
    slider.setColour(juce::Slider::backgroundColourId, juce::Colour(0x33ffffff));
    slider.setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0x30ffffff));
    slider.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xfff8fdff));
    slider.setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0x66ffffff));
}
}

IndianShrutiPluginAudioProcessorEditor::IndianShrutiPluginAudioProcessorEditor(
    IndianShrutiPluginAudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor)
{
    setSize(1080, 700);
    setWantsKeyboardFocus(true);

    titleLabel.setText("A World of Alternate Tunings", juce::dontSendNotification);
    titleLabel.setJustificationType(juce::Justification::centredLeft);
    titleLabel.setFont(juce::FontOptions(38.0f, juce::Font::bold));
    titleLabel.setColour(juce::Label::textColourId, juce::Colour(0xfff8fdff));
    addAndMakeVisible(titleLabel);

    subtitleLabel.setText("ShrutiVibe++ | Shruti, just intonation, equal temperaments, raga, drone, and gamaka",
                          juce::dontSendNotification);
    subtitleLabel.setJustificationType(juce::Justification::centredLeft);
    subtitleLabel.setColour(juce::Label::textColourId, juce::Colour(0xffd5f2eb));
    addAndMakeVisible(subtitleLabel);

    instrumentSectionLabel.setText("Instrument", juce::dontSendNotification);
    tuningSectionLabel.setText("Alternate Tunings", juce::dontSendNotification);
    expressionSectionLabel.setText("Expression", juce::dontSendNotification);
    outputSectionLabel.setText("Drone / Output", juce::dontSendNotification);
    keyboardSectionLabel.setText("PC Keyboard", juce::dontSendNotification);
    instrumentLabel.setText("Sound", juce::dontSendNotification);
    ragaLabel.setText("Raga", juce::dontSendNotification);
    tuningLabel.setText("System", juce::dontSendNotification);
    baseFrequencyLabel.setText("Sa / C4 Reference", juce::dontSendNotification);
    glideTimeLabel.setText("Glide Time", juce::dontSendNotification);
    gamakaDepthLabel.setText("Gamaka Depth", juce::dontSendNotification);
    gamakaRateLabel.setText("Gamaka Rate", juce::dontSendNotification);
    droneLevelLabel.setText("Drone Level", juce::dontSendNotification);
    dronePatternLabel.setText("Drone Pattern", juce::dontSendNotification);
    droneMotionLabel.setText("Drone Motion", juce::dontSendNotification);
    droneBrightnessLabel.setText("Drone Brightness", juce::dontSendNotification);
    outputLevelLabel.setText("Master Output", juce::dontSendNotification);
    baseFrequencyHintLabel.setText("Sets the root frequency used by the selected tuning.",
                                   juce::dontSendNotification);
    glideTimeHintLabel.setText("Slides pitch into the next note for meend-style lead playing.",
                               juce::dontSendNotification);
    gamakaHintLabel.setText("Mod wheel increases gamaka depth and speed while you play.",
                            juce::dontSendNotification);
    droneHintLabel.setText("Adds a Sa-Pa-Sa tanpura bed under the instrument.",
                           juce::dontSendNotification);
    keyboardHintLabel.setText("A W S E D F T G Y H U J K, or numpad 1-8. Click panel first.",
                              juce::dontSendNotification);
    outputLevelHintLabel.setText("Final gain after the synth voice.",
                                 juce::dontSendNotification);
    shrutiStripLabel.setText("TUNING WORLDS", juce::dontSendNotification);

    for (auto* label : { &instrumentSectionLabel,
                         &tuningSectionLabel,
                         &expressionSectionLabel,
                         &outputSectionLabel,
                         &keyboardSectionLabel,
                         &instrumentLabel,
                         &ragaLabel,
                         &tuningLabel,
                         &baseFrequencyLabel,
                         &glideTimeLabel,
                         &gamakaDepthLabel,
                         &gamakaRateLabel,
                         &droneLevelLabel,
                         &dronePatternLabel,
                         &droneMotionLabel,
                         &droneBrightnessLabel,
                         &outputLevelLabel,
                         &shrutiStripLabel })
    {
        label->setJustificationType(juce::Justification::centredLeft);
        label->setColour(juce::Label::textColourId, juce::Colour(0xfff8fdff));
        addAndMakeVisible(label);
    }

    for (auto* label : { &baseFrequencyHintLabel,
                         &glideTimeHintLabel,
                         &gamakaHintLabel,
                         &droneHintLabel,
                         &keyboardHintLabel,
                         &outputLevelHintLabel })
    {
        label->setJustificationType(juce::Justification::centredLeft);
        label->setColour(juce::Label::textColourId, juce::Colour(0xbfe9fbff));
        addAndMakeVisible(label);
    }

    instrumentSectionLabel.setFont(juce::FontOptions(17.0f, juce::Font::bold));
    tuningSectionLabel.setFont(juce::FontOptions(17.0f, juce::Font::bold));
    expressionSectionLabel.setFont(juce::FontOptions(17.0f, juce::Font::bold));
    outputSectionLabel.setFont(juce::FontOptions(17.0f, juce::Font::bold));
    keyboardSectionLabel.setFont(juce::FontOptions(17.0f, juce::Font::bold));
    shrutiStripLabel.setFont(juce::FontOptions(12.0f, juce::Font::bold));

    instrumentSelector.addItem("Sitar", 1);
    instrumentSelector.addItem("Bansuri", 2);
    instrumentSelector.addItem("Tanpura", 3);
    instrumentSelector.addItem("Santoor", 4);
    instrumentSelector.addItem("Shehnai", 5);
    instrumentSelector.addItem("Sarod", 6);
    instrumentSelector.setTextWhenNothingSelected("Choose sound");
    styleComboBox(instrumentSelector);
    addAndMakeVisible(instrumentSelector);

    monoLegatoButton.setButtonText("Mono legato: On");
    monoLegatoButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xfff8fdff));
    monoLegatoButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xff72f7ff));
    monoLegatoButton.setColour(juce::ToggleButton::tickDisabledColourId, juce::Colour(0x66ffffff));
    monoLegatoButton.onClick = [this] { updateToggleText(); };
    addAndMakeVisible(monoLegatoButton);

    pcKeyboardButton.setButtonText("PC keyboard: Off");
    pcKeyboardButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xfff8fdff));
    pcKeyboardButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xff72f7ff));
    pcKeyboardButton.setColour(juce::ToggleButton::tickDisabledColourId, juce::Colour(0x66ffffff));
    pcKeyboardButton.onClick = [this]
    {
        grabKeyboardFocus();
        updateToggleText();
    };
    addAndMakeVisible(pcKeyboardButton);

    ragaSelector.addItem("Chromatic", 1);
    ragaSelector.addItem("Bhairav", 2);
    ragaSelector.addItem("Bhairavi", 3);
    ragaSelector.addItem("Todi", 4);
    ragaSelector.addItem("Kalyani / Yaman", 5);
    ragaSelector.addItem("Darbari", 6);
    ragaSelector.setTextWhenNothingSelected("Choose raga");
    styleComboBox(ragaSelector);
    addAndMakeVisible(ragaSelector);

    tuningSelector.addItem("22 Shruti", 1);
    tuningSelector.addItem("5-Limit Just Intonation", 2);
    tuningSelector.addItem("4-TET", 3);
    tuningSelector.addItem("12-TET", 4);
    tuningSelector.addItem("19-TET", 5);
    tuningSelector.addItem("24-TET", 6);
    tuningSelector.addItem("Pythagorean", 7);
    tuningSelector.setTextWhenNothingSelected("Select tuning system");
    styleComboBox(tuningSelector);
    tuningSelector.onChange = [this] { repaint(); };
    addAndMakeVisible(tuningSelector);

    baseFrequencySlider.setName("Sa / C4 Reference");
    baseFrequencySlider.setSliderStyle(juce::Slider::LinearHorizontal);
    baseFrequencySlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 110, 28);
    baseFrequencySlider.setTextValueSuffix(" Hz");
    styleSlider(baseFrequencySlider);
    addAndMakeVisible(baseFrequencySlider);

    glideTimeSlider.setName("Glide Time");
    glideTimeSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    glideTimeSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 90, 28);
    glideTimeSlider.setTextValueSuffix(" ms");
    styleSlider(glideTimeSlider);
    addAndMakeVisible(glideTimeSlider);

    gamakaDepthSlider.setName("Gamaka Depth");
    gamakaDepthSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    gamakaDepthSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 82, 28);
    gamakaDepthSlider.setTextValueSuffix(" cents");
    styleSlider(gamakaDepthSlider);
    addAndMakeVisible(gamakaDepthSlider);

    gamakaRateSlider.setName("Gamaka Rate");
    gamakaRateSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    gamakaRateSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 82, 28);
    gamakaRateSlider.setTextValueSuffix(" Hz");
    styleSlider(gamakaRateSlider);
    addAndMakeVisible(gamakaRateSlider);

    tanpuraDroneButton.setButtonText("Tanpura drone: Off");
    tanpuraDroneButton.setColour(juce::ToggleButton::textColourId, juce::Colour(0xfff8fdff));
    tanpuraDroneButton.setColour(juce::ToggleButton::tickColourId, juce::Colour(0xff72f7ff));
    tanpuraDroneButton.setColour(juce::ToggleButton::tickDisabledColourId, juce::Colour(0x66ffffff));
    tanpuraDroneButton.onClick = [this] { updateToggleText(); };
    addAndMakeVisible(tanpuraDroneButton);

    dronePatternSelector.addItem("Sa Pa Sa", 1);
    dronePatternSelector.addItem("Sa Ma Sa", 2);
    dronePatternSelector.addItem("Sa Ni Sa", 3);
    dronePatternSelector.addItem("Sa Pa Ni", 4);
    dronePatternSelector.setTextWhenNothingSelected("Choose drone");
    styleComboBox(dronePatternSelector);
    addAndMakeVisible(dronePatternSelector);

    droneLevelSlider.setName("Drone Level");
    droneLevelSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    droneLevelSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 28);
    droneLevelSlider.setTextValueSuffix(" gain");
    styleSlider(droneLevelSlider);
    addAndMakeVisible(droneLevelSlider);

    droneMotionSlider.setName("Drone Motion");
    droneMotionSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    droneMotionSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 72, 28);
    styleSlider(droneMotionSlider);
    addAndMakeVisible(droneMotionSlider);

    droneBrightnessSlider.setName("Drone Brightness");
    droneBrightnessSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    droneBrightnessSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 72, 28);
    styleSlider(droneBrightnessSlider);
    addAndMakeVisible(droneBrightnessSlider);

    outputLevelSlider.setName("Master Output");
    outputLevelSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    outputLevelSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 28);
    outputLevelSlider.setTextValueSuffix(" gain");
    styleSlider(outputLevelSlider);
    addAndMakeVisible(outputLevelSlider);

    auto& state = audioProcessor.getValueTreeState();
    instrumentAttachment = std::make_unique<ComboAttachment>(state, "instrument", instrumentSelector);
    ragaAttachment = std::make_unique<ComboAttachment>(state, "raga", ragaSelector);
    tuningAttachment = std::make_unique<ComboAttachment>(state, "tuning", tuningSelector);
    dronePatternAttachment = std::make_unique<ComboAttachment>(state, "dronePattern", dronePatternSelector);
    monoLegatoAttachment = std::make_unique<ButtonAttachment>(state, "monoLegato", monoLegatoButton);
    tanpuraDroneAttachment = std::make_unique<ButtonAttachment>(state, "tanpuraDrone", tanpuraDroneButton);
    pcKeyboardAttachment = std::make_unique<ButtonAttachment>(state, "pcKeyboard", pcKeyboardButton);
    baseFrequencyAttachment = std::make_unique<SliderAttachment>(state, "baseFrequency", baseFrequencySlider);
    glideTimeAttachment = std::make_unique<SliderAttachment>(state, "glideTime", glideTimeSlider);
    gamakaDepthAttachment = std::make_unique<SliderAttachment>(state, "gamakaDepth", gamakaDepthSlider);
    gamakaRateAttachment = std::make_unique<SliderAttachment>(state, "gamakaRate", gamakaRateSlider);
    droneLevelAttachment = std::make_unique<SliderAttachment>(state, "droneLevel", droneLevelSlider);
    droneMotionAttachment = std::make_unique<SliderAttachment>(state, "droneMotion", droneMotionSlider);
    droneBrightnessAttachment = std::make_unique<SliderAttachment>(state, "droneBrightness", droneBrightnessSlider);
    outputLevelAttachment = std::make_unique<SliderAttachment>(state, "outputLevel", outputLevelSlider);

    updateToggleText();
    startTimerHz(10);
}

void IndianShrutiPluginAudioProcessorEditor::paint(juce::Graphics& graphics)
{
    auto bounds = getLocalBounds().toFloat();

    juce::ColourGradient background(juce::Colour(0xff06111f), 0.0f, 0.0f,
                                    juce::Colour(0xff251148), bounds.getRight(), bounds.getBottom(), false);
    background.addColour(0.32, juce::Colour(0xff0b4660));
    background.addColour(0.67, juce::Colour(0xff142a6d));
    graphics.setGradientFill(background);
    graphics.fillRect(bounds);

    graphics.setColour(juce::Colour(0x3a72f7ff));
    graphics.fillEllipse(-140.0f, 42.0f, 360.0f, 240.0f);
    graphics.setColour(juce::Colour(0x32fff0a6));
    graphics.fillEllipse(bounds.getRight() - 260.0f, -80.0f, 360.0f, 260.0f);
    graphics.setColour(juce::Colour(0x2dff6ad5));
    graphics.fillEllipse(bounds.getRight() - 320.0f, bounds.getBottom() - 230.0f, 420.0f, 280.0f);

    auto headerBounds = getLocalBounds().removeFromTop(112).reduced(20, 14).toFloat();
    juce::ColourGradient headerGradient(juce::Colour(0x72ffffff),
                                        headerBounds.getX(), headerBounds.getY(),
                                        juce::Colour(0x1dffffff),
                                        headerBounds.getRight(), headerBounds.getBottom(),
                                        false);
    graphics.setGradientFill(headerGradient);
    graphics.fillRoundedRectangle(headerBounds, 22.0f);
    graphics.setColour(juce::Colour(0x88ffffff));
    graphics.drawRoundedRectangle(headerBounds.reduced(0.5f), 22.0f, 1.4f);

    auto content = getLocalBounds().reduced(24).withTrimmedTop(112).toFloat();
    auto leftPanel = content.removeFromLeft(216.0f);
    content.removeFromLeft(18.0f);
    auto middlePanel = content.removeFromLeft(216.0f);
    content.removeFromLeft(18.0f);
    auto expressionPanel = content.removeFromLeft(216.0f);
    content.removeFromLeft(18.0f);
    auto rightPanel = content;

    fillLiquidGlassPanel(graphics, leftPanel);
    fillLiquidGlassPanel(graphics, middlePanel);
    fillLiquidGlassPanel(graphics, expressionPanel);
    fillLiquidGlassPanel(graphics, rightPanel);

    auto strip = middlePanel.reduced(20.0f);
    strip.removeFromTop(230.0f);
    strip = strip.removeFromTop(74.0f);
    graphics.setColour(juce::Colour(0x33ffffff));
    graphics.fillRoundedRectangle(strip, 12.0f);
    graphics.setColour(juce::Colour(0x66ffffff));
    graphics.drawRoundedRectangle(strip, 12.0f, 1.0f);

    static const juce::StringArray tuningAbbreviations { "22S", "5-L", "4T", "12T", "19T", "24T", "PY" };
    const auto selectedTuning = juce::jlimit(0, 6, tuningSelector.getSelectedItemIndex());
    auto tuningArea = strip.reduced(10.0f, 9.0f);
    const auto cellWidth = (tuningArea.getWidth() - 9.0f) / 4.0f;
    const auto cellHeight = (tuningArea.getHeight() - 5.0f) / 2.0f;

    graphics.setFont(juce::FontOptions(10.5f, juce::Font::bold));
    for (int index = 0; index < tuningAbbreviations.size(); ++index)
    {
        const auto column = index % 4;
        const auto row = index / 4;
        auto cell = juce::Rectangle<float>(tuningArea.getX() + column * (cellWidth + 3.0f),
                                           tuningArea.getY() + row * (cellHeight + 5.0f),
                                           cellWidth,
                                           cellHeight);
        const auto isSelected = index == selectedTuning;

        graphics.setColour(isSelected ? juce::Colour(0xdffff0a6) : juce::Colour(0x28ffffff));
        graphics.fillRoundedRectangle(cell, 7.0f);
        graphics.setColour(isSelected ? juce::Colour(0xff10243a) : juce::Colour(0xdff8fdff));
        graphics.drawText(tuningAbbreviations[index], cell, juce::Justification::centred, false);
    }
}

void IndianShrutiPluginAudioProcessorEditor::resized()
{
    auto header = getLocalBounds().removeFromTop(112).reduced(28, 18);
    titleLabel.setBounds(header.removeFromTop(42));
    subtitleLabel.setBounds(header.removeFromTop(28));

    auto content = getLocalBounds().reduced(24).withTrimmedTop(112);
    auto instrumentPanel = content.removeFromLeft(216).reduced(20);
    content.removeFromLeft(18);
    auto tuningPanel = content.removeFromLeft(216).reduced(20);
    content.removeFromLeft(18);
    auto expressionPanel = content.removeFromLeft(216).reduced(20);
    content.removeFromLeft(18);
    auto outputPanel = content.reduced(20);

    instrumentSectionLabel.setBounds(instrumentPanel.removeFromTop(30));
    instrumentPanel.removeFromTop(16);
    instrumentLabel.setBounds(instrumentPanel.removeFromTop(22));
    instrumentSelector.setBounds(instrumentPanel.removeFromTop(36));
    instrumentPanel.removeFromTop(18);
    monoLegatoButton.setBounds(instrumentPanel.removeFromTop(30));
    instrumentPanel.removeFromTop(24);
    keyboardSectionLabel.setBounds(instrumentPanel.removeFromTop(30));
    instrumentPanel.removeFromTop(10);
    pcKeyboardButton.setBounds(instrumentPanel.removeFromTop(30));
    keyboardHintLabel.setBounds(instrumentPanel.removeFromTop(72));

    tuningSectionLabel.setBounds(tuningPanel.removeFromTop(30));
    tuningPanel.removeFromTop(16);
    ragaLabel.setBounds(tuningPanel.removeFromTop(22));
    ragaSelector.setBounds(tuningPanel.removeFromTop(36));
    tuningPanel.removeFromTop(14);
    tuningLabel.setBounds(tuningPanel.removeFromTop(22));
    tuningSelector.setBounds(tuningPanel.removeFromTop(36));

    tuningPanel.removeFromTop(22);
    shrutiStripLabel.setBounds(tuningPanel.removeFromTop(24));

    expressionSectionLabel.setBounds(expressionPanel.removeFromTop(30));
    expressionPanel.removeFromTop(16);
    glideTimeLabel.setBounds(expressionPanel.removeFromTop(24));
    glideTimeSlider.setBounds(expressionPanel.removeFromTop(38));
    glideTimeHintLabel.setBounds(expressionPanel.removeFromTop(44));
    expressionPanel.removeFromTop(12);
    gamakaDepthLabel.setBounds(expressionPanel.removeFromTop(24));
    gamakaDepthSlider.setBounds(expressionPanel.removeFromTop(38));
    expressionPanel.removeFromTop(12);
    gamakaRateLabel.setBounds(expressionPanel.removeFromTop(24));
    gamakaRateSlider.setBounds(expressionPanel.removeFromTop(38));
    gamakaHintLabel.setBounds(expressionPanel.removeFromTop(48));

    outputSectionLabel.setBounds(outputPanel.removeFromTop(30));
    outputPanel.removeFromTop(16);
    tanpuraDroneButton.setBounds(outputPanel.removeFromTop(30));
    droneHintLabel.setBounds(outputPanel.removeFromTop(36));
    outputPanel.removeFromTop(8);
    dronePatternLabel.setBounds(outputPanel.removeFromTop(22));
    dronePatternSelector.setBounds(outputPanel.removeFromTop(34));
    outputPanel.removeFromTop(8);
    droneLevelLabel.setBounds(outputPanel.removeFromTop(24));
    droneLevelSlider.setBounds(outputPanel.removeFromTop(38));
    outputPanel.removeFromTop(8);
    droneMotionLabel.setBounds(outputPanel.removeFromTop(24));
    droneMotionSlider.setBounds(outputPanel.removeFromTop(38));
    outputPanel.removeFromTop(8);
    droneBrightnessLabel.setBounds(outputPanel.removeFromTop(24));
    droneBrightnessSlider.setBounds(outputPanel.removeFromTop(38));
    outputPanel.removeFromTop(10);
    baseFrequencyLabel.setBounds(outputPanel.removeFromTop(24));
    baseFrequencySlider.setBounds(outputPanel.removeFromTop(38));
    baseFrequencyHintLabel.setBounds(outputPanel.removeFromTop(34));
    outputPanel.removeFromTop(8);
    outputLevelLabel.setBounds(outputPanel.removeFromTop(24));
    outputLevelSlider.setBounds(outputPanel.removeFromTop(38));
    outputLevelHintLabel.setBounds(outputPanel.removeFromTop(26));
}

bool IndianShrutiPluginAudioProcessorEditor::keyPressed(const juce::KeyPress& key)
{
    if (! isPcKeyboardEnabled())
        return false;

    const auto midiNote = midiNoteForKeyPress(key);
    if (midiNote < 0 || midiNote >= static_cast<int>(activeComputerNotes.size()))
        return false;

    if (! activeComputerNotes[static_cast<size_t>(midiNote)])
    {
        activeComputerNotes[static_cast<size_t>(midiNote)] = true;
        audioProcessor.enqueueKeyboardNoteOn(midiNote, 0.82f);
    }

    return true;
}

bool IndianShrutiPluginAudioProcessorEditor::keyStateChanged(bool)
{
    releaseInactiveComputerKeys();
    return isPcKeyboardEnabled();
}

void IndianShrutiPluginAudioProcessorEditor::mouseDown(const juce::MouseEvent&)
{
    grabKeyboardFocus();
}

void IndianShrutiPluginAudioProcessorEditor::timerCallback()
{
    updateToggleText();
    releaseInactiveComputerKeys();
}

void IndianShrutiPluginAudioProcessorEditor::updateToggleText()
{
    monoLegatoButton.setButtonText(monoLegatoButton.getToggleState() ? "Mono legato: On" : "Mono legato: Off");
    tanpuraDroneButton.setButtonText(tanpuraDroneButton.getToggleState() ? "Tanpura drone: On" : "Tanpura drone: Off");
    pcKeyboardButton.setButtonText(pcKeyboardButton.getToggleState() ? "PC keyboard: On" : "PC keyboard: Off");
}

bool IndianShrutiPluginAudioProcessorEditor::isPcKeyboardEnabled() const
{
    return audioProcessor.getValueTreeState().getRawParameterValue("pcKeyboard")->load() > 0.5f;
}

int IndianShrutiPluginAudioProcessorEditor::midiNoteForKeyPress(const juce::KeyPress& key) const
{
    const auto character = static_cast<char>(std::tolower(key.getTextCharacter()));

    switch (character)
    {
        case 'a': return 60;
        case 'w': return 61;
        case 's': return 62;
        case 'e': return 63;
        case 'd': return 64;
        case 'f': return 65;
        case 't': return 66;
        case 'g': return 67;
        case 'y': return 68;
        case 'h': return 69;
        case 'u': return 70;
        case 'j': return 71;
        case 'k': return 72;
        default: break;
    }

    return midiNoteForKeyCode(key.getKeyCode());
}

int IndianShrutiPluginAudioProcessorEditor::midiNoteForKeyCode(int keyCode) const
{
    if (keyCode == juce::KeyPress::numberPad1) return 60;
    if (keyCode == juce::KeyPress::numberPad2) return 62;
    if (keyCode == juce::KeyPress::numberPad3) return 64;
    if (keyCode == juce::KeyPress::numberPad4) return 65;
    if (keyCode == juce::KeyPress::numberPad5) return 67;
    if (keyCode == juce::KeyPress::numberPad6) return 69;
    if (keyCode == juce::KeyPress::numberPad7) return 71;
    if (keyCode == juce::KeyPress::numberPad8) return 72;

    return -1;
}

void IndianShrutiPluginAudioProcessorEditor::releaseInactiveComputerKeys()
{
    for (int midiNote = 0; midiNote < static_cast<int>(activeComputerNotes.size()); ++midiNote)
    {
        if (! activeComputerNotes[static_cast<size_t>(midiNote)])
            continue;

        const auto keyStillDown =
            juce::KeyPress::isKeyCurrentlyDown('a' + 0) && midiNote == 60
            || juce::KeyPress::isKeyCurrentlyDown('w') && midiNote == 61
            || juce::KeyPress::isKeyCurrentlyDown('s') && midiNote == 62
            || juce::KeyPress::isKeyCurrentlyDown('e') && midiNote == 63
            || juce::KeyPress::isKeyCurrentlyDown('d') && midiNote == 64
            || juce::KeyPress::isKeyCurrentlyDown('f') && midiNote == 65
            || juce::KeyPress::isKeyCurrentlyDown('t') && midiNote == 66
            || juce::KeyPress::isKeyCurrentlyDown('g') && midiNote == 67
            || juce::KeyPress::isKeyCurrentlyDown('y') && midiNote == 68
            || juce::KeyPress::isKeyCurrentlyDown('h') && midiNote == 69
            || juce::KeyPress::isKeyCurrentlyDown('u') && midiNote == 70
            || juce::KeyPress::isKeyCurrentlyDown('j') && midiNote == 71
            || juce::KeyPress::isKeyCurrentlyDown('k') && midiNote == 72
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad1) && midiNote == 60
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad2) && midiNote == 62
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad3) && midiNote == 64
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad4) && midiNote == 65
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad5) && midiNote == 67
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad6) && midiNote == 69
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad7) && midiNote == 71
            || juce::KeyPress::isKeyCurrentlyDown(juce::KeyPress::numberPad8) && midiNote == 72;

        if (! keyStillDown || ! isPcKeyboardEnabled())
        {
            activeComputerNotes[static_cast<size_t>(midiNote)] = false;
            audioProcessor.enqueueKeyboardNoteOff(midiNote);
        }
    }
}
