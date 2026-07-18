cmake_minimum_required(VERSION 3.22)
project(AGCOil VERSION 0.1.0)

include(FetchContent)
FetchContent_Declare(JUCE
  GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
  GIT_TAG 8.0.4)
FetchContent_MakeAvailable(JUCE)

FetchContent_Declare(clap-juce-extensions
  GIT_REPOSITORY https://github.com/free-audio/clap-juce-extensions.git
  GIT_TAG main)
FetchContent_MakeAvailable(clap-juce-extensions)

juce_add_plugin(AGCOil
    COMPANY_NAME "Le Seuil Studio"
    PLUGIN_MANUFACTURER_CODE Lssa   # 4 chars, first uppercase
    PLUGIN_CODE Mypl                # 4 chars, unique per plugin
    FORMATS VST3 AU Standalone
    PRODUCT_NAME "AGCOil"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE)   # auto-installs to your plugin folder

clap_juce_extensions_plugin(TARGET AGCOil
    CLAP_ID "com.leseuilstudio.agcoil"
    CLAP_FEATURES audio-effect utility
    CLAP_MANUAL_URL "https://leseuilstudio.com"
    CLAP_SUPPORT_URL "https://leseuilstudio.com")

juce_add_binary_data(AGCOilData SOURCES
    Source/Assets/knob.svg)

target_sources(AGCOil PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
    Source/KnobLookAndFeel.cpp
    Source/LevelMeter.cpp)

target_compile_definitions(AGCOil PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0)

target_link_libraries(AGCOil
  PRIVATE juce::juce_audio_utils juce::juce_dsp AGCOilData
  PUBLIC  juce::juce_recommended_config_flags
          juce::juce_recommended_warning_flags)
