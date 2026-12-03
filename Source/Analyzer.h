#pragma once
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_dsp/juce_dsp.h>

struct AnalysisResult
{
    bool ok = false;
    juce::String error;
    double bpm = 0.0;
    double durationSec = 0.0;
    int keyPc = 0;            // 0 = C ... 11 = B
    bool minor = false;
    double keyScore = 0.0;    // ค่า correlation 0..1
    juce::String keyName;     // เช่น "A minor"
    juce::String camelot;     // เช่น "8A"
};

class Analyzer
{
public:
    // ทำงานหนัก ให้เรียกจากเธรดพื้นหลังเท่านั้น
    static AnalysisResult analyse (const juce::File& file);
};
