juce_add_plugin(VSTiFXEqualizer
    COMPANY_NAME "VSTi-FX"
    BUNDLE_ID org.vstifx.equalizer
    PLUGIN_MANUFACTURER_CODE VfxS
    PLUGIN_CODE Vfeq
    PRODUCT_NAME "VSTi-FX Equalizer"
    FORMATS VST3
    VST3_CATEGORIES Fx EQ
    COPY_PLUGIN_AFTER_BUILD FALSE
    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE)

target_sources(VSTiFXEqualizer PRIVATE Processor.cpp Editor.cpp)
target_link_libraries(VSTiFXEqualizer PRIVATE vstifx_gui juce::juce_audio_processors juce::juce_dsp)
target_compile_definitions(VSTiFXEqualizer PUBLIC JUCE_VST3_CAN_REPLACE_VST2=0)
set(bundle "${CMAKE_CURRENT_BINARY_DIR}/VSTiFXEqualizer_artefacts/$<CONFIG>/VST3/VSTi-FX Equalizer.vst3")
set_property(GLOBAL APPEND PROPERTY VSTIFX_BUNDLES "${bundle}")

if(BUILD_TESTING)
    add_executable(vstifx_equalizer_tests ../../tests/EqualizerTests.cpp)
    target_include_directories(vstifx_equalizer_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(vstifx_equalizer_tests PRIVATE vstifx_core)
    add_test(NAME vstifx.equalizer.dsp COMMAND vstifx_equalizer_tests)

    add_executable(vstifx_vst3_tests ../../tests/Vst3Host.cpp)
    target_include_directories(vstifx_vst3_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(vstifx_vst3_tests PRIVATE vstifx_gui juce::juce_audio_processors)
    target_compile_definitions(vstifx_vst3_tests PRIVATE JUCE_PLUGINHOST_VST3=1)
    if(WIN32)
        target_link_libraries(vstifx_vst3_tests PRIVATE psapi)
    endif()
    add_dependencies(vstifx_vst3_tests VSTiFXEqualizer_VST3)
    add_test(NAME vstifx.equalizer.vst3 COMMAND vstifx_vst3_tests "${bundle}"
        "${PROJECT_SOURCE_DIR}/schemas/equalizer.parameters.json" --verify)
    set_tests_properties(vstifx.equalizer.vst3 PROPERTIES TIMEOUT 45)

    if(VSTIFX_VALIDATOR)
        add_test(NAME vstifx.equalizer.validator COMMAND "${VSTIFX_VALIDATOR}" "${bundle}")
    endif()
    if(VSTIFX_PLUGINVAL)
        add_test(NAME vstifx.equalizer.pluginval COMMAND "${VSTIFX_PLUGINVAL}" --strictness-level 5 --validate "${bundle}")
    endif()
endif()
