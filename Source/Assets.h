#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <BinaryData.h>

// รูปมาสคอตฝังอยู่ในตัวปลั๊กอิน (Assets/*.png -> BinaryData) ไม่ต้องมีไฟล์แยก
namespace Assets
{
    inline juce::Image get (const char* d, int n) { return juce::ImageCache::getFromMemory (d, n); }

    inline juce::Image wink()    { return get (BinaryData::mascot_wink_png,    BinaryData::mascot_wink_pngSize); }
    inline juce::Image think()   { return get (BinaryData::mascot_think_png,   BinaryData::mascot_think_pngSize); }
    inline juce::Image cheer()   { return get (BinaryData::mascot_cheer_png,   BinaryData::mascot_cheer_pngSize); }
    inline juce::Image sleep()   { return get (BinaryData::mascot_sleep_png,   BinaryData::mascot_sleep_pngSize); }
    inline juce::Image loading() { return get (BinaryData::mascot_loading_png, BinaryData::mascot_loading_pngSize); }
    inline juce::Image thumb()   { return get (BinaryData::mascot_thumb_png,   BinaryData::mascot_thumb_pngSize); }
    inline juce::Image welcome() { return get (BinaryData::mascot_welcome_png, BinaryData::mascot_welcome_pngSize); }
}
