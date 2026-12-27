juce_add_plugin(VSTiFXCompressor
    COMPANY_NAME "VSTi-FX"
    BUNDLE_ID org.vstifx.compressor
    PLUGIN_MANUFACTURER_CODE VfxS
    PLUGIN_CODE Vfcp
    PRODUCT_NAME "VSTi-FX Compressor"
    FORMATS VST3
    VST3_CATEGORIES Fx Dynamics
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(VSTiFXCompressor PRIVATE Processor.cpp)
target_link_libraries(VSTiFXCompressor PRIVATE vstifx_gui juce::juce_audio_processors)
target_compile_definitions(VSTiFXCompressor PUBLIC JUCE_VST3_CAN_REPLACE_VST2=0)
set(bundle "${CMAKE_CURRENT_BINARY_DIR}/VSTiFXCompressor_artefacts/$<CONFIG>/VST3/VSTi-FX Compressor.vst3")
set_property(GLOBAL APPEND PROPERTY VSTIFX_BUNDLES "${bundle}")

if(BUILD_TESTING)
    add_executable(vstifx_compressor_tests ../../tests/CompressorTests.cpp)
    target_include_directories(vstifx_compressor_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(vstifx_compressor_tests PRIVATE vstifx_core)
    add_test(NAME vstifx.compressor.dsp COMMAND vstifx_compressor_tests)
    add_dependencies(vstifx_vst3_tests VSTiFXCompressor_VST3)
    add_test(NAME vstifx.compressor.vst3 COMMAND vstifx_vst3_tests "${bundle}"
        "${PROJECT_SOURCE_DIR}/schemas/compressor.parameters.json" --verify)
    set_tests_properties(vstifx.compressor.vst3 PROPERTIES TIMEOUT 45)
    if(VSTIFX_VALIDATOR)
        add_test(NAME vstifx.compressor.validator COMMAND "${VSTIFX_VALIDATOR}" "${bundle}")
    endif()
    if(VSTIFX_PLUGINVAL)
        add_test(NAME vstifx.compressor.pluginval COMMAND "${VSTIFX_PLUGINVAL}" --strictness-level 5 --validate "${bundle}")
    endif()
endif()
