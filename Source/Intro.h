#pragma once
#include "NeonUI.h"
#include "Config.h"
#include "Assets.h"

// ---------------------------------------------------------------- หน้า Loading
// ความคืบหน้า = จำนวนขั้นตอนเตรียมระบบที่ทำเสร็จจริง (ถอดรหัสรูป, เตรียมโฟลเดอร์ ฯลฯ)
// แต่จะไม่ขึ้น 100% เร็วกว่า Config::minLoadingMs เพื่อให้เห็นหน้า Loading
class LoadingScreen : public juce::Component, private juce::Timer
{
public:
    LoadingScreen();
    std::function<void()> onFinished;
    void start();
    void resized() override;
    void paintOverChildren (juce::Graphics&) override;
    void visibilityChanged() override;

private:
    void timerCallback() override;

    Backdrop backdrop;
    SpriteView mascot;
    EqualizerBars eq;
    juce::Image thumbImg;
    std::vector<std::function<void()>> steps;
    size_t nextStep = 0;
    double startMs = 0.0, shown = 0.0;
    bool finishedFired = false;
};

// ---------------------------------------------------------------- ปุ่มโซเชียล
class SocialButton : public juce::Component
{
public:
    SocialButton (Neon::Icon i, const Config::Social& s) : icon (i), social (s)
    {
        setMouseCursor (juce::MouseCursor::PointingHandCursor);
    }
    std::function<void (const Config::Social&)> onClick;
    void paint (juce::Graphics&) override;
    void mouseEnter (const juce::MouseEvent&) override { hover = true;  repaint(); }
    void mouseExit  (const juce::MouseEvent&) override { hover = false; repaint(); }
    void mouseUp (const juce::MouseEvent& e) override
    {
        if (contains (e.getPosition()) && onClick) onClick (social);
    }
private:
    Neon::Icon icon;
    Config::Social social;
    bool hover = false;
};

// ---------------------------------------------------------------- หน้า Welcome / Creator
class WelcomeScreen : public juce::Component
{
public:
    WelcomeScreen();
    std::function<void()> onEnter;
    void resized() override;

private:
    static juce::Rectangle<float> panelRect (float s) { return { 400.0f * s, 246.0f * s, 336.0f * s, 112.0f * s }; }
    void openSocial (const Config::Social&);

    Backdrop backdrop;
    SpriteView mascot;
    EqualizerBars eq;
    SocialButton ytBtn, spBtn, tkBtn;
    juce::Label notice;
    juce::TextButton enterBtn;
};
