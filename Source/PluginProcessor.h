#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

class KeyBpmProcessor : public juce::AudioProcessor
{
public:
    KeyBpmProcessor();

    void prepareToPlay (double, int) override {}
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout&) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Key BPM Fetcher"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock&) override;
    void setStateInformation (const void*, int) override;

    // ผลล่าสุด (เก็บไว้เปิดหน้าต่างใหม่แล้วยังเห็น และเซฟไปกับโปรเจกต์ FL)
    juce::String lastUrl, lastFile, keyName, camelot;
    double bpm = 0.0, keyScore = 0.0;

    // แสดงหน้า Loading/Welcome แค่ครั้งแรกต่อปลั๊กอิน (ไม่เซฟ — เปิดโปรเจกต์ใหม่จะเห็นอีกครั้ง)
    bool introShown = false;

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KeyBpmProcessor)
};
