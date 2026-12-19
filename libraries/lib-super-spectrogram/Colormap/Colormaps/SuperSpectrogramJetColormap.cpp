/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramJetColormap.cpp

  Guilherme Pavelski

*******************************************************************/

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>

#include "Colormap/SuperSpectrogramColormap.h"
#include "Colormap/SuperSpectrogramColormapRegistration.h"

namespace
{
   std::vector<SuperSpectrogram::Color> JetColormap()
   {
      std::vector<SuperSpectrogram::Color> cmap(256);

      for (int i = 0; i < 256; ++i)
      {
         const double x = i / 255.0;

         const double r = std::clamp(
            1.5 - std::abs(4.0 * x - 3.0), 0.0, 1.0);

         const double g = std::clamp(
            1.5 - std::abs(4.0 * x - 2.0), 0.0, 1.0);

         const double b = std::clamp(
            1.5 - std::abs(4.0 * x - 1.0), 0.0, 1.0);

         cmap[i] = {
            static_cast<std::uint8_t>(r * 255.0),
            static_cast<std::uint8_t>(g * 255.0),
            static_cast<std::uint8_t>(b * 255.0)
         };
      }

      return cmap;
   }

   ColormapRegistrar sJetRegistrar{
       "jet",
       "Jet",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "jet",
               "Jet",
               JetColormap()
           );
       }
   };
}
