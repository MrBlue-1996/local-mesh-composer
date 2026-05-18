cmake_minimum_required(VERSION 3.22)
project(LocalMeshComposer VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Fetch JUCE framework
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.9
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(LocalMeshComposer
    COMPANY_NAME "ZachOS"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT TRUE
    NEEDS_MIDI_OUTPUT TRUE
    IS_MIDI_EFFECT TRUE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE Zach
    PLUGIN_CODE Lmcp
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "Local Mesh Composer"
)

target_sources(LocalMeshComposer
    PRIVATE
        src/PluginProcessor.cpp
        src/PluginEditor.cpp
        src/PatternAnalyzer.cpp
        src/MIDIGenerator.cpp
        src/LicenseManager.cpp
)

target_compile_definitions(LocalMeshComposer
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(LocalMeshComposer
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
