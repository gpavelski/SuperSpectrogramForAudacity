/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramConfig.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <string>

#include "Config/SuperSpectrogramConstants.h"

class SuperSpectrogramConfig
{
public:

    enum class NoteNaming
    {
        Sharps,
        Flats,
        Mixed
    };

    enum class TimeTickMode
    {
        None,
        Seconds,
        Samples
    };

    int noiseFloor = -70;
    int detailLevel = 7;

    std::string colormapId = "jet";

    NoteNaming noteNaming = NoteNaming::Mixed;
    bool showNoteLines = true;

    TimeTickMode timeTickMode = TimeTickMode::Seconds;

    struct WindowGeometry
    {
       int width = SuperSpectrogramConstants::UI::kDefaultWidth;
       int height = SuperSpectrogramConstants::UI::kDefaultHeight;

       int posX = -1;
       int posY = -1;

       bool valid = false;

       bool operator==(const WindowGeometry& other) const
       {
          return width == other.width
             && height == other.height
             && posX == other.posX
             && posY == other.posY
             && valid == other.valid;
       }
    };

    bool operator==(const SuperSpectrogramConfig& other) const
    {
       return noiseFloor == other.noiseFloor
          && detailLevel == other.detailLevel
          && colormapId == other.colormapId
          && noteNaming == other.noteNaming
          && showNoteLines == other.showNoteLines
          && timeTickMode == other.timeTickMode
          && window == other.window;
    }

    bool operator!=(const SuperSpectrogramConfig& other) const
    {
       return !(*this == other);
    }

    WindowGeometry window;
};
