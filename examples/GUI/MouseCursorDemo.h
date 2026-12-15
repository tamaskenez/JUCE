/*
  ==============================================================================

   This file is part of the JUCE framework examples.
   Copyright (c) Raw Material Software Limited

   The code included in this file is provided under the terms of the ISC license
   http://www.isc.org/downloads/software-support-policy/isc-license. Permission
   to use, copy, modify, and/or distribute this software for any purpose with or
   without fee is hereby granted provided that the above copyright notice and
   this permission notice appear in all copies.

   THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
   REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
   AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
   INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
   LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
   OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
   PERFORMANCE OF THIS SOFTWARE.

  ==============================================================================
*/

/*******************************************************************************
 The block below describes the properties of this PIP. A PIP is a short snippet
 of code that can be read by the Projucer and used to generate a JUCE project.

 BEGIN_JUCE_PIP_METADATA

 name:             MouseCursorDemo
 version:          1.0.0
 vendor:           JUCE
 website:          http://juce.com
 description:      Shows the standard mouse cursors.

 dependencies:     juce_core, juce_data_structures, juce_events, juce_graphics,
                   juce_gui_basics
 exporters:        xcode_mac, vs2022, vs2026, linux_make

 moduleFlags:      JUCE_STRICT_REFCOUNTEDPOINTER=1

 type:             Component
 mainClass:        MouseCursorDemo

 useLocalCopy:     1

 END_JUCE_PIP_METADATA

*******************************************************************************/

#pragma once

#include "../Assets/DemoUtilities.h"

//==============================================================================
/*  One tile for each of MouseCursor's standard cursor types: hovering over a tile
    shows its cursor. The strip at the bottom of each tile goes from black to white,
    to check that the cursor can be seen on both.
*/
class MouseCursorDemo final : public Component
{
public:
    MouseCursorDemo()
    {
        for (int i = 0; i < MouseCursor::NumStandardCursorTypes; ++i)
            content.addAndMakeVisible (tiles.add (new Tile ((MouseCursor::StandardCursorType) i)));

        addAndMakeVisible (viewport);
        viewport.setViewedComponent (&content, false);
        viewport.setScrollBarsShown (true, false);

        setSize (720, 560);
    }

    void paint (Graphics& g) override
    {
        g.fillAll (getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::windowBackground));
    }

    void resized() override
    {
        viewport.setBounds (getLocalBounds());

        constexpr int margin = 8, tileWidth = 220, tileHeight = 64;
        const auto width = viewport.getMaximumVisibleWidth();
        const auto columns = jmax (1, (width - margin) / (tileWidth + margin));
        const auto actualTileWidth = (width - margin) / columns - margin;
        const auto rows = (tiles.size() + columns - 1) / columns;

        content.setSize (width, margin + rows * (tileHeight + margin));

        for (int i = 0; i < tiles.size(); ++i)
            tiles[i]->setBounds (margin + (i % columns) * (actualTileWidth + margin),
                                 margin + (i / columns) * (tileHeight + margin),
                                 actualTileWidth,
                                 tileHeight);
    }

private:
    //==============================================================================
    class Tile final : public Component
    {
    public:
        explicit Tile (MouseCursor::StandardCursorType typeIn)
            : type (typeIn)
        {
            setMouseCursor (type);
        }

        void paint (Graphics& g) override
        {
            auto bounds = getLocalBounds().toFloat().reduced (0.5f);

            g.setColour (getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::widgetBackground)
                           .withMultipliedBrightness (isMouseOver() ? 1.3f : 1.0f));
            g.fillRoundedRectangle (bounds, 4.0f);

            g.setColour (getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::outline));
            g.drawRoundedRectangle (bounds, 4.0f, 1.0f);

            auto area = getLocalBounds().reduced (6);
            auto strip = area.removeFromBottom (14).toFloat();

            g.setColour (getUIColourIfAvailable (LookAndFeel_V4::ColourScheme::UIColour::defaultText));
            g.setFont (FontOptions (15.0f));
            g.drawText (getName (type), area, Justification::centred, true);

            g.setGradientFill (ColourGradient::horizontal (Colours::black, strip.getX(),
                                                           Colours::white, strip.getRight()));
            g.fillRect (strip);
        }

        void mouseEnter (const MouseEvent&) override  { repaint(); }
        void mouseExit (const MouseEvent&) override   { repaint(); }

    private:
        static String getName (MouseCursor::StandardCursorType t)
        {
            switch (t)
            {
                case MouseCursor::ParentCursor:                  return "ParentCursor";
                case MouseCursor::NoCursor:                      return "NoCursor";
                case MouseCursor::NormalCursor:                  return "NormalCursor";
                case MouseCursor::WaitCursor:                    return "WaitCursor";
                case MouseCursor::IBeamCursor:                   return "IBeamCursor";
                case MouseCursor::CrosshairCursor:               return "CrosshairCursor";
                case MouseCursor::CopyingCursor:                 return "CopyingCursor";
                case MouseCursor::PointingHandCursor:            return "PointingHandCursor";
                case MouseCursor::DraggingHandCursor:            return "DraggingHandCursor";
                case MouseCursor::LeftRightResizeCursor:         return "LeftRightResizeCursor";
                case MouseCursor::UpDownResizeCursor:            return "UpDownResizeCursor";
                case MouseCursor::UpDownLeftRightResizeCursor:   return "UpDownLeftRightResizeCursor";
                case MouseCursor::TopEdgeResizeCursor:           return "TopEdgeResizeCursor";
                case MouseCursor::BottomEdgeResizeCursor:        return "BottomEdgeResizeCursor";
                case MouseCursor::LeftEdgeResizeCursor:          return "LeftEdgeResizeCursor";
                case MouseCursor::RightEdgeResizeCursor:         return "RightEdgeResizeCursor";
                case MouseCursor::TopLeftCornerResizeCursor:     return "TopLeftCornerResizeCursor";
                case MouseCursor::TopRightCornerResizeCursor:    return "TopRightCornerResizeCursor";
                case MouseCursor::BottomLeftCornerResizeCursor:  return "BottomLeftCornerResizeCursor";
                case MouseCursor::BottomRightCornerResizeCursor: return "BottomRightCornerResizeCursor";
                case MouseCursor::VerticalIBeamCursor:           return "VerticalIBeamCursor";
                case MouseCursor::NumStandardCursorTypes:        break;
            }

            return {};
        }

        const MouseCursor::StandardCursorType type;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Tile)
    };

    //==============================================================================
    Component content;
    Viewport viewport;
    OwnedArray<Tile> tiles;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MouseCursorDemo)
};
