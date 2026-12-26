cmake_minimum_required(VERSION 3.22)
project(Maketeo VERSION 2.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
option(MK_LTO "Link-time optimisation (CI default ON; switch OFF for fast local iteration)" ON)

include(FetchContent)
FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.8
    GIT_SHALLOW ON)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(Maketeo
    COMPANY_NAME "Evric Hunter"
    BUNDLE_ID com.evrichunter.maketeo
    PLUGIN_MANUFACTURER_CODE EvHu
    PLUGIN_CODE MkTo
    FORMATS VST3 Standalone
    PRODUCT_NAME "MAKETEO By @EVRICHUNTER"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    VST3_CATEGORIES Fx
    COPY_PLUGIN_AFTER_BUILD FALSE)

if(MSVC)
    add_compile_options(/utf-8) # interface texts are UTF-8 literals
endif()

juce_add_binary_data(MaketeoAssets SOURCES
    Assets/Fonts/ChakraPetch-SemiBold.ttf
    Assets/Fonts/ChakraPetch-BoldItalic.ttf
    Assets/Fonts/BarlowCondensed-Medium.ttf
    Assets/Fonts/BarlowCondensed-SemiBold.ttf)

target_sources(Maketeo PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp)

target_include_directories(Maketeo PRIVATE Source)

target_compile_definitions(Maketeo PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    JUCE_DISPLAY_SPLASH_SCREEN=0)

target_link_libraries(Maketeo
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
        MaketeoAssets
    PUBLIC
        juce::juce_recommended_config_flags)
if(MK_LTO)
    target_link_libraries(Maketeo PUBLIC juce::juce_recommended_lto_flags)
endif()

# Headless DSP validation (no JUCE):  cmake --build build --target mk_dsp_test && ctest --test-dir build -j4
add_executable(mk_dsp_test Tests/dsp_test.cpp)
target_include_directories(mk_dsp_test PRIVATE Source)
if(NOT MSVC)
    target_compile_options(mk_dsp_test PRIVATE -O2)
endif()
enable_testing()
foreach(section params modules tune dynamics tone fx routing blocks clicks stress)
    add_test(NAME dsp_${section} COMMAND mk_dsp_test ${section})
endforeach()

# Plugin-level validation and UI snapshots: state, presets, calibration, buffer sizes. Needs a display (xvfb-run on Linux).
option(MK_PLUGIN_TEST "Build the plugin-level test" OFF)
if(MK_PLUGIN_TEST)
    juce_add_console_app(mk_plugin_test)
    target_sources(mk_plugin_test PRIVATE Tests/plugin_test.cpp Source/PluginProcessor.cpp Source/PluginEditor.cpp)
    target_include_directories(mk_plugin_test PRIVATE Source)
    target_compile_definitions(mk_plugin_test PRIVATE JUCE_WEB_BROWSER=0 JUCE_USE_CURL=0 JucePlugin_Name="MAKETEO" JucePlugin_VersionString="${PROJECT_VERSION}")
    target_link_libraries(mk_plugin_test PRIVATE juce::juce_audio_utils juce::juce_dsp MaketeoAssets juce::juce_recommended_config_flags)
endif()
