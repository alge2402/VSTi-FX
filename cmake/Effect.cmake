function(vstifx_effect name code category)
    set(target "VSTiFX${name}")
    set(product "VSTi-FX ${name}")
    string(TOLOWER "${name}" slug)
    juce_add_plugin(${target}
        COMPANY_NAME "VSTi-FX"
        BUNDLE_ID "org.vstifx.${slug}"
        PLUGIN_MANUFACTURER_CODE VfxS
        PLUGIN_CODE ${code}
        PRODUCT_NAME "${product}"
        FORMATS VST3
        VST3_CATEGORIES Fx ${category}
        COPY_PLUGIN_AFTER_BUILD FALSE
        ${ARGN})
    target_sources(${target} PRIVATE Processor.cpp)
    target_link_libraries(${target} PRIVATE vstifx_gui juce::juce_audio_processors)
    target_compile_definitions(${target} PUBLIC JUCE_VST3_CAN_REPLACE_VST2=0)
    set(bundle "${CMAKE_CURRENT_BINARY_DIR}/${target}_artefacts/$<CONFIG>/VST3/${product}.vst3")
    set_property(GLOBAL APPEND PROPERTY VSTIFX_BUNDLES "${bundle}")
    if(BUILD_TESTING)
        add_dependencies(vstifx_vst3_tests ${target}_VST3)
        set(schema "${PROJECT_SOURCE_DIR}/schemas/${slug}.parameters.json")
        add_test(NAME vstifx.${slug}.vst3 COMMAND vstifx_vst3_tests "${bundle}" "${schema}" --verify)
        set_tests_properties(vstifx.${slug}.vst3 PROPERTIES TIMEOUT 45)
        if(VSTIFX_VALIDATOR)
            add_test(NAME vstifx.${slug}.validator COMMAND "${VSTIFX_VALIDATOR}" "${bundle}")
        endif()
        if(VSTIFX_PLUGINVAL)
            add_test(NAME vstifx.${slug}.pluginval COMMAND "${VSTIFX_PLUGINVAL}" --strictness-level 5 --validate "${bundle}")
        endif()
    endif()
endfunction()

function(vstifx_dsp_test name)
    string(TOLOWER "${name}" slug)
    add_executable(vstifx_${slug}_tests "${PROJECT_SOURCE_DIR}/tests/${name}Tests.cpp")
    target_include_directories(vstifx_${slug}_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(vstifx_${slug}_tests PRIVATE vstifx_core)
    add_test(NAME vstifx.${slug}.dsp COMMAND vstifx_${slug}_tests)
endfunction()
