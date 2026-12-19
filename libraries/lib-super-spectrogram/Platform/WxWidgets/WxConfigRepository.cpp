/**********************************************************************

  Audacity: A Digital Audio Editor

  WxConfigRepository.cpp

  Guilherme Pavelski

**********************************************************************/

#include "Platform/WxWidgets/WxConfigRepository.h"

#include <wx/config.h>

#include "Platform/WxWidgets/WxStringUtils.h"

namespace
{
   // --------------------------------------------------------
   // Configuration validation
   // --------------------------------------------------------

   bool IsValidNoteNaming(long value)
   {
      switch (value)
      {
         case static_cast<long>(
         SuperSpectrogramConfig::NoteNaming::Sharps):
            case static_cast<long>(
            SuperSpectrogramConfig::NoteNaming::Flats):
               case static_cast<long>(
               SuperSpectrogramConfig::NoteNaming::Mixed):
                  return true;

               default:
                  return false;
      }
   }

   bool IsValidTimeTickMode(long value)
   {
      switch (value)
      {
         case static_cast<long>(
         SuperSpectrogramConfig::TimeTickMode::None):
            case static_cast<long>(
            SuperSpectrogramConfig::TimeTickMode::Seconds):
               case static_cast<long>(
               SuperSpectrogramConfig::TimeTickMode::Samples):
                  return true;

               default:
                  return false;
      }
   }

   bool IsValidWindowSize(long width, long height)
   {
      constexpr long kMinWidth = 1;
      constexpr long kMinHeight = 1;

      constexpr long kMaxWidth = 16384;
      constexpr long kMaxHeight = 16384;

      return width >= kMinWidth &&
         height >= kMinHeight &&
         width <= kMaxWidth &&
         height <= kMaxHeight;
   }

   bool IsValidWindowPosition(long x, long y)
   {
      constexpr long kMaxCoordinate = 100000;

      return x >= -kMaxCoordinate &&
         x <= kMaxCoordinate &&
         y >= -kMaxCoordinate &&
         y <= kMaxCoordinate;
   }
}

// ============================================================
// Load
// ============================================================

SuperSpectrogramConfig WxConfigRepository::Load()
{
   // Start with application defaults.
   SuperSpectrogramConfig config;

   wxConfigBase* cfg = wxConfigBase::Get(false);

   if (!cfg)
      return config;

   // Preserve the previous configuration path.
   const wxString previousPath = cfg->GetPath();

   cfg->SetPath(kConfigPath);

   long value = 0;

   // --------------------------------------------------------
   // General settings
   // --------------------------------------------------------

   if (cfg->Read("NoiseFloor", &value))
      config.noiseFloor = static_cast<int>(value);

   if (cfg->Read("HighestNote", &value))
      config.detailLevel = static_cast<int>(value);

   wxString colormap;

   if (cfg->Read("Colormap", &colormap))
   {
      config.colormapId =
         WxStringUtils::ToUtf8(colormap);
   }

   // --------------------------------------------------------
   // Note naming
   // --------------------------------------------------------

   if (cfg->Read("NoteNaming", &value))
   {
      if (IsValidNoteNaming(value))
      {
         config.noteNaming =
            static_cast<SuperSpectrogramConfig::NoteNaming>(
               value
               );
      }
   }

   // --------------------------------------------------------
   // Note lines
   // --------------------------------------------------------

   cfg->Read(
      "ShowNoteLines",
      &config.showNoteLines
   );

   // --------------------------------------------------------
   // Time tick mode
   // --------------------------------------------------------

   if (cfg->Read("TimeTickMode", &value))
   {
      if (IsValidTimeTickMode(value))
      {
         config.timeTickMode =
            static_cast<SuperSpectrogramConfig::TimeTickMode>(
               value
               );
      }
   }

   // --------------------------------------------------------
   // Window geometry
   // --------------------------------------------------------

   long w = 0;
   long h = 0;

   const bool hasWidth =
      cfg->Read("Width", &w);

   const bool hasHeight =
      cfg->Read("Height", &h);

   if (hasWidth && hasHeight &&
      IsValidWindowSize(w, h))
   {
      config.window.width = static_cast<int>(w);
      config.window.height = static_cast<int>(h);
      config.window.valid = true;
   }

   // --------------------------------------------------------
   // Window position
   // --------------------------------------------------------

   long x = -1;
   long y = -1;

   const bool hasPosX =
      cfg->Read("PosX", &x);

   const bool hasPosY =
      cfg->Read("PosY", &y);

   if (hasPosX && hasPosY &&
      IsValidWindowPosition(x, y))
   {
      config.window.posX = static_cast<int>(x);
      config.window.posY = static_cast<int>(y);
   }

   // Restore the previous configuration path.
   cfg->SetPath(previousPath);

   return config;
}


// ============================================================
// Save
// ============================================================

void WxConfigRepository::Save(
   const SuperSpectrogramConfig& config
)
{
   wxConfigBase* cfg = wxConfigBase::Get(false);

   if (!cfg)
      return;

   const wxString previousPath = cfg->GetPath();

   cfg->SetPath(kConfigPath);

   // --------------------------------------------------------
   // General settings
   // --------------------------------------------------------

   cfg->Write(
      "NoiseFloor",
      static_cast<long>(config.noiseFloor)
   );

   cfg->Write(
      "HighestNote",
      static_cast<long>(config.detailLevel)
   );

   cfg->Write(
      "Colormap",
      WxStringUtils::FromUtf8(config.colormapId)
   );

   // --------------------------------------------------------
   // Note naming
   // --------------------------------------------------------

   cfg->Write(
      "NoteNaming",
      static_cast<long>(config.noteNaming)
   );

   // --------------------------------------------------------
   // Note lines
   // --------------------------------------------------------

   cfg->Write(
      "ShowNoteLines",
      config.showNoteLines
   );

   // --------------------------------------------------------
   // Time tick mode
   // --------------------------------------------------------

   cfg->Write(
      "TimeTickMode",
      static_cast<long>(config.timeTickMode)
   );

   // --------------------------------------------------------
   // Window geometry
   // --------------------------------------------------------

   if (config.window.valid &&
      IsValidWindowSize(
         config.window.width,
         config.window.height))
   {
      cfg->Write(
         "Width",
         static_cast<long>(config.window.width)
      );

      cfg->Write(
         "Height",
         static_cast<long>(config.window.height)
      );
   }

   if (IsValidWindowPosition(
      config.window.posX,
      config.window.posY))
   {
      cfg->Write(
         "PosX",
         static_cast<long>(config.window.posX)
      );

      cfg->Write(
         "PosY",
         static_cast<long>(config.window.posY)
      );
   }

   cfg->Flush();

   cfg->SetPath(previousPath);
}
