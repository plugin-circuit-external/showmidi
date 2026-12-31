# ShowMIDI as a WCLAP, see circuit-forge/cmake/circuit-forge.cmake for the two configurations. It needs no submodules.
cmake_minimum_required(VERSION 3.25)
project(showmidi-wclap VERSION 1.0.4 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CIRCUIT_FORGE "${CMAKE_CURRENT_LIST_DIR}/../../circuit-forge" CACHE PATH "circuit-forge checkout")

set(CIRCUIT_FORGE_JUCE_DEFINITIONS
    JucePlugin_Name="ShowMIDI" JucePlugin_Desc="ShowMIDI" JucePlugin_Manufacturer="Uwyn"
    JucePlugin_VersionString="${PROJECT_VERSION}" JucePlugin_IsSynth=0 JucePlugin_WantsMidiInput=1
    JucePlugin_ProducesMidiOutput=1 JucePlugin_IsMidiEffect=1 JucePlugin_EditorRequiresKeyboardFocus=1)
include("${CIRCUIT_FORGE}/cmake/circuit-forge-juce.cmake")

set(ROOT "${CMAKE_CURRENT_LIST_DIR}/..")
set(SRC "${ROOT}/Source")
set(BUNDLE "${CMAKE_BINARY_DIR}/showmidi.wclap")

add_library(showmidi_processor OBJECT
    "${SRC}/PluginProcessor.cpp" "${SRC}/PluginSettings.cpp" "${SRC}/PropertiesSettings.cpp" "${SRC}/Theme.cpp")
target_include_directories(showmidi_processor PUBLIC "${CMAKE_CURRENT_LIST_DIR}" "${CMAKE_CURRENT_LIST_DIR}/shim"
    "${CMAKE_CURRENT_BINARY_DIR}/generated" "${SRC}")
target_compile_options(showmidi_processor PRIVATE -w)
target_link_libraries(showmidi_processor PUBLIC circuit_forge_juce)

if(CIRCUIT_FORGE_VARIANT STREQUAL "editor")
    # The original's BinaryData without the icons of the application
    file(GLOB ICONS CONFIGURE_DEPENDS "${ROOT}/Assets/*.svg")
    file(GLOB FONTS CONFIGURE_DEPENDS "${ROOT}/Fonts/*.ttf")
    circuit_forge_binary_data(RESOURCES BinaryData ${ICONS} ${FONTS})
    target_sources(showmidi_processor PRIVATE ${RESOURCES})
    target_compile_definitions(showmidi_processor PUBLIC SHOWMIDI_EDITOR=1)

    add_executable(showmidi_editor editor.cpp "${SRC}/AboutComponent.cpp" "${SRC}/DeviceListener.cpp"
        "${SRC}/MainLayoutComponent.cpp" "${SRC}/MidiDeviceComponent.cpp" "${SRC}/MidiDevicesListener.cpp"
        "${SRC}/PaintedButton.cpp" "${SRC}/PluginEditor.cpp" "${SRC}/PopupColourSelector.cpp" "${SRC}/PortListComponent.cpp"
        "${SRC}/SettingsComponent.cpp" "${SRC}/SidebarComponent.cpp" "${SRC}/UwynLookAndFeel.cpp")
    target_compile_options(showmidi_editor PRIVATE -w)
    target_link_libraries(showmidi_editor PRIVATE showmidi_processor)
    circuit_forge_editor(showmidi_editor BUNDLE "${BUNDLE}" PAGE "${CMAKE_CURRENT_LIST_DIR}/index.html")
else()
    target_compile_definitions(showmidi_processor PUBLIC SHOWMIDI_HEADLESS=1)
    # module.cpp makes the processor, one that keeps the MIDI for the page
    set_source_files_properties("${SRC}/PluginProcessor.cpp" PROPERTIES COMPILE_DEFINITIONS createPluginFilter=createOriginalPluginFilter)
    add_executable(showmidi_module module.cpp "${CIRCUIT_FORGE}/modules/wclap_juce/plugin.cpp")
    target_link_libraries(showmidi_module PRIVATE showmidi_processor)
    circuit_forge_module(showmidi_module BUNDLE "${BUNDLE}")
    add_custom_command(TARGET showmidi_module POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${ROOT}/COPYING.md" "${BUNDLE}/LICENSE" VERBATIM)
endif()
