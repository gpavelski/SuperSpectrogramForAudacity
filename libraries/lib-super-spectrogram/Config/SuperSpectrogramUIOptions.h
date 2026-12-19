/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramUIOptions.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <string>
#include <vector>

#include "Config/SuperSpectrogramConfig.h"

template<typename T>
struct SuperSpectrogramOption
{
    std::string label;
    T value;
};

class SuperSpectrogramUIOptions
{
public:
    // Option lists

    static const std::vector<SuperSpectrogramOption<int>>&
        NoiseFloorOptions();

    static const std::vector<SuperSpectrogramOption<int>>&
        DetailLevelOptions();

    static const std::vector<SuperSpectrogramOption<std::string>>&
        ColormapOptions();

    static const std::vector<SuperSpectrogramOption<
        SuperSpectrogramConfig::NoteNaming>>&
        NoteNamingOptions();

    static const std::vector<SuperSpectrogramOption<
        SuperSpectrogramConfig::TimeTickMode>>&
        TimeTickOptions();

    // Default values

    static int DefaultNoiseFloor();
    static int DefaultDetailLevel();

    static std::string DefaultColormap();

    static SuperSpectrogramConfig::NoteNaming
        DefaultNoteNaming();

    static SuperSpectrogramConfig::TimeTickMode
        DefaultTimeTick();
};
