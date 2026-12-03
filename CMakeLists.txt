cmake_minimum_required(VERSION 3.22)
project(KeyBpmFetcher VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# ลิงก์ runtime แบบ static -> เครื่องผู้ใช้ไม่ต้องลง VC++ Redistributable
if(MSVC)
  set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)
if(DEFINED ENV{JUCE_DIR_LOCAL})
  add_subdirectory($ENV{JUCE_DIR_LOCAL} JUCE)
else()
  FetchContent_Declare(JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
    GIT_SHALLOW ON)
  FetchContent_MakeAvailable(JUCE)
endif()

# รูปมาสคอตฝังในตัวปลั๊กอิน (Assets/*.png -> BinaryData.h)
juce_add_binary_data(KeyBpmAssets SOURCES
  Assets/mascot_wink.png
  Assets/mascot_think.png
  Assets/mascot_cheer.png
  Assets/mascot_sleep.png
  Assets/mascot_loading.png
  Assets/mascot_thumb.png
  Assets/mascot_welcome.png)
set_target_properties(KeyBpmAssets PROPERTIES POSITION_INDEPENDENT_CODE TRUE)

juce_add_plugin(KeyBpmFetcher
  COMPANY_NAME "KeyBpmTools"
  IS_SYNTH FALSE
  NEEDS_MIDI_INPUT FALSE
  NEEDS_MIDI_OUTPUT FALSE
  PLUGIN_MANUFACTURER_CODE Kbpm
  PLUGIN_CODE Kbf1
  FORMATS VST3
  PRODUCT_NAME "Key BPM Fetcher"
  COPY_PLUGIN_AFTER_BUILD FALSE)

target_sources(KeyBpmFetcher PRIVATE
  Source/PluginProcessor.cpp
  Source/PluginEditor.cpp
  Source/Analyzer.cpp
  Source/Downloader.cpp
  Source/NeonUI.cpp
  Source/Intro.cpp)

# ซอร์สมีข้อความไทย (UTF-8) -> บอก MSVC ให้อ่านเป็น UTF-8
if(MSVC)
  target_compile_options(KeyBpmFetcher PRIVATE /utf-8)
endif()

target_compile_definitions(KeyBpmFetcher PUBLIC
  JUCE_WEB_BROWSER=0
  JUCE_USE_CURL=0
  JUCE_VST3_CAN_REPLACE_VST2=0
  JUCE_USE_MP3AUDIOFORMAT=1)

target_link_libraries(KeyBpmFetcher
  PRIVATE KeyBpmAssets juce::juce_audio_utils juce::juce_dsp
  PUBLIC juce::juce_recommended_config_flags juce::juce_recommended_lto_flags)
