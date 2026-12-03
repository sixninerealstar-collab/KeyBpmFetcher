#include "NeonUI.h"

using namespace juce;

namespace Neon
{
// ------------------------------------------------------------------ icons
void drawIcon (Graphics& g, Icon icon, Rectangle<float> b, Colour c)
{
    const float x = b.getX(), y = b.getY(), w = b.getWidth(), h = b.getHeight();
    auto P = [=] (float u, float v) { return Point<float> (x + u * w, y + v * h); };
    const float lw = jmax (1.4f, jmin (w, h) * 0.09f);
    const PathStrokeType stroke (lw, PathStrokeType::curved, PathStrokeType::rounded);
    g.setColour (c);

    switch (icon)
    {
        case Icon::Bars:
        {
            const float hs[] = { 0.45f, 0.85f, 0.6f, 1.0f };
            for (int i = 0; i < 4; ++i)
            {
                const float bw = 0.17f * w, bh = hs[i] * h, bx = x + (0.04f + 0.25f * (float) i) * w;
                g.fillRoundedRectangle (bx, y + h - bh, bw, bh, bw * 0.45f);
            }
            break;
        }
        case Icon::Link:
        {
            Path p;
            p.addRoundedRectangle (x + 0.02f * w, y + 0.34f * h, 0.58f * w, 0.32f * h, 0.16f * h);
            p.addRoundedRectangle (x + 0.40f * w, y + 0.34f * h, 0.58f * w, 0.32f * h, 0.16f * h);
            p.applyTransform (AffineTransform::rotation (-MathConstants<float>::pi * 0.25f, x + w * 0.5f, y + h * 0.5f));
            g.strokePath (p, stroke);
            break;
        }
        case Icon::Folder:
        {
            Path p;
            p.addRoundedRectangle (x, y + 0.22f * h, w, 0.68f * h, 0.12f * h);
            p.addRoundedRectangle (x, y + 0.08f * h, 0.42f * w, 0.26f * h, 0.08f * h);
            g.fillPath (p);
            break;
        }
        case Icon::List:
        {
            for (int i = 0; i < 3; ++i)
            {
                const float cy = y + (0.2f + 0.3f * (float) i) * h;
                g.fillEllipse (x + 0.03f * w, cy - 0.07f * w, 0.14f * w, 0.14f * w);
                g.fillRoundedRectangle (x + 0.30f * w, cy - 0.05f * h, 0.68f * w, 0.10f * h, 0.05f * h);
            }
            break;
        }
        case Icon::Note:
        {
            g.fillEllipse (x + 0.08f * w, y + 0.62f * h, 0.44f * w, 0.32f * h);
            g.fillRect (x + 0.44f * w, y + 0.10f * h, 0.10f * w, 0.70f * h);
            Path f;
            f.startNewSubPath (P (0.50f, 0.10f));
            f.cubicTo (P (0.72f, 0.18f), P (0.98f, 0.30f), P (0.86f, 0.58f));
            g.strokePath (f, PathStrokeType (jmax (1.6f, 0.11f * w), PathStrokeType::curved, PathStrokeType::rounded));
            break;
        }
        case Icon::Info:
        {
            g.drawEllipse (x + lw * 0.5f, y + lw * 0.5f, w - lw, h - lw, lw);
            g.fillEllipse (x + 0.46f * w, y + 0.22f * h, 0.08f * w, 0.08f * w);
            g.fillRoundedRectangle (x + 0.46f * w, y + 0.40f * h, 0.08f * w, 0.36f * h, 0.03f * w);
            break;
        }
        case Icon::Arrow:
        {
            Path p;
            p.startNewSubPath (P (0.06f, 0.5f));  p.lineTo (P (0.90f, 0.5f));
            p.startNewSubPath (P (0.58f, 0.18f)); p.lineTo (P (0.90f, 0.5f)); p.lineTo (P (0.58f, 0.82f));
            g.strokePath (p, PathStrokeType (jmax (1.8f, 0.10f * w), PathStrokeType::curved, PathStrokeType::rounded));
            break;
        }
        case Icon::Heart:
        {
            Path p;
            for (int i = 0; i <= 48; ++i)
            {
                const float t  = MathConstants<float>::twoPi * (float) i / 48.0f;
                const float hx = 16.0f * std::pow (std::sin (t), 3.0f);
                const float hy = -(13.0f * std::cos (t) - 5.0f * std::cos (2.0f * t)
                                   - 2.0f * std::cos (3.0f * t) - std::cos (4.0f * t));
                const auto q = P (0.5f + hx / 34.0f, 0.52f + hy / 34.0f);
                if (i == 0) p.startNewSubPath (q); else p.lineTo (q);
            }
            p.closeSubPath();
            g.strokePath (p, stroke);
            break;
        }
        case Icon::YouTube:
        {
            g.setColour (Colour (0xffff2a2a));
            g.fillRoundedRectangle (x, y + 0.2f * h, w, 0.6f * h, 0.2f * h);
            Path t;
            t.addTriangle (P (0.40f, 0.36f), P (0.40f, 0.64f), P (0.65f, 0.50f));
            g.setColour (Colours::white);
            g.fillPath (t);
            break;
        }
        case Icon::Spotify:
        {
            g.setGradientFill (ColourGradient (Colour (0xffc58bff), x, y, Colour (0xff7a3df0), x + w, y + h, false));
            g.fillEllipse (b);
            g.setColour (Colours::white);
            for (int i = 0; i < 3; ++i)
            {
                const float yy = 0.36f + 0.17f * (float) i, inset = 0.22f + 0.05f * (float) i;
                Path p;
                p.startNewSubPath (P (inset, yy + 0.05f));
                p.quadraticTo (P (0.5f, yy - 0.09f), P (1.0f - inset, yy + 0.05f));
                g.strokePath (p, PathStrokeType (jmax (1.6f, 0.07f * w), PathStrokeType::curved, PathStrokeType::rounded));
            }
            break;
        }
        case Icon::TikTok:
        {
            auto note = [&] (float dx, Colour col)
            {
                g.setColour (col);
                Path p;
                p.startNewSubPath (P (0.56f + dx, 0.12f)); p.lineTo (P (0.56f + dx, 0.66f));
                p.startNewSubPath (P (0.56f + dx, 0.12f));
                p.cubicTo (P (0.60f + dx, 0.30f), P (0.74f + dx, 0.34f), P (0.88f + dx, 0.34f));
                g.strokePath (p, PathStrokeType (jmax (2.0f, 0.12f * w), PathStrokeType::curved, PathStrokeType::rounded));
                g.drawEllipse (x + (0.22f + dx) * w, y + 0.56f * h, 0.34f * w, 0.30f * h, jmax (2.0f, 0.12f * w));
            };
            note (-0.035f, Colour (0xff25f4ee));
            note ( 0.035f, Colour (0xfffe2c55));
            note ( 0.0f,   Colours::white);
            break;
        }
    }
}

// ------------------------------------------------------------------ progress bar (ส้ม + ลายทางเคลื่อนที่)
void drawProgress (Graphics& g, Rectangle<float> r, double progress, double tSec)
{
    const float cr = r.getHeight() * 0.5f;
    g.setColour (Theme::bg0.brighter (0.06f));
    g.fillRoundedRectangle (r, cr);
    g.setColour (Theme::purple.withAlpha (0.85f));
    g.drawRoundedRectangle (r.reduced (0.75f), cr, 1.5f);

    const auto inner = r.reduced (r.getHeight() * 0.16f);
    Rectangle<float> fill;
    if (progress >= 0.0)
        fill = inner.withWidth (inner.getWidth() * (float) jlimit (0.0, 1.0, progress));
    else
    {
        const float bw = inner.getWidth() * 0.35f;
        const float pos = (float) (std::sin (tSec * 2.2) * 0.5 + 0.5) * (inner.getWidth() - bw);
        fill = Rectangle<float> (inner.getX() + pos, inner.getY(), bw, inner.getHeight());
    }
    if (fill.getWidth() < 2.0f) return;

    Graphics::ScopedSaveState ss (g);
    Path clip;
    clip.addRoundedRectangle (fill, fill.getHeight() * 0.5f);
    g.reduceClipRegion (clip);
    g.setGradientFill (ColourGradient (Theme::orangeHi, 0.0f, fill.getY(), Theme::orange, 0.0f, fill.getBottom(), false));
    g.fillRect (fill);

    const float step = fill.getHeight() * 1.1f;
    const float off  = std::fmod ((float) tSec * 26.0f, step * 2.0f);
    g.setColour (Colours::white.withAlpha (0.20f));
    for (float sx = fill.getX() - fill.getHeight() + off; sx < fill.getRight(); sx += step * 2.0f)
    {
        Path s;
        s.addQuadrilateral (sx, fill.getBottom(), sx + step, fill.getBottom(),
                            sx + step + fill.getHeight(), fill.getY(), sx + fill.getHeight(), fill.getY());
        g.fillPath (s);
    }
}

void drawHeartbeat (Graphics& g, float x0, float x1, float y, float amp, Colour c)
{
    const float w = x1 - x0;
    if (w < 6.0f) return;
    Path p;
    p.startNewSubPath (x0, y);
    if (w > amp * 4.0f)
    {
        const float mid = x0 + w * 0.78f;
        p.lineTo (mid - amp * 1.2f, y);
        p.lineTo (mid - amp * 0.6f, y - amp);
        p.lineTo (mid, y + amp * 0.9f);
        p.lineTo (mid + amp * 0.5f, y);
    }
    p.lineTo (x1, y);
    g.setGradientFill (ColourGradient (c.withAlpha (0.0f), x0, y, c, x0 + w * 0.7f, y, false));
    g.strokePath (p, PathStrokeType (2.2f, PathStrokeType::curved, PathStrokeType::rounded));
}

void drawCrown (Graphics& g, Rectangle<float> b, Colour c)
{
    const float x = b.getX(), y = b.getY(), w = b.getWidth(), h = b.getHeight();
    Path p;
    p.startNewSubPath (x, y + 0.85f * h);
    p.lineTo (x, y + 0.25f * h);
    p.lineTo (x + 0.27f * w, y + 0.55f * h);
    p.lineTo (x + 0.5f * w, y);
    p.lineTo (x + 0.73f * w, y + 0.55f * h);
    p.lineTo (x + w, y + 0.25f * h);
    p.lineTo (x + w, y + 0.85f * h);
    p.closeSubPath();
    g.setColour (c);
    g.strokePath (p, PathStrokeType (jmax (1.6f, w * 0.06f), PathStrokeType::curved, PathStrokeType::rounded));
}

// ------------------------------------------------------------------ พื้นหลังหลัก
void paintBase (Graphics& g, Rectangle<float> b)
{
    const float W = b.getWidth(), H = b.getHeight();
    g.setGradientFill (ColourGradient (Theme::bg1, b.getX(), b.getY(), Theme::bg0, b.getRight(), b.getBottom(), false));
    g.fillRect (b);

    auto glow = [&] (float cx, float cy, float rad, Colour c, float a)
    {
        g.setGradientFill (ColourGradient (c.withAlpha (a), cx, cy, c.withAlpha (0.0f), cx + rad, cy, true));
        g.fillRect (b);
    };
    glow (W * 0.10f, H * 0.08f, W * 0.55f, Theme::purple, 0.30f);
    glow (W * 0.96f, H * 1.00f, W * 0.45f, Theme::orange, 0.13f);
    glow (W * 0.70f, H * 0.30f, W * 0.30f, Theme::purpleLo, 0.18f);

    auto para = [&] (float x, float y, float w, float h, float skew, Colour c, float a)
    {
        Path p;
        p.addQuadrilateral (x + skew, y, x + w + skew, y, x + w, y + h, x, y + h);
        g.setColour (c.withAlpha (a));
        g.fillPath (p);
    };
    para (-0.03f * W, 0.00f * H, 0.16f * W, 0.36f * H, 0.10f * W, Theme::purple, 0.20f);
    para ( 0.10f * W, 0.00f * H, 0.05f * W, 0.20f * H, 0.06f * W, Theme::purple, 0.12f);
    para ( 0.90f * W, 0.60f * H, 0.14f * W, 0.45f * H, 0.08f * W, Theme::purple, 0.18f);
    para ( 0.80f * W, 0.78f * H, 0.05f * W, 0.25f * H, 0.05f * W, Theme::orange, 0.10f);

    const float stars[][3] = { { 0.05f, 0.58f, 6.0f }, { 0.93f, 0.40f, 5.0f }, { 0.47f, 0.06f, 5.0f },
                               { 0.88f, 0.93f, 6.0f }, { 0.20f, 0.92f, 4.0f }, { 0.64f, 0.10f, 4.0f } };
    int k = 0;
    for (auto& st : stars)
    {
        Path s;
        const float sz = st[2] * (W / 760.0f);
        s.addStar ({ st[0] * W, st[1] * H }, 4, sz * 0.25f, sz, 0.0f);
        g.setColour ((k++ % 2 == 0 ? Theme::orange : Theme::purple).withAlpha (0.7f));
        g.fillPath (s);
    }
}

// ------------------------------------------------------------------ โลโก้ข้อความ "Key BPM Fetcher"
float titleWidth (float size)
{
    const auto f = Theme::tahoma (size, true);
    return Theme::textWidth (f, "Key BPM") + size * 0.28f + Theme::textWidth (f, "Fetcher");
}

float drawTitle (Graphics& g, float x, float baselineY, float size)
{
    const auto f = Theme::tahoma (size, true);
    const float w1 = Theme::textWidth (f, "Key BPM");
    const float gap = size * 0.28f;
    Theme::fillGradientText (g, "Key BPM", f, x, baselineY, Colours::white, Theme::lavender);
    Theme::fillGradientText (g, "Fetcher", f, x + w1 + gap, baselineY, Theme::orangeHi, Theme::orange);
    return titleWidth (size);
}
} // namespace Neon

// ================================================================== LookAndFeel
NeonLookAndFeel::NeonLookAndFeel()
{
    setColour (TextButton::textColourOffId, Theme::text);
    setColour (TextButton::textColourOnId,  Theme::text);
    setColour (Label::textColourId, Theme::text);
    setColour (TextEditor::textColourId, Theme::text);
    setColour (TextEditor::highlightColourId, Theme::purple.withAlpha (0.45f));
    setColour (CaretComponent::caretColourId, Theme::orange);
}

Font NeonLookAndFeel::getTextButtonFont (TextButton&, int h)
{
    return Theme::tahoma (jmin (16.0f, (float) h * 0.42f), true);
}

void NeonLookAndFeel::drawButtonBackground (Graphics& g, Button& b, const Colour&, bool hi, bool down)
{
    auto r = b.getLocalBounds().toFloat().reduced (1.5f);
    if (down) r = r.reduced (1.5f);                       // เอฟเฟกต์กดปุ่ม
    const int style = (int) b.getProperties().getWithDefault ("style", 0);
    const float a = b.isEnabled() ? 1.0f : 0.4f;
    const float cr = jmin (12.0f, r.getHeight() * 0.3f);

    if (style == 1)
    {
        if (hi && ! down) { g.setColour (Theme::orange.withAlpha (0.35f * a)); g.fillRoundedRectangle (r.expanded (3.0f), cr + 3.0f); }
        g.setGradientFill (ColourGradient (Theme::orangeHi.withMultipliedAlpha (a), r.getX(), r.getY(),
                                           Theme::orange.withMultipliedAlpha (a), r.getX(), r.getBottom(), false));
        g.fillRoundedRectangle (r, cr);
    }
    else if (style == 2)
    {
        if (hi) { g.setColour (Theme::orange.withAlpha (0.30f * a)); g.fillRoundedRectangle (r.expanded (3.0f), cr + 3.0f); }
        g.setColour (Colour (0xff1a0f12).withAlpha (0.9f * a));
        g.fillRoundedRectangle (r, cr);
        g.setColour ((hi ? Theme::orangeHi : Theme::orange).withMultipliedAlpha (a));
        g.drawRoundedRectangle (r, cr, 2.0f);
    }
    else
    {
        g.setColour ((down ? Theme::card.darker (0.3f) : hi ? Theme::cardHi : Theme::card).withMultipliedAlpha (a));
        g.fillRoundedRectangle (r, cr);
        g.setColour ((hi ? Theme::purple : Theme::purple.withAlpha (0.35f)).withMultipliedAlpha (a));
        g.drawRoundedRectangle (r, cr, 1.3f);
    }
}

void NeonLookAndFeel::drawButtonText (Graphics& g, TextButton& b, bool, bool)
{
    const int style = (int) b.getProperties().getWithDefault ("style", 0);
    const int icon  = (int) b.getProperties().getWithDefault ("icon", 0);
    const auto f = getTextButtonFont (b, b.getHeight());
    const auto col = (style == 1 ? Colour (0xff1b1020) : style == 2 ? Theme::orangeHi : Theme::text)
                         .withMultipliedAlpha (b.isEnabled() ? 1.0f : 0.45f);
    g.setFont (f);
    g.setColour (col);

    auto area = b.getLocalBounds().reduced (6, 2);
    const auto t = b.getButtonText();
    if (icon > 0)
    {
        const float is = jmin ((float) area.getHeight() * 0.58f, 22.0f);
        const float tw = Theme::textWidth (f, t);
        const float total = is + 8.0f + tw;
        const float x0 = (float) area.getCentreX() - total * 0.5f;
        Neon::drawIcon (g, (Neon::Icon) (icon - 1), { x0, (float) area.getCentreY() - is * 0.5f, is, is }, col);
        g.drawText (t, Rectangle<float> (x0 + is + 8.0f, (float) area.getY(), tw + 6.0f, (float) area.getHeight()),
                    Justification::centredLeft, false);
    }
    else
        g.drawText (t, area, Justification::centred, true);
}

void NeonLookAndFeel::drawProgressBar (Graphics& g, ProgressBar&, int w, int h, double progress, const String&)
{
    Neon::drawProgress (g, Rectangle<float> (0.0f, 0.0f, (float) w, (float) h).reduced (1.0f), progress,
                        Time::getMillisecondCounterHiRes() * 0.001);
}

void NeonLookAndFeel::fillTextEditorBackground (Graphics& g, int w, int h, TextEditor&)
{
    g.setColour (Theme::card.darker (0.25f));
    g.fillRoundedRectangle (Rectangle<float> (0.0f, 0.0f, (float) w, (float) h).reduced (1.0f), 10.0f);
}

void NeonLookAndFeel::drawTextEditorOutline (Graphics& g, int w, int h, TextEditor& e)
{
    const bool focus = e.hasKeyboardFocus (true) && ! e.isReadOnly();
    g.setColour (focus ? Theme::orange : Theme::purple.withAlpha (0.4f));
    g.drawRoundedRectangle (Rectangle<float> (0.0f, 0.0f, (float) w, (float) h).reduced (1.0f), 10.0f, focus ? 1.8f : 1.2f);
}

void NeonLookAndFeel::drawCornerResizer (Graphics& g, int w, int h, bool over, bool dragging)
{
    g.setColour ((dragging || over ? Theme::orange : Theme::purple).withAlpha (0.8f));
    for (int i = 1; i <= 3; ++i)
    {
        const float o = (float) i * 4.0f;
        g.drawLine ((float) w - o, (float) h - 1.0f, (float) w - 1.0f, (float) h - o, 1.4f);
    }
}

// ================================================================== Card
void Card::paint (Graphics& g)
{
    const auto r = getLocalBounds().toFloat().reduced (1.0f);
    const float cr = 14.0f;
    g.setGradientFill (ColourGradient (Theme::card.brighter (0.05f), r.getX(), r.getY(),
                                       Theme::card.darker (0.25f), r.getX(), r.getBottom(), false));
    g.fillRoundedRectangle (r, cr);

    {
        Graphics::ScopedSaveState ss (g);
        Path clip;  clip.addRoundedRectangle (r, cr);
        g.reduceClipRegion (clip);
        const float cx = r.getX() + r.getWidth() * glowCentre.x, cy = r.getY() + r.getHeight() * glowCentre.y;
        g.setGradientFill (ColourGradient (glow.withAlpha (0.17f), cx, cy, glow.withAlpha (0.0f),
                                           cx + r.getWidth() * 0.55f, cy, true));
        g.fillRect (r);
    }

    g.setGradientFill (ColourGradient (Theme::purple.withAlpha (0.55f), r.getX(), r.getY(),
                                       Theme::purpleLo.withAlpha (0.25f), r.getRight(), r.getBottom(), false));
    g.drawRoundedRectangle (r, cr, 1.4f);

    if (! titleArea.isEmpty())
    {
        const float cy = (float) titleArea.getCentreY(), cx = (float) titleArea.getCentreX();
        const float half = titleTextW * 0.5f + 8.0f;
        const float lx0 = (float) titleArea.getX() + 4.0f, rx1 = (float) titleArea.getRight() - 4.0f;
        if (pulseOnRight)
        {
            g.setColour (Theme::purple.withAlpha (0.25f));
            g.drawLine (lx0, cy, cx - half, cy, 1.2f);
            Neon::drawHeartbeat (g, cx + half, rx1, cy, 6.0f, Theme::orange);
        }
        else
        {
            Neon::drawHeartbeat (g, lx0, cx - half, cy, 6.0f, Theme::orange);
            g.setColour (Theme::purple.withAlpha (0.25f));
            g.drawLine (cx + half, cy, rx1, cy, 1.2f);
        }
    }
}

// ================================================================== SpriteView
void SpriteView::paint (Graphics& g)
{
    if (! src.isValid()) return;

    const double t = (Time::getMillisecondCounterHiRes() - t0) * 0.001;
    const auto area = getLocalBounds().toFloat().reduced (margin * (float) jmin (getWidth(), getHeight()));
    if (area.isEmpty()) return;

    const float k = jmin (area.getWidth() / (float) src.getWidth(), area.getHeight() / (float) src.getHeight());
    const float w = (float) src.getWidth() * k, h = (float) src.getHeight() * k;
    float x = area.getCentreX() - w * 0.5f;
    if (align.testFlags (Justification::right))     x = area.getRight() - w;
    else if (align.testFlags (Justification::left)) x = area.getX();
    const float y = area.getBottom() - h;

    const float ps = g.getInternalContext().getPhysicalPixelScaleFactor();
    const int tw = jmax (1, roundToInt (w * ps)), thh = jmax (1, roundToInt (h * ps));
    if (scaled.getWidth() != tw || scaled.getHeight() != thh)
        scaled = src.rescaled (tw, thh, Graphics::highResamplingQuality);

    const float twoPi = MathConstants<float>::twoPi;
    const float tt = (float) t;
    float dx = 0.0f, dy = 0.0f, ang = 0.0f, sx = 1.0f, sy = 1.0f;
    switch (motion)
    {
        case Motion::Still:  break;
        case Motion::Bob:
            sy = 1.0f + std::sin (tt * twoPi * 0.45f) * 0.012f;
            if (! flush) dy = std::sin (tt * twoPi * 0.45f) * h * 0.015f;
            break;
        case Motion::Sway:
            ang = std::sin (tt * twoPi * 0.9f) * 0.05f;
            sy = 1.0f + std::sin (tt * twoPi * 1.8f) * 0.01f;
            break;
        case Motion::Bounce:
        {
            const float ph = std::abs (std::sin (tt * twoPi * 0.8f));
            dy = -ph * h * 0.08f;
            sy = 1.0f - (1.0f - ph) * 0.03f;  sx = 1.0f + (1.0f - ph) * 0.02f;
            break;
        }
        case Motion::Shake:
            dx = std::sin (tt * twoPi * 9.0f) * w * 0.015f;
            ang = std::sin (tt * twoPi * 9.0f) * 0.02f;
            break;
        case Motion::Beat:                                  // ขยับหัวตามจังหวะ ~120 BPM
        {
            const float ph = std::fmod (tt * 2.0f, 1.0f);
            const float pulse = std::exp (-ph * 5.0f);
            if (! flush) dy = -pulse * h * 0.03f;
            sy = 1.0f + pulse * 0.012f;
            ang = std::sin (tt * twoPi) * 0.025f;
            break;
        }
    }

    const float px = x + w * 0.5f, py = y + h;
    {
        Graphics::ScopedSaveState ss (g);
        g.addTransform (AffineTransform::scale (sx, sy, px, py)
                            .followedBy (AffineTransform::rotation (ang, px, py))
                            .translated (dx, dy));
        g.drawImage (scaled, Rectangle<float> (x, y, w, h));
    }
    if (badge != Badge::None) paintBadge (g, t, { x, y, w, h });
}

void SpriteView::paintBadge (Graphics& g, double t, Rectangle<float> r)
{
    const float m = jmin (r.getWidth(), r.getHeight());
    const float tt = (float) t;

    switch (badge)
    {
        case Badge::Sparkle:
        {
            const float pos[][2] = { { 0.10f, 0.22f }, { 0.90f, 0.20f }, { 0.52f, 0.04f } };
            for (int i = 0; i < 3; ++i)
            {
                const float sz = m * 0.10f * (0.6f + 0.4f * std::sin (tt * 5.0f + (float) i * 2.0f));
                Path s;
                s.addStar ({ r.getX() + pos[i][0] * r.getWidth(), r.getY() + pos[i][1] * r.getHeight() }, 4, sz * 0.25f, sz, 0.0f);
                g.setColour ((i % 2 == 0 ? Theme::orangeHi : Theme::lavender).withAlpha (0.95f));
                g.fillPath (s);
            }
            break;
        }
        case Badge::Zzz:
        {
            for (int i = 0; i < 3; ++i)
            {
                const float ph = std::fmod (tt * 0.5f + (float) i / 3.0f, 1.0f);
                const float sz = m * (0.10f + 0.07f * ph);
                const float zx = r.getRight() - r.getWidth() * 0.28f + ph * m * 0.12f;
                const float zy = r.getY() + r.getHeight() * 0.40f - ph * r.getHeight() * 0.38f;
                g.setColour (Theme::lavender.withAlpha (std::sin (ph * MathConstants<float>::pi)));
                g.setFont (Theme::tahoma (sz * 1.6f, true));
                g.drawText ("Z", Rectangle<float> (zx, zy, sz * 2.0f, sz * 2.0f), Justification::centred, false);
            }
            break;
        }
        case Badge::Alert:
        {
            const float sc = 1.0f + 0.08f * std::sin (tt * 10.0f);
            const float sz = m * 0.26f * sc;
            Rectangle<float> bub (r.getX() + r.getWidth() * 0.02f, r.getY() + r.getHeight() * 0.02f, sz, sz);
            g.setGradientFill (ColourGradient (Theme::red.brighter (0.2f), bub.getX(), bub.getY(),
                                               Theme::red.darker (0.3f), bub.getX(), bub.getBottom(), false));
            g.fillRoundedRectangle (bub, sz * 0.3f);
            g.setColour (Colours::white);
            g.setFont (Theme::tahoma (sz * 0.8f, true));
            g.drawText ("!", bub, Justification::centred, false);
            break;
        }
        case Badge::Notes:
        {
            for (int i = 0; i < 3; ++i)
            {
                const float ph = std::fmod (tt * 0.45f + (float) i / 3.0f, 1.0f);
                const float sz = m * 0.13f;
                const float nx = r.getX() + r.getWidth() * (0.80f + 0.07f * std::sin (ph * 6.0f + (float) i));
                const float ny = r.getY() + r.getHeight() * (0.40f - 0.34f * ph);
                Neon::drawIcon (g, Neon::Icon::Note, { nx, ny, sz, sz },
                                (i % 2 == 0 ? Theme::orange : Theme::lavender).withAlpha (std::sin (ph * MathConstants<float>::pi)));
            }
            break;
        }
        case Badge::None: break;
    }
}

// ================================================================== EqualizerBars
void EqualizerBars::paint (Graphics& g)
{
    const double t = Time::getMillisecondCounterHiRes() * 0.001;
    const auto b = getLocalBounds().toFloat();
    const float step = b.getWidth() / (float) bars;
    for (int i = 0; i < bars; ++i)
    {
        const float env = 0.55f + 0.45f * std::sin ((float) i * 0.35f);
        const float v = 0.2f + 0.8f * std::abs (std::sin ((float) t * (1.6f + 0.13f * (float) (i % 5)) + (float) i * 0.7f));
        const float bh = b.getHeight() * v * env;
        g.setGradientFill (ColourGradient (Theme::purple.withAlpha (0.65f), 0.0f, b.getBottom() - bh,
                                           Theme::purpleLo.withAlpha (0.25f), 0.0f, b.getBottom(), false));
        g.fillRoundedRectangle (b.getX() + (float) i * step + step * 0.2f, b.getBottom() - bh, step * 0.6f, bh, step * 0.25f);
    }
}
