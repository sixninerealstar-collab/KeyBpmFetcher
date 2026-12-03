#include "PluginEditor.h"
#include "Downloader.h"

using namespace juce;
using Theme::th;

namespace
{
void setupLabel (Component& parent, Label& l, float h, Colour c, bool bold, Justification j)
{
    l.setFont (Theme::tahoma (h, bold));
    l.setColour (Label::textColourId, c);
    l.setJustificationType (j);
    l.setInterceptsMouseClicks (false, false);
    parent.addAndMakeVisible (l);
}
} // namespace

// ---------------------------------------------------------------- DragZone
DragZone::DragZone()
{
    sleepSprite.setSprite (Assets::sleep());
    sleepSprite.setMotion (SpriteView::Motion::Bob);
    sleepSprite.setBadge (SpriteView::Badge::Zzz);
    sleepSprite.setAlign (Justification::bottomRight);
    addAndMakeVisible (sleepSprite);
}

void DragZone::resized()
{
    const float s = (float) getHeight() / 80.0f;
    sleepSprite.setBounds (getWidth() - roundToInt (190.0f * s), roundToInt (2.0f * s),
                           roundToInt (184.0f * s), getHeight() - roundToInt (8.0f * s));
}

void DragZone::paint (Graphics& g)
{
    const float s = (float) getHeight() / 80.0f;
    const auto r = getLocalBounds().toFloat().reduced (1.5f);
    const bool has = file.existsAsFile();
    const float cr = 14.0f * s;

    g.setGradientFill (ColourGradient (has ? Theme::orange.withAlpha (hover ? 0.24f : 0.16f) : Theme::card,
                                       r.getX(), r.getY(),
                                       has ? Theme::orange.withAlpha (0.06f) : Theme::card.darker (0.25f),
                                       r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, cr);

    g.setColour (has ? (hover ? Theme::orangeHi : Theme::orange) : Theme::purple.withAlpha (0.55f));
    const float dashes[] = { 7.0f, 5.0f };
    Path p;  p.addRoundedRectangle (r, cr);
    Path dashed;
    PathStrokeType (1.8f).createDashedStroke (dashed, p, dashes, 2);
    g.fillPath (dashed);

    const float pad = 16.0f * s;
    Neon::drawIcon (g, Neon::Icon::Note, { r.getX() + pad, r.getCentreY() - 15.0f * s, 26.0f * s, 30.0f * s },
                    has ? Theme::lavender : Theme::dim);
    const float tx = r.getX() + pad + 40.0f * s;
    const float tr = (float) getWidth() - 190.0f * s;       // เว้นที่ให้มาสคอต

    if (has)
    {
        g.setColour (Theme::text);
        g.setFont (Theme::tahoma (17.0f * s, true));
        g.drawText (file.getFileName(), Rectangle<float> (tx, r.getY() + 10.0f * s, tr - tx, 28.0f * s),
                    Justification::centredLeft, true);
        Neon::drawIcon (g, Neon::Icon::List, { tx, r.getBottom() - 30.0f * s, 16.0f * s, 16.0f * s }, Theme::orange);
        g.setColour (Theme::orange);
        g.setFont (Theme::tahoma (13.0f * s));
        g.drawText (th ("ลากกล่องนี้ไปวางใน Playlist / Channel Rack ของ FL Studio ได้เลย"),
                    Rectangle<float> (tx + 24.0f * s, r.getBottom() - 34.0f * s, tr - tx - 24.0f * s, 24.0f * s),
                    Justification::centredLeft, true);
    }
    else
    {
        g.setColour (Theme::dim);
        g.setFont (Theme::tahoma (15.0f * s));
        g.drawText (th ("ยังไม่มีไฟล์ — วางลิงก์ด้านบนแล้วกดดึงเพลง"),
                    Rectangle<float> (tx, r.getY(), tr - tx, r.getHeight()), Justification::centredLeft, true);
    }
}

void DragZone::mouseDrag (const MouseEvent& e)
{
    if (file.existsAsFile() && e.getDistanceFromDragStart() > 6)
        DragAndDropContainer::performExternalDragDropOfFiles ({ file.getFullPathName() }, false, this);
}

// ---------------------------------------------------------------- Pop animation
void KeyBpmEditor::Pop::start (std::vector<Component*> c)
{
    for (auto* t : targets) if (t != nullptr) { t->setTransform ({}); t->setAlpha (1.0f); }
    targets = std::move (c);
    t0 = Time::getMillisecondCounterHiRes();
    startTimerHz (60);
}

void KeyBpmEditor::Pop::timerCallback()
{
    const double p = (Time::getMillisecondCounterHiRes() - t0) / 450.0;
    if (p >= 1.0)
    {
        for (auto* c : targets) if (c != nullptr) { c->setTransform ({}); c->setAlpha (1.0f); }
        stopTimer();
        return;
    }
    const double q = p - 1.0;
    const double e = 1.0 + 2.70158 * q * q * q + 1.70158 * q * q;     // easeOutBack
    const float sc = (float) (0.7 + 0.3 * e);
    for (auto* c : targets)
        if (c != nullptr)
        {
            const auto ctr = c->getBounds().getCentre().toFloat();
            c->setTransform (AffineTransform::scale (sc, sc, ctr.x, ctr.y));
            c->setAlpha ((float) jmin (1.0, p * 3.0));
        }
}

// ---------------------------------------------------------------- Editor
KeyBpmEditor::KeyBpmEditor (KeyBpmProcessor& p) : AudioProcessorEditor (&p), proc (p)
{
    setLookAndFeel (&laf);
    setResizable (true, true);
    setResizeLimits (600, 395, 1140, 750);
    if (auto* c = getConstrainer())
        c->setFixedAspectRatio (760.0 / 500.0);

    backdrop.extra = [] (Graphics& g, float s)
    {
        const float x = 22.0f * s, base = 68.0f * s;
        const float tw = Neon::drawTitle (g, x, base, 40.0f * s);
        Neon::drawHeartbeat (g, x, x + tw + 36.0f * s, base + 14.0f * s, 7.0f * s, Theme::orange);
    };
    addAndMakeVisible (backdrop);

    addAndMakeVisible (topSprite);
    topSprite.setSprite (Assets::wink());
    topSprite.setAlign (Justification::bottomRight);

    urlBox.setFont (Theme::tahoma (15.0f));
    urlBox.setJustification (Justification::centredLeft);
    urlBox.setTextToShowWhenEmpty (th ("วางลิงก์เพลงที่นี่ (เช่น https://.../song.mp3 หรือ SoundCloud/Bandcamp)"), Theme::dim);
    urlBox.setColour (TextEditor::textColourId, Theme::text);
    urlBox.setColour (TextEditor::backgroundColourId, Colours::transparentBlack);
    urlBox.setColour (TextEditor::outlineColourId, Colours::transparentBlack);
    urlBox.setColour (TextEditor::focusedOutlineColourId, Colours::transparentBlack);
    urlBox.setText (proc.lastUrl, false);
    urlBox.onReturnKey = [this] { startJob (urlBox.getText()); };
    addAndMakeVisible (urlBox);
    urlBox.addAndMakeVisible (linkIcon);

    auto setupBtn = [this] (TextButton& b, const String& t, int style, int icon)
    {
        b.setButtonText (t);
        Neon::styleButton (b, style, icon);
        addAndMakeVisible (b);
    };
    setupBtn (fetchBtn,  th ("ดึงเพลง + วิเคราะห์"), 1, (int) Neon::Icon::Bars + 1);
    setupBtn (pasteBtn,  th ("วาง"), 0, 0);
    setupBtn (browseBtn, th ("เลือกไฟล์ในเครื่อง"), 0, (int) Neon::Icon::Folder + 1);
    halfBtn.setButtonText ("÷ 2");   Neon::styleButton (halfBtn, 0);
    doubleBtn.setButtonText ("× 2"); Neon::styleButton (doubleBtn, 0);

    fetchBtn.onClick  = [this] { startJob (urlBox.getText()); };
    pasteBtn.onClick  = [this]
    {
        urlBox.setText (SystemClipboard::getTextFromClipboard().trim(), false);
    };
    browseBtn.onClick = [this]
    {
        chooser = std::make_unique<FileChooser> (th ("เลือกไฟล์เสียง"), File(), "*.mp3;*.wav;*.flac;*.ogg;*.m4a;*.aiff");

        SafePointer<KeyBpmEditor> safe (this);

        chooser->launchAsync (FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
                              [safe] (const FileChooser& fc)
                              {
                                  auto file = fc.getResult();
                                  if (safe != nullptr && file.existsAsFile())
                                      safe->startJob (file.getFullPathName());
                              });
    };
    halfBtn.onClick   = [this] { scaleBpm (0.5); };
    doubleBtn.onClick = [this] { scaleBpm (2.0); };

    bar.setPercentageDisplay (false);
    bar.setVisible (false);
    addChildComponent (bar);

    // การ์ด BPM / KEY (label เดิมทั้งหมดย้ายเข้าไปอยู่ในการ์ด)
    bpmCard.glow = Theme::orange;  bpmCard.glowCentre = { 0.68f, 0.5f };  bpmCard.pulseOnRight = true;
    keyCard.glow = Theme::purple;  keyCard.glowCentre = { 0.35f, 0.5f };  keyCard.pulseOnRight = false;
    addAndMakeVisible (bpmCard);
    addAndMakeVisible (keyCard);

    setupLabel (bpmCard, bpmTitle,     15.0f, Theme::dim,    true,  Justification::centred);
    setupLabel (bpmCard, bpmValue,     56.0f, Theme::orange, true,  Justification::centred);
    setupLabel (keyCard, keyTitle,     15.0f, Theme::dim,    true,  Justification::centred);
    setupLabel (keyCard, keyValue,     40.0f, Theme::orange, true,  Justification::centred);
    setupLabel (keyCard, camelotValue, 16.0f, Theme::text,   false, Justification::centredLeft);
    bpmTitle.setText ("BPM", dontSendNotification);
    keyTitle.setText ("KEY", dontSendNotification);
    bpmCard.addAndMakeVisible (halfBtn);
    bpmCard.addAndMakeVisible (doubleBtn);

    bpmSprite.setSprite (Assets::think());   bpmSprite.setAlign (Justification::bottomLeft);
    keySprite.setSprite (Assets::cheer());   keySprite.setAlign (Justification::bottomRight);
    bpmCard.addAndMakeVisible (bpmSprite);
    keyCard.addAndMakeVisible (keySprite);

    addAndMakeVisible (dragZone);
    setupLabel (*this, statusLabel, 13.0f, Theme::dim, false, Justification::centredLeft);

    dragZone.setFile (File (proc.lastFile));
    refreshLabels();
    setMascot (MascotState::Idle);

    // หน้า Loading / Welcome วางทับบนสุด (Loading อยู่บนสุด)
    addChildComponent (welcomeScreen);
    addChildComponent (loadingScreen);
    loadingScreen.onFinished = [safe = SafePointer<KeyBpmEditor> (this)] { if (safe != nullptr) safe->showWelcome(); };
    welcomeScreen.onEnter    = [safe = SafePointer<KeyBpmEditor> (this)] { if (safe != nullptr) safe->enterMain(); };

    setSize (760, 500);

    if (Config::showIntro && ! proc.introShown)
    {
        loadingScreen.setVisible (true);
        loadingScreen.start();
    }
    else
        startEntrance();
}

KeyBpmEditor::~KeyBpmEditor()
{
    Desktop::getInstance().getAnimator().cancelAllAnimations (false);
    setLookAndFeel (nullptr);
}

void KeyBpmEditor::paint (Graphics& g)
{
    g.fillAll (Theme::bg0);
}

void KeyBpmEditor::resized()
{
    const float s = (float) getWidth() / 760.0f;
    auto sc = [s] (float v) { return roundToInt (v * s); };

    auto& anim = Desktop::getInstance().getAnimator();
    for (auto* c : { (Component*) &bpmCard, (Component*) &keyCard, (Component*) &dragZone })
    {
        anim.cancelAnimation (c, false);
        c->setAlpha (1.0f);
    }

    backdrop.setBounds (getLocalBounds());
    welcomeScreen.setBounds (getLocalBounds());
    loadingScreen.setBounds (getLocalBounds());

    const int pad = sc (22.0f);
    const int innerW = getWidth() - 2 * pad;

    topSprite.setBounds (getWidth() - pad - sc (196.0f) + sc (8.0f), 0, sc (196.0f), sc (108.0f));

    auto row1 = Rectangle<int> (pad, sc (108.0f), innerW, sc (38.0f));
    fetchBtn.setBounds (row1.removeFromRight (sc (188.0f)));  row1.removeFromRight (sc (8.0f));
    pasteBtn.setBounds (row1.removeFromRight (sc (64.0f)));   row1.removeFromRight (sc (8.0f));
    urlBox.setBounds (row1);
    urlBox.setBorder (BorderSize<int> (sc (2.0f), sc (40.0f), sc (2.0f), sc (10.0f)));
    urlBox.setFont (Theme::tahoma (15.0f * s));
    urlBox.applyFontToAllText (Theme::tahoma (15.0f * s), true);
    const int is = sc (18.0f);
    linkIcon.setBounds (sc (14.0f), (urlBox.getHeight() - is) / 2, is, is);

    auto row2 = Rectangle<int> (pad, sc (154.0f), innerW, sc (30.0f));
    browseBtn.setBounds (row2.removeFromLeft (sc (190.0f)));  row2.removeFromLeft (sc (12.0f));
    bar.setBounds (row2.reduced (0, sc (4.0f)));

    const auto dz = Rectangle<int> (pad, getHeight() - sc (18.0f) - sc (80.0f), innerW, sc (80.0f));
    dragZone.setBounds (dz);
    statusLabel.setBounds (pad, dz.getY() - sc (6.0f) - sc (24.0f), innerW, sc (24.0f));
    statusLabel.setFont (Theme::tahoma (13.0f * s));

    auto cards = Rectangle<int> (pad, sc (196.0f), innerW, statusLabel.getY() - sc (6.0f) - sc (196.0f));
    bpmCard.setBounds (cards.removeFromLeft (cards.getWidth() / 2 - sc (6.0f)));
    cards.removeFromLeft (sc (12.0f));
    keyCard.setBounds (cards);

    {   // ---- BPM card
        const int w = bpmCard.getWidth(), h = bpmCard.getHeight();
        bpmSprite.setBounds (sc (6.0f), sc (26.0f), sc (130.0f), h - sc (26.0f) - sc (8.0f));
        auto tb = Rectangle<int> (sc (138.0f), sc (8.0f), w - sc (138.0f) - sc (14.0f), h - sc (8.0f) - sc (12.0f));
        bpmTitle.setBounds (tb.removeFromTop (sc (22.0f)));
        auto btns = tb.removeFromBottom (sc (32.0f));
        halfBtn.setBounds (btns.removeFromLeft (btns.getWidth() / 2 - sc (4.0f)));
        btns.removeFromLeft (sc (8.0f));
        doubleBtn.setBounds (btns);
        bpmValue.setBounds (tb);
        bpmTitle.setFont (Theme::tahoma (15.0f * s, true));
        bpmValue.setFont (Theme::tahoma (56.0f * s, true));
        bpmCard.titleArea = bpmTitle.getBounds();
        bpmCard.titleTextW = Theme::textWidth (Theme::tahoma (15.0f * s, true), "BPM");
        bpmCard.repaint();
    }
    {   // ---- KEY card
        const int w = keyCard.getWidth(), h = keyCard.getHeight();
        keySprite.setBounds (w - sc (134.0f), sc (6.0f), sc (128.0f), h - sc (6.0f) - sc (46.0f));
        auto kb = Rectangle<int> (sc (14.0f), sc (8.0f), w - sc (14.0f) - sc (122.0f), h - sc (8.0f) - sc (50.0f));
        keyTitle.setBounds (kb.removeFromTop (sc (22.0f)));
        keyValue.setBounds (kb);
        camelotValue.setBounds (sc (16.0f), h - sc (46.0f), w - sc (32.0f), sc (34.0f));
        keyTitle.setFont (Theme::tahoma (15.0f * s, true));
        keyValue.setFont (Theme::tahoma (40.0f * s, true));
        camelotValue.setFont (Theme::tahoma (16.0f * s));
        keyCard.titleArea = keyTitle.getBounds();
        keyCard.titleTextW = Theme::textWidth (Theme::tahoma (15.0f * s, true), "KEY");
        keyCard.repaint();
    }
}

void KeyBpmEditor::filesDropped (const StringArray& files, int, int)
{
    if (files.size() > 0) startJob (files[0]);
}

// ---------------------------------------------------------------- มาสคอต
void KeyBpmEditor::setMascot (MascotState st, int autoIdleMs)
{
    using M = SpriteView::Motion;
    using B = SpriteView::Badge;
    const int token = ++mascotToken;

    switch (st)
    {
        case MascotState::Idle:
            topSprite.setMotion (M::Bob);   topSprite.setBadge (B::None);
            bpmSprite.setMotion (M::Bob);   bpmSprite.setBadge (B::None);
            keySprite.setMotion (M::Bob);   keySprite.setBadge (B::None);
            break;
        case MascotState::Working:     // ตั้งใจวิเคราะห์ + ขยับหัวตามจังหวะ
            topSprite.setMotion (M::Beat);  topSprite.setBadge (B::Notes);
            bpmSprite.setMotion (M::Sway);  bpmSprite.setBadge (B::None);
            keySprite.setMotion (M::Bob);   keySprite.setBadge (B::None);
            break;
        case MascotState::Success:     // ดีใจ
            topSprite.setMotion (M::Bounce); topSprite.setBadge (B::Sparkle);
            bpmSprite.setMotion (M::Bob);    bpmSprite.setBadge (B::None);
            keySprite.setMotion (M::Bounce); keySprite.setBadge (B::Sparkle);
            break;
        case MascotState::Error:       // ตกใจ (สั่น + ป้ายตกใจ)
            topSprite.setMotion (M::Still);  topSprite.setBadge (B::None);
            bpmSprite.setMotion (M::Shake);  bpmSprite.setBadge (B::Alert);
            keySprite.setMotion (M::Still);  keySprite.setBadge (B::None);
            break;
    }

    if (autoIdleMs > 0)
        Timer::callAfterDelay (autoIdleMs, [safe = SafePointer<KeyBpmEditor> (this), token]
        {
            if (safe != nullptr && safe->mascotToken == token) safe->setMascot (MascotState::Idle);
        });
}

void KeyBpmEditor::popValues()
{
    pop.start ({ &bpmValue, &keyValue, &camelotValue });
}

void KeyBpmEditor::startEntrance()
{
    auto& anim = Desktop::getInstance().getAnimator();
    const int off = roundToInt (26.0f * (float) getWidth() / 760.0f);
    int i = 0;
    for (auto* c : { (Component*) &bpmCard, (Component*) &keyCard, (Component*) &dragZone })
    {
        const auto fin = c->getBounds();
        c->setBounds (fin.translated (0, off));
        c->setAlpha (0.0f);
        anim.animateComponent (c, fin, 1.0f, 420 + 90 * i, false, 1.0, 1.0);
        ++i;
    }
}

void KeyBpmEditor::showWelcome()
{
    welcomeScreen.setVisible (true);
    Desktop::getInstance().getAnimator().fadeOut (&loadingScreen, 400);
}

void KeyBpmEditor::enterMain()
{
    proc.introShown = true;
    Desktop::getInstance().getAnimator().fadeOut (&welcomeScreen, 420);
    startEntrance();
}

// ---------------------------------------------------------------- ระบบเดิม
void KeyBpmEditor::setBusy (bool b, const String& status)
{
    busy = b;
    fetchBtn.setEnabled (! b);
    browseBtn.setEnabled (! b);
    bar.setVisible (b);
    statusLabel.setColour (Label::textColourId, Theme::dim);
    statusLabel.setText (status, dontSendNotification);
    setMascot (b ? MascotState::Working : MascotState::Idle);
}

void KeyBpmEditor::refreshLabels()
{
    if (proc.bpm > 0)
    {
        bpmValue.setText (proc.bpm == std::round (proc.bpm) ? String ((int) proc.bpm) : String (proc.bpm, 1),
                          dontSendNotification);
        keyValue.setText (proc.keyName, dontSendNotification);
        camelotValue.setText ("Camelot " + proc.camelot + th ("   •   ความมั่นใจ ") + String ((int) (proc.keyScore * 100)) + "%",
                              dontSendNotification);
    }
    else
    {
        bpmValue.setText ("--", dontSendNotification);
        keyValue.setText ("--", dontSendNotification);
        camelotValue.setText ({}, dontSendNotification);
    }
    halfBtn.setEnabled (proc.bpm > 0);
    doubleBtn.setEnabled (proc.bpm > 0);
}

void KeyBpmEditor::scaleBpm (double f)
{
    if (proc.bpm <= 0) return;
    proc.bpm = std::round (proc.bpm * f * 10.0) / 10.0;
    refreshLabels();
    pop.start ({ &bpmValue });
}

void KeyBpmEditor::startJob (const String& rawInput)
{
    if (busy) return;

    const String input = rawInput.trim().trimCharactersAtStart ("\"").trimCharactersAtEnd ("\"");
    if (input.isEmpty())
    {
        statusLabel.setText (th ("ยังไม่ได้วางลิงก์"), dontSendNotification);
        return;
    }

    proc.lastUrl = input;
    setBusy (true, th ("กำลังเริ่ม..."));

    Thread::launch ([safe = SafePointer<KeyBpmEditor> (this), input]
    {
        auto post = [safe] (const String& s)
        {
            MessageManager::callAsync ([safe, s]
            {
                if (safe != nullptr) safe->statusLabel.setText (s, dontSendNotification);
            });
        };

        File file;
        String err;

        const File local (input);
        if (local.existsAsFile())
            file = local;
        else
        {
            auto d = Downloader::fetch (input, post);
            if (d.ok) file = d.file; else err = d.error;
        }

        AnalysisResult res;
        if (err.isEmpty())
        {
            post (String::fromUTF8 ("กำลังวิเคราะห์ BPM และคีย์..."));
            res = Analyzer::analyse (file);
            if (! res.ok) err = res.error;
        }

        MessageManager::callAsync ([safe, file, res, err]
        {
            if (safe != nullptr) safe->jobFinished (file, res, err);
        });
    });
}

void KeyBpmEditor::jobFinished (const File& file, const AnalysisResult& res, const String& error)
{
    if (error.isNotEmpty())
    {
        setBusy (false, error);
        statusLabel.setColour (Label::textColourId, Theme::red);
        setMascot (MascotState::Error, 3500);
        if (file.existsAsFile()) dragZone.setFile (file);   // วิเคราะห์พลาดก็ยังลากไฟล์ออกได้
        return;
    }

    proc.lastFile = file.getFullPathName();
    proc.bpm      = res.bpm;
    proc.keyName  = res.keyName;
    proc.camelot  = res.camelot;
    proc.keyScore = res.keyScore;

    dragZone.setFile (file);
    refreshLabels();
    setBusy (false, th ("เสร็จแล้ว ✓  ความยาว ") + String ((int) (res.durationSec / 60)) + ":"
                    + String ((int) res.durationSec % 60).paddedLeft ('0', 2));
    popValues();
    setMascot (MascotState::Success, 3000);
}
