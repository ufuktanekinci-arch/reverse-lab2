cmake_minimum_required(VERSION 3.22)

project(ReverseLab VERSION 1.0.0)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.10
)

FetchContent_MakeAvailable(JUCE)

juce_add_plugin(ReverseLab
    COMPANY_NAME "ELYESA"
    PLUGIN_MANUFACTURER_CODE Elys
    PLUGIN_CODE RvLb
    FORMATS VST3
    PRODUCT_NAME "ReverseLab"
    VST3_CATEGORIES Fx
)

juce_generate_juce_header(ReverseLab)

target_sources(ReverseLab PRIVATE
    PluginProcessor.cpp
    PluginEditor.cpp
)

target_link_libraries(ReverseLab PRIVATE
    juce::juce_audio_utils
)

target_compile_definitions(ReverseLab PRIVATE
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)
