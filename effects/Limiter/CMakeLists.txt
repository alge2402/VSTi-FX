juce_add_plugin(VSTiFXLimiter
    COMPANY_NAME "VSTi-FX"
    BUNDLE_ID org.vstifx.limiter
    PLUGIN_MANUFACTURER_CODE VfxS
    PLUGIN_CODE Vflm
    PRODUCT_NAME "VSTi-FX Limiter"
    FORMATS VST3
    VST3_CATEGORIES Fx Dynamics
    COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(VSTiFXLimiter PRIVATE Processor.cpp)
target_link_libraries(VSTiFXLimiter PRIVATE vstifx_gui juce::juce_audio_processors)
target_compile_definitions(VSTiFXLimiter PUBLIC JUCE_VST3_CAN_REPLACE_VST2=0)
set(bundle "${CMAKE_CURRENT_BINARY_DIR}/VSTiFXLimiter_artefacts/$<CONFIG>/VST3/VSTi-FX Limiter.vst3")
set_property(GLOBAL APPEND PROPERTY VSTIFX_BUNDLES "${bundle}")

if(BUILD_TESTING)
    add_executable(vstifx_limiter_tests ../../tests/LimiterTests.cpp)
    target_include_directories(vstifx_limiter_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(vstifx_limiter_tests PRIVATE vstifx_core)
    add_test(NAME vstifx.limiter.dsp COMMAND vstifx_limiter_tests)

    add_dependencies(vstifx_vst3_tests VSTiFXLimiter_VST3)
    add_test(NAME vstifx.limiter.vst3 COMMAND vstifx_vst3_tests "${bundle}"
        "${PROJECT_SOURCE_DIR}/schemas/limiter.parameters.json" --verify)
    set_tests_properties(vstifx.limiter.vst3 PROPERTIES TIMEOUT 45)
    if(VSTIFX_VALIDATOR)
        add_test(NAME vstifx.limiter.validator COMMAND "${VSTIFX_VALIDATOR}" "${bundle}")
    endif()
    if(VSTIFX_PLUGINVAL)
        add_test(NAME vstifx.limiter.pluginval COMMAND "${VSTIFX_PLUGINVAL}" --strictness-level 5 --validate "${bundle}")
    endif()
endif()
