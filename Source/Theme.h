#pragma once
#include <juce_gui_basics/juce_gui_basics.h>

namespace Theme
{
    inline const juce::Colour bg0      { 0xff0a0810 };
    inline const juce::Colour bg1      { 0xff17122a };
    inline const juce::Colour card     { 0xff1b1626 };
    inline const juce::Colour cardHi   { 0xff2a2140 };
    inline const juce::Colour purple   { 0xff9b5cff };
    inline const juce::Colour purpleLo { 0xff5b2fd6 };
    inline const juce::Colour orange   { 0xffff8a3d };
    inline const juce::Colour orangeHi { 0xffffb25e };
    inline const juce::Colour text     { 0xfff2ecff };
    inline const juce::Colour lavender { 0xffd9c8ff };
    inline const juce::Colour dim      { 0xff9d93b8 };
    inline const juce::Colour red      { 0xffff5a5f };

    inline juce::Font tahoma (float h, bool bold = false)
    {
        return juce::Font (juce::FontOptions ("Tahoma", h, bold ? juce::Font::bold : juce::Font::plain));
    }

    inline juce::String th (const char* s) { return juce::String::fromUTF8 (s); }

    inline float textWidth (const juce::Font& f, const juce::String& s)
    {
        juce::GlyphArrangement ga;
        ga.addLineOfText (f, s, 0.0f, 0.0f);
        return ga.getBoundingBox (0, -1, true).getWidth();
    }

    // วาดตัวอักษรไล่สี + เอียง (Tahoma ไม่มีตัวเอียงจริง เลยเอียงเองด้วย shear)
    inline void fillGradientText (juce::Graphics& g, const juce::String& s, const juce::Font& f,
                                  float x, float baselineY, juce::Colour top, juce::Colour bottom,
                                  float slant = 0.2f)
    {
        juce::GlyphArrangement ga;
        ga.addLineOfText (f, s, x, baselineY);
        juce::Path p;
        ga.createPath (p);
        if (slant != 0.0f)
            p.applyTransform (juce::AffineTransform::translation (-x, -baselineY)
                                  .followedBy (juce::AffineTransform::shear (-slant, 0.0f))
                                  .followedBy (juce::AffineTransform::translation (x, baselineY)));
        const auto b = p.getBounds();
        g.setGradientFill (juce::ColourGradient (top, b.getX(), b.getY(), bottom, b.getX(), b.getBottom(), false));
        g.fillPath (p);
    }
}
