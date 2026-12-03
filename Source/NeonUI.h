#pragma once
#include "Theme.h"
#include <functional>

enum class MascotState { Idle, Working, Success, Error };

namespace Neon
{
    enum class Icon { Link, Bars, Folder, List, Note, Info, Arrow, Heart, YouTube, Spotify, TikTok };

    void  drawIcon      (juce::Graphics&, Icon, juce::Rectangle<float>, juce::Colour);
    void  drawProgress  (juce::Graphics&, juce::Rectangle<float>, double progress, double tSec);
    void  drawHeartbeat (juce::Graphics&, float x0, float x1, float y, float amp, juce::Colour);
    void  drawCrown     (juce::Graphics&, juce::Rectangle<float>, juce::Colour);
    void  paintBase     (juce::Graphics&, juce::Rectangle<float>);
    float titleWidth    (float size);
    float drawTitle     (juce::Graphics&, float x, float baselineY, float size);   // คืนความกว้างรวม
}

// ---------------------------------------------------------------- LookAndFeel
class NeonLookAndFeel : public juce::LookAndFeel_V4
{
public:
    NeonLookAndFeel();
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    void drawButtonText (juce::Graphics&, juce::TextButton&, bool, bool) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override;
    void drawProgressBar (juce::Graphics&, juce::ProgressBar&, int, int, double, const juce::String&) override;
    void fillTextEditorBackground (juce::Graphics&, int, int, juce::TextEditor&) override;
    void drawTextEditorOutline (juce::Graphics&, int, int, juce::TextEditor&) override;
    void drawCornerResizer (juce::Graphics&, int, int, bool, bool) override;
};

// style ของปุ่ม: ตั้งผ่าน button.getProperties().set ("style", ...) 0 = ปกติ, 1 = ส้มทึบ, 2 = เส้นส้ม
// icon: button.getProperties().set ("icon", (int) Neon::Icon::Xxx + 1)  (0 = ไม่มีไอคอน)
namespace Neon
{
    inline void styleButton (juce::Button& b, int style, int iconPlusOne = 0)
    {
        b.getProperties().set ("style", style);
        b.getProperties().set ("icon", iconPlusOne);
    }
}

// ---------------------------------------------------------------- พื้นหลังแบบแคชเป็นรูป (วาดครั้งเดียว)
class Backdrop : public juce::Component
{
public:
    Backdrop() { setBufferedToImage (true); setInterceptsMouseClicks (false, false); }
    std::function<void (juce::Graphics&, float)> extra;   // พารามิเตอร์ = scale (กว้างจริง / 760)
    void paint (juce::Graphics& g) override
    {
        const auto b = getLocalBounds().toFloat();
        Neon::paintBase (g, b);
        if (extra) extra (g, b.getWidth() / 760.0f);
    }
};

// ---------------------------------------------------------------- การ์ดโปร่ง + แสงเรืองด้านหลัง
class Card : public juce::Component
{
public:
    Card() { setInterceptsMouseClicks (false, true); }
    juce::Colour glow = Theme::orange;
    juce::Point<float> glowCentre { 0.6f, 0.5f };   // สัดส่วนของการ์ด
    juce::Rectangle<int> titleArea;                 // พื้นที่ชื่อหัวการ์ด (พิกัดภายในการ์ด)
    float titleTextW = 30.0f;
    bool pulseOnRight = true;
    void paint (juce::Graphics&) override;
};

// ---------------------------------------------------------------- มาสคอต (สไปรต์ + ท่าทางแบบ CSS-like)
class SpriteView : public juce::Component, private juce::Timer
{
public:
    enum class Motion { Still, Bob, Sway, Bounce, Shake, Beat };
    enum class Badge  { None, Sparkle, Zzz, Alert, Notes };

    SpriteView() { setInterceptsMouseClicks (false, false); startTimerHz (30); }
    void setSprite (const juce::Image& i) { src = i; scaled = {}; repaint(); }
    void setMotion (Motion m) { motion = m; t0 = juce::Time::getMillisecondCounterHiRes(); }
    void setBadge (Badge b)   { badge = b; }
    void setAlign (juce::Justification j) { align = j; }
    void setMargin (float m)  { margin = m; }
    void setFlushBottom (bool f) { flush = f; }

    void paint (juce::Graphics&) override;

private:
    // timer ทำงานตลอดอายุ component แต่ repaint เฉพาะตอนที่มองเห็นอยู่ (ไม่พึ่ง visibilityChanged ของ parent)
    void timerCallback() override { if (isShowing()) repaint(); }
    void paintBadge (juce::Graphics&, double t, juce::Rectangle<float> r);

    juce::Image src, scaled;
    Motion motion = Motion::Bob;
    Badge  badge  = Badge::None;
    juce::Justification align { juce::Justification::centredBottom };
    float margin = 0.0f;
    bool  flush  = false;
    double t0 = juce::Time::getMillisecondCounterHiRes();
};

// ---------------------------------------------------------------- แท่งคลื่นเสียงตกแต่ง
class EqualizerBars : public juce::Component, private juce::Timer
{
public:
    explicit EqualizerBars (int n = 22) : bars (n) { setInterceptsMouseClicks (false, false); startTimerHz (20); }
    void paint (juce::Graphics&) override;
private:
    void timerCallback() override { if (isShowing()) repaint(); }
    int bars;
};

// ---------------------------------------------------------------- ไอคอนเล็ก ๆ
class IconView : public juce::Component
{
public:
    IconView (Neon::Icon i, juce::Colour c) : icon (i), colour (c) { setInterceptsMouseClicks (false, false); }
    void paint (juce::Graphics& g) override { Neon::drawIcon (g, icon, getLocalBounds().toFloat(), colour); }
private:
    Neon::Icon icon;
    juce::Colour colour;
};
