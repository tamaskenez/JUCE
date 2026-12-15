/*
  ==============================================================================

   This file is part of the JUCE framework.
   Copyright (c) Raw Material Software Limited

   JUCE is an open source framework subject to commercial or open source
   licensing.

   By downloading, installing, or using the JUCE framework, or combining the
   JUCE framework with any other source code, object code, content or any other
   copyrightable work, you agree to the terms of the JUCE End User Licence
   Agreement, and all incorporated terms including the JUCE Privacy Policy and
   the JUCE Website Terms of Service, as applicable, which will bind you. If you
   do not agree to the terms of these agreements, we will not license the JUCE
   framework to you, and you must discontinue the installation or download
   process and cease use of the JUCE framework.

   JUCE End User Licence Agreement: https://juce.com/legal/juce-9-licence/
   JUCE Privacy Policy: https://juce.com/juce-privacy-policy
   JUCE Website Terms of Service: https://juce.com/juce-website-terms-of-service/

   Or:

   You may also use this code under the terms of the AGPLv3:
   https://www.gnu.org/licenses/agpl-3.0.en.html

   THE JUCE FRAMEWORK IS PROVIDED "AS IS" WITHOUT ANY WARRANTY, AND ALL
   WARRANTIES, WHETHER EXPRESSED OR IMPLIED, INCLUDING WARRANTY OF
   MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE, ARE DISCLAIMED.

  ==============================================================================
*/

namespace juce::detail
{

/*  Draws an I-beam cursor: black, with a white outline so that it shows on any background. It's drawn at the cursor's
    physical size in pixels, with whole-pixel line widths, so that it stays sharp at any scale.

    For the platforms whose own I-beam is missing or unsuitable: Windows' is drawn by inverting the pixels below it,
    and X11's cursor font has no vertical one.
*/
struct IBeamCursorImage
{
    Image image;
    Point<int> hotspot;

    /*  size: the cursor's width and height in physical pixels, e.g. 32 for a 100% scale on Windows.
        vertical: false for the I-beam of horizontal text (a vertical stem), true for that of vertical text.
    */
    static IBeamCursorImage create (int size, bool vertical)
    {
        size = jmax (16, size);

        const auto lineWidth = jmax (1, roundToInt ((float) size / 32.0f));
        const auto outline = lineWidth;
        const auto height = roundToInt ((float) size * 0.53f);
        const auto serifWidth = jmax (2, roundToInt ((float) size * 0.1f));

        const auto stemX = (size - lineWidth) / 2;
        const auto top = (size - height) / 2;
        const auto bottom = top + height;

        // Drawn for horizontal text, and mirrored across the diagonal (that's a rotation, for a symmetric I-beam)
        // for vertical text.
        const auto place = [vertical] (Rectangle<int> r)
        {
            return vertical ? Rectangle<int> (r.getY(), r.getX(), r.getHeight(), r.getWidth()) : r;
        };

        const std::array<Rectangle<int>, 3> parts {
            Rectangle<int> (stemX, top, lineWidth, height),
            Rectangle<int> (stemX - serifWidth, top, 2 * serifWidth + lineWidth, lineWidth),
            Rectangle<int> (stemX - serifWidth, bottom - lineWidth, 2 * serifWidth + lineWidth, lineWidth),
        };

        Image image (Image::ARGB, size, size, true);

        {
            Graphics g (image);

            g.setColour (Colours::white);
            for (const auto& r : parts)
                g.fillRect (place (r.expanded (outline)));

            g.setColour (Colours::black);
            for (const auto& r : parts)
                g.fillRect (place (r));
        }

        const Point<int> hotspot { stemX + lineWidth / 2, size / 2 };
        return { image, vertical ? Point<int> (hotspot.y, hotspot.x) : hotspot };
    }
};

} // namespace juce::detail
