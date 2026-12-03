#pragma once
#include "PluginProcessor.h"
#include "Analyzer.h"
#include "NeonUI.h"
#include "Intro.h"

// กล่องสำหรับลากไฟล์ mp3 ออกไปวางใน FL Studio (Playlist / Channel Rack / Edison ฯลฯ)
class DragZone : public juce::Component
{
public:
    DragZone();
    void setFile (const juce::File& f)
    {
        file = f;
        setMouseCursor (f.existsAsFile() ? juce::MouseCursor::DraggingHandCursor : juce::MouseCursor::NormalCursor);
        repaint();
    }
    void paint (juce::Graphics&) override;
    void resized() override;
    void mouseDrag (const juce::MouseEvent&) override;
    void mouseEnter (const juce::MouseEvent&) override { hover = true;  repaint(); }
    void mouseExit  (const juce::MouseEvent&) override { hover = false; repaint(); }

    SpriteView sleepSprite;
private:
    juce::File file;
    bool hover = false;
};

class KeyBpmEditor : public juce::AudioProcessorEditor,
                     public juce::FileDragAndDropTarget
{
public:
    explicit KeyBpmEditor (KeyBpmProcessor&);
    ~KeyBpmEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    bool isInterestedInFileDrag (const juce::StringArray&) override { return true; }
    void filesDropped (const juce::StringArray& files, int, int) override;

private:
    // ---- ระบบเดิม (ไม่เปลี่ยน logic) ----
    void startJob (const juce::String& urlOrPath);
    void jobFinished (const juce::File&, const AnalysisResult&, const juce::String& error);
    void setBusy (bool, const juce::String& status = {});
    void refreshLabels();
    void scaleBpm (double factor);

    // ---- ส่วน UI ใหม่ ----
    void setMascot (MascotState, int autoIdleMs = 0);
    void popValues();
    void startEntrance();
    void showWelcome();
    void enterMain();

    // แอนิเมชันตัวเลขเด้งตอนแสดงผล (รันเฉพาะช่วงสั้น ๆ แล้วหยุด)
    struct Pop : private juce::Timer
    {
        void start (std::vector<juce::Component*> c);
        void timerCallback() override;
        std::vector<juce::Component*> targets;
        double t0 = 0.0;
    };

    KeyBpmProcessor& proc;
    bool busy = false;
    double progress = -1.0;
    int mascotToken = 0;

    NeonLookAndFeel laf;
    Backdrop backdrop;

    juce::TextEditor urlBox;
    juce::TextButton fetchBtn, pasteBtn, browseBtn, halfBtn, doubleBtn;
    juce::Label bpmTitle, bpmValue, keyTitle, keyValue, camelotValue, statusLabel;
    juce::ProgressBar bar { progress };
    DragZone dragZone;
    Card bpmCard, keyCard;
    SpriteView topSprite, bpmSprite, keySprite;
    IconView linkIcon { Neon::Icon::Link, Theme::dim };
    Pop pop;
    std::unique_ptr<juce::FileChooser> chooser;

    WelcomeScreen welcomeScreen;
    LoadingScreen loadingScreen;

    JUCE_DECLARE_WEAK_REFERENCEABLE (KeyBpmEditor)
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KeyBpmEditor)
};
