/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramUIOptions.cpp

  Guilherme Pavelski

**********************************************************************/


#include "Config/SuperSpectrogramUIOptions.h"

#include "Colormap/SuperSpectrogramColormapRegistry.h"

namespace
{
    // ---------------------------------------------------------
    // Noise floor
    // ---------------------------------------------------------

    const std::vector<SuperSpectrogramOption<int>>
        kNoiseFloorOptions{
            { "-120 dB", -120 },
            { "-100 dB", -100 },
            {  "-85 dB",  -85 },
            {  "-70 dB",  -70 },
            {  "-55 dB",  -55 }
        };

    constexpr int kDefaultNoiseFloor = -70;


    // ---------------------------------------------------------
    // Detail level / highest note
    // ---------------------------------------------------------

    const std::vector<SuperSpectrogramOption<int>>
        kDetailLevelOptions{
            { "C4", 4 },
            { "C5", 5 },
            { "C6", 6 },
            { "C7", 7 },
            { "C8", 8 }
        };

    constexpr int kDefaultDetailLevel = 7;


    // ---------------------------------------------------------
    // Note naming
    // ---------------------------------------------------------

    const std::vector<SuperSpectrogramOption<
        SuperSpectrogramConfig::NoteNaming>>
        kNoteNamingOptions{
            { "Sharps (C#)", SuperSpectrogramConfig::NoteNaming::Sharps },
            { "Flats (Db)",  SuperSpectrogramConfig::NoteNaming::Flats },
            { "Mixed",       SuperSpectrogramConfig::NoteNaming::Mixed }
        };

    constexpr auto kDefaultNoteNaming =
        SuperSpectrogramConfig::NoteNaming::Mixed;


    // ---------------------------------------------------------
    // Time tick mode
    // ---------------------------------------------------------

    const std::vector<SuperSpectrogramOption<
        SuperSpectrogramConfig::TimeTickMode>>
        kTimeTickOptions{
            { "Seconds", SuperSpectrogramConfig::TimeTickMode::Seconds },
            { "Samples", SuperSpectrogramConfig::TimeTickMode::Samples },
            { "None",    SuperSpectrogramConfig::TimeTickMode::None }
        };

    constexpr auto kDefaultTimeTick =
        SuperSpectrogramConfig::TimeTickMode::Seconds;


    // ---------------------------------------------------------
    // Default colormap
    // ---------------------------------------------------------

    constexpr char kDefaultColormap[] = "jet";
}


// ------------------------------------------------------------
// Noise floor
// ------------------------------------------------------------

const std::vector<SuperSpectrogramOption<int>>&
SuperSpectrogramUIOptions::NoiseFloorOptions()
{
    return kNoiseFloorOptions;
}

int SuperSpectrogramUIOptions::DefaultNoiseFloor()
{
    return kDefaultNoiseFloor;
}


// ------------------------------------------------------------
// Detail level
// ------------------------------------------------------------

const std::vector<SuperSpectrogramOption<int>>&
SuperSpectrogramUIOptions::DetailLevelOptions()
{
    return kDetailLevelOptions;
}

int SuperSpectrogramUIOptions::DefaultDetailLevel()
{
    return kDefaultDetailLevel;
}


// ------------------------------------------------------------
// Colormap
// ------------------------------------------------------------

const std::vector<SuperSpectrogramOption<std::string>>&
SuperSpectrogramUIOptions::ColormapOptions()
{
    static const auto options = []()
    {
        std::vector<SuperSpectrogramOption<std::string>> result;

        const auto& entries =
            SuperSpectrogramColormapRegistry::Instance().GetEntries();

        for (const auto& entry : entries)
        {
            result.push_back({
                entry.displayName,
                entry.id
            });
        }

        return result;
    }();

    return options;
}

std::string SuperSpectrogramUIOptions::DefaultColormap()
{
    return kDefaultColormap;
}


// ------------------------------------------------------------
// Note naming
// ------------------------------------------------------------

const std::vector<SuperSpectrogramOption<
    SuperSpectrogramConfig::NoteNaming>>&
SuperSpectrogramUIOptions::NoteNamingOptions()
{
    return kNoteNamingOptions;
}

SuperSpectrogramConfig::NoteNaming
SuperSpectrogramUIOptions::DefaultNoteNaming()
{
    return kDefaultNoteNaming;
}


// ------------------------------------------------------------
// Time tick mode
// ------------------------------------------------------------

const std::vector<SuperSpectrogramOption<
    SuperSpectrogramConfig::TimeTickMode>>&
SuperSpectrogramUIOptions::TimeTickOptions()
{
    return kTimeTickOptions;
}

SuperSpectrogramConfig::TimeTickMode
SuperSpectrogramUIOptions::DefaultTimeTick()
{
    return kDefaultTimeTick;
}
