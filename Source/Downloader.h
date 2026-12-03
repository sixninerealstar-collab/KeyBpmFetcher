#pragma once
#include <juce_core/juce_core.h>
#include <functional>

struct DownloadResult
{
    bool ok = false;
    juce::File file;
    juce::String error;
};

class Downloader
{
public:
    using StatusFn = std::function<void (const juce::String&)>;

    // โฟลเดอร์เก็บไฟล์ที่ดึงมา (Music\KeyBpmFetcher)
    static juce::File outputDir();
    // โฟลเดอร์เก็บ yt-dlp.exe / ffmpeg.exe ที่ตัวติดตั้งวางไว้
    static juce::File toolsDir();

    // เรียกจากเธรดพื้นหลังเท่านั้น
    static DownloadResult fetch (const juce::String& url, const StatusFn& status);
};
