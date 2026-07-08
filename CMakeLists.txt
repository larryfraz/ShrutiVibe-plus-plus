cmake_minimum_required(VERSION 3.22)

project(ShrutiVibe VERSION 0.3.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(JUCE_DIR "C:/JUCE-master" CACHE PATH "Path to a JUCE checkout")

if (NOT EXISTS "${JUCE_DIR}/CMakeLists.txt")
    message(FATAL_ERROR "JUCE was not found at JUCE_DIR='${JUCE_DIR}'. Configure with -DJUCE_DIR=C:/path/to/JUCE")
endif()

add_subdirectory("${JUCE_DIR}" JUCE)

juce_add_plugin(IndianShrutiPlugin
    COMPANY_NAME "Larry Frazier Music"
    BUNDLE_ID com.larryfraziermusic.ShrutiVibe
    IS_SYNTH TRUE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD FALSE
    VST3_COPY_DIR "$ENV{LOCALAPPDATA}/Programs/Common/VST3"
    PLUGIN_MANUFACTURER_CODE LFM2
    PLUGIN_CODE SVPP
    FORMATS VST3 Standalone
    PRODUCT_NAME "ShrutiVibe++")

juce_generate_juce_header(IndianShrutiPlugin)

target_sources(IndianShrutiPlugin PRIVATE
    Source/IndianSynthSound.cpp
    Source/IndianSynthVoice.cpp
    Source/PluginEditor.cpp
    Source/PluginProcessor.cpp
    Source/ShrutiMapper.cpp
    Source/TuningSystem.cpp)

target_include_directories(IndianShrutiPlugin PRIVATE Source)

target_compile_definitions(IndianShrutiPlugin
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0)

target_link_libraries(IndianShrutiPlugin
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)
