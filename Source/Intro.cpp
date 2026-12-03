#include "Intro.h"
#include "Downloader.h"

using namespace juce;

// ================================================================== LoadingScreen
LoadingScreen::LoadingScreen() : eq (26)
{
    mascot.setSprite (Assets::loading());
    mascot.setMotion (SpriteView::Motion::Beat);
    mascot.setAlign (Justification::centredBottom);
    mascot.setBadge (SpriteView::Badge::Notes);

    backdrop.extra = [] (Graphics& g, float s)
    {
        // โลโก้ + เส้นชีพจร
        const float size = 50.0f * s;
        const float tw = Neon::titleWidth (size);
        const float x = 380.0f * s - tw * 0.5f;
        Neon::drawTitle (g, x, 312.0f * s, size);
        Neon::drawHeartbeat (g, x - 24.0f * s, x + tw + 24.0f * s, 328.0f * s, 8.0f * s, Theme::orange);

        // ข้อความ Loading
        const auto f = Theme::tahoma (15.0f * s);
        const String msg = "Loading... Please wait a moment";
        const float mw = Theme::textWidth (f, msg), cy = 402.0f * s;
        g.setFont (f);
        g.setColour (Theme::lavender);
        g.drawText (msg, Rectangle<float> (380.0f * s - mw * 0.5f - 6.0f * s, cy - 11.0f * s, mw + 12.0f * s, 22.0f * s),
                    Justification::centred, false);
        Neon::drawIcon (g, Neon::Icon::Note, { 380.0f * s + mw * 0.5f + 10.0f * s, cy - 8.0f * s, 14.0f * s, 16.0f * s }, Theme::lavender);
        g.setColour (Theme::purple.withAlpha (0.45f));
        g.drawLine (150.0f * s, cy, 380.0f * s - mw * 0.5f - 18.0f * s, cy, 1.2f);
        g.drawLine (380.0f * s + mw * 0.5f + 34.0f * s, cy, 610.0f * s, cy, 1.2f);

        // Tip
        const Rectangle<float> pill (120.0f * s, 430.0f * s, 520.0f * s, 38.0f * s);
        g.setColour (Colours::black.withAlpha (0.35f));
        g.fillRoundedRectangle (pill, 10.0f * s);
        g.setColour (Theme::purple.withAlpha (0.8f));
        g.drawRoundedRectangle (pill, 10.0f * s, 1.5f);
        Neon::drawIcon (g, Neon::Icon::Info, { pill.getX() + 14.0f * s, pill.getCentreY() - 9.0f * s, 18.0f * s, 18.0f * s }, Theme::purple);
        g.setColour (Theme::lavender);
        g.setFont (Theme::tahoma (12.5f * s));
        g.drawText (Theme::th (Config::loadTip), pill.withTrimmedLeft (42.0f * s).withTrimmedRight (8.0f * s),
                    Justification::centredLeft, true);
    };

    addAndMakeVisible (backdrop);
    addAndMakeVisible (eq);
    addAndMakeVisible (mascot);
}

void LoadingScreen::resized()
{
    const float s = (float) getWidth() / 760.0f;
    backdrop.setBounds (getLocalBounds());
    mascot.setBounds (roundToInt (100.0f * s), roundToInt (4.0f * s), roundToInt (560.0f * s), roundToInt (248.0f * s));
    eq.setBounds (roundToInt (22.0f * s), roundToInt (420.0f * s), roundToInt (150.0f * s), roundToInt (62.0f * s));
}

void LoadingScreen::visibilityChanged()
{
    if (! isVisible()) stopTimer();
}

void LoadingScreen::start()
{
    steps.clear();
    steps.push_back ([] { Assets::wink(); Assets::think(); Assets::cheer(); Assets::sleep(); });   // สไปรต์หน้าหลัก
    steps.push_back ([] { Assets::loading(); Assets::thumb(); });                                   // หน้า Loading
    steps.push_back ([] { Assets::welcome(); });                                                    // หน้า Welcome
    steps.push_back ([] { Downloader::outputDir(); });                                              // เตรียมโฟลเดอร์เพลง
    steps.push_back ([] { (void) Downloader::toolsDir().exists(); });                               // ตรวจโฟลเดอร์เครื่องมือ

    nextStep = 0;  shown = 0.0;  finishedFired = false;
    startMs = Time::getMillisecondCounterHiRes();
    startTimerHz (30);
}

void LoadingScreen::timerCallback()
{
    const double elapsed = Time::getMillisecondCounterHiRes() - startMs;
    if (nextStep < steps.size())
        steps[nextStep++]();

    const double real = (double) nextStep / (double) steps.size();
    const double cap  = jlimit (0.0, 1.0, elapsed / (double) jmax (1, Config::minLoadingMs));
    const double target = jmin (real, cap);
    shown += (target - shown) * 0.3;
    if (target >= 1.0 && shown > 0.995) shown = 1.0;

    const float s = (float) getWidth() / 760.0f;
    repaint (0, roundToInt (320.0f * s), getWidth(), roundToInt (70.0f * s));

    if (shown >= 1.0 && ! finishedFired)
    {
        finishedFired = true;
        stopTimer();
        if (onFinished) onFinished();
    }
}

void LoadingScreen::paintOverChildren (Graphics& g)
{
    const float s = (float) getWidth() / 760.0f;
    const double t = Time::getMillisecondCounterHiRes() * 0.001;
    const Rectangle<float> bar (150.0f * s, 352.0f * s, 440.0f * s, 22.0f * s);
    Neon::drawProgress (g, bar, shown, t);

    const float fillX = bar.getX() + 3.0f * s + (bar.getWidth() - 6.0f * s) * (float) shown;
    const float hx = jlimit (bar.getX() - 20.0f * s, bar.getRight() - 34.0f * s, fillX - 30.0f * s);
    const float bob = std::sin ((float) t * 7.0f) * 2.0f * s;
    if (! thumbImg.isValid()) thumbImg = Assets::thumb();
    g.drawImage (thumbImg, Rectangle<float> (hx, bar.getCentreY() - 33.0f * s + bob, 58.0f * s, 39.0f * s));

    g.setColour (Colours::white);
    g.setFont (Theme::tahoma (30.0f * s, true));
    g.drawText (String (roundToInt (shown * 100.0)) + "%",
                Rectangle<float> (bar.getRight() + 16.0f * s, bar.getY() - 6.0f * s, 110.0f * s, 34.0f * s),
                Justification::centredLeft, false);
}

// ================================================================== SocialButton
void SocialButton::paint (Graphics& g)
{
    const auto b = getLocalBounds().toFloat();
    if (hover)
    {
        g.setColour (Theme::orange.withAlpha (0.12f));
        g.fillRoundedRectangle (b.reduced (5.0f), 12.0f);
    }
    const float is = jmin (b.getWidth() * 0.34f, b.getHeight() * 0.40f);
    const Rectangle<float> ic (b.getCentreX() - is * 0.5f, b.getY() + b.getHeight() * 0.13f + (hover ? -2.0f : 0.0f), is, is);
    Neon::drawIcon (g, icon, ic, Theme::text);

    const float fh = b.getHeight() * 0.125f;
    g.setColour (Theme::text);
    g.setFont (Theme::tahoma (fh, true));
    g.drawText (social.platform, Rectangle<float> (b.getX(), ic.getBottom() + fh * 0.5f, b.getWidth(), fh * 1.4f),
                Justification::centred, false);
    g.setColour (hover ? Theme::orangeHi : Theme::lavender);
    g.setFont (Theme::tahoma (fh * 0.95f));
    g.drawText (social.handle, Rectangle<float> (b.getX(), ic.getBottom() + fh * 1.9f, b.getWidth(), fh * 1.4f),
                Justification::centred, true);
}

// ================================================================== WelcomeScreen
WelcomeScreen::WelcomeScreen()
    : eq (16),
      ytBtn (Neon::Icon::YouTube, Config::youtube),
      spBtn (Neon::Icon::Spotify, Config::spotify),
      tkBtn (Neon::Icon::TikTok,  Config::tiktok)
{
    mascot.setSprite (Assets::welcome());
    mascot.setMotion (SpriteView::Motion::Bob);
    mascot.setAlign (Justification::bottomLeft);
    mascot.setFlushBottom (true);

    backdrop.extra = [] (Graphics& g, float s)
    {
        const float cx = 566.0f * s;

        // "This Plugin is made by"
        {
            const auto f = Theme::tahoma (19.0f * s);
            const String t = Theme::th (Config::madeBy);
            const float w = Theme::textWidth (f, t);
            Theme::fillGradientText (g, t, f, cx - w * 0.5f, 86.0f * s, Colours::white, Theme::lavender, 0.18f);
            g.setGradientFill (ColourGradient (Theme::orange.withAlpha (0.0f), cx - w * 0.6f, 0.0f,
                                               Theme::orange, cx + w * 0.4f, 0.0f, false));
            g.fillRoundedRectangle (cx - w * 0.6f, 94.0f * s, w * 1.1f, 2.5f * s, 1.2f * s);
            Neon::drawCrown (g, { cx + w * 0.35f, 38.0f * s, 38.0f * s, 28.0f * s }, Theme::orange);
        }

        // LETSKI (ย่อให้พอดีคอลัมน์)
        {
            float size = 74.0f * s;
            const float maxW = 330.0f * s;
            String t = Theme::th (Config::creator);
            while (Theme::textWidth (Theme::tahoma (size, true), t) > maxW) size *= 0.95f;
            const auto f = Theme::tahoma (size, true);
            const float w = Theme::textWidth (f, t);
            Theme::fillGradientText (g, t, f, cx - w * 0.5f, 178.0f * s, Colours::white, Theme::lavender, 0.22f);

            Path brush;
            const float x0 = cx - w * 0.55f, x1 = cx + w * 0.55f, y = 194.0f * s;
            brush.startNewSubPath (x0, y + 5.0f * s);
            brush.quadraticTo (cx, y - 2.0f * s, x1, y - 12.0f * s);
            brush.quadraticTo (cx, y + 6.0f * s, x0, y + 5.0f * s);
            g.setGradientFill (ColourGradient (Theme::orange.withAlpha (0.2f), x0, y, Theme::orangeHi, x1, y, false));
            g.fillPath (brush);
        }

        // คำเชิญติดตาม
        {
            const auto f = Theme::tahoma (15.0f * s);
            const String t = Theme::th (Config::tagline);
            const float w = Theme::textWidth (f, t);
            g.setColour (Theme::lavender);
            g.setFont (f);
            g.drawText (t, Rectangle<float> (cx - w * 0.5f - 14.0f * s, 208.0f * s, w + 6.0f * s, 24.0f * s), Justification::centredLeft, false);
            Neon::drawIcon (g, Neon::Icon::Heart, { cx + w * 0.5f - 4.0f * s, 212.0f * s, 18.0f * s, 16.0f * s }, Theme::lavender);
        }

        // กรอบโซเชียล + เส้นแบ่ง
        {
            const auto p = WelcomeScreen::panelRect (s);
            g.setColour (Colours::black.withAlpha (0.35f));
            g.fillRoundedRectangle (p, 16.0f * s);
            g.setGradientFill (ColourGradient (Theme::purple, p.getX(), p.getY(), Theme::orange, p.getRight(), p.getBottom(), false));
            g.drawRoundedRectangle (p, 16.0f * s, 1.8f);
            g.setColour (Theme::purple.withAlpha (0.4f));
            for (int i = 1; i < 3; ++i)
            {
                const float lx = p.getX() + p.getWidth() * (float) i / 3.0f;
                g.drawLine (lx, p.getY() + 16.0f * s, lx, p.getBottom() - 16.0f * s, 1.2f);
            }
        }

        // ขอบคุณ
        {
            const auto f = Theme::tahoma (15.0f * s);
            const String t = Theme::th (Config::thanks);
            const float w = Theme::textWidth (f, t);
            Theme::fillGradientText (g, t, f, cx - w * 0.5f - 8.0f * s, 402.0f * s, Theme::lavender, Theme::purple, 0.15f);
            Neon::drawIcon (g, Neon::Icon::Heart, { cx + w * 0.5f + 2.0f * s, 388.0f * s, 16.0f * s, 14.0f * s }, Theme::purple);
        }
    };

    auto handler = [this] (const Config::Social& so) { openSocial (so); };
    ytBtn.onClick = handler;  spBtn.onClick = handler;  tkBtn.onClick = handler;

    notice.setFont (Theme::tahoma (12.0f));
    notice.setColour (Label::textColourId, Theme::orangeHi);
    notice.setJustificationType (Justification::centred);

    enterBtn.setButtonText (Theme::th (Config::enterBtn));
    Neon::styleButton (enterBtn, 2, (int) Neon::Icon::Arrow + 1);
    enterBtn.onClick = [this] { if (onEnter) onEnter(); };

    addAndMakeVisible (backdrop);
    addAndMakeVisible (eq);
    addAndMakeVisible (mascot);
    addAndMakeVisible (ytBtn);
    addAndMakeVisible (spBtn);
    addAndMakeVisible (tkBtn);
    addAndMakeVisible (notice);
    addAndMakeVisible (enterBtn);
}

void WelcomeScreen::resized()
{
    const float s = (float) getWidth() / 760.0f;
    backdrop.setBounds (getLocalBounds());
    mascot.setBounds (0, roundToInt (10.0f * s), roundToInt (520.0f * s), getHeight() - roundToInt (10.0f * s));
    eq.setBounds (roundToInt (392.0f * s), roundToInt (432.0f * s), roundToInt (80.0f * s), roundToInt (52.0f * s));

    const auto p = panelRect (s).toNearestInt();
    auto row = p;
    const int cw = p.getWidth() / 3;
    ytBtn.setBounds (row.removeFromLeft (cw));
    spBtn.setBounds (row.removeFromLeft (cw));
    tkBtn.setBounds (row);

    notice.setBounds (roundToInt (392.0f * s), roundToInt (362.0f * s), roundToInt (350.0f * s), roundToInt (18.0f * s));
    notice.setFont (Theme::tahoma (12.0f * s));
    enterBtn.setBounds (roundToInt (484.0f * s), roundToInt (424.0f * s), roundToInt (252.0f * s), roundToInt (46.0f * s));
}

void WelcomeScreen::openSocial (const Config::Social& so)
{
    const String url (so.url);
    if (url.startsWithIgnoreCase ("http://") || url.startsWithIgnoreCase ("https://"))
    {
        notice.setText ({}, dontSendNotification);
        URL (url).launchInDefaultBrowser();
    }
    else
        notice.setText (Theme::th (Config::noLink), dontSendNotification);   // ไม่เดาลิงก์ — รอให้ใส่ใน Config.h
}
