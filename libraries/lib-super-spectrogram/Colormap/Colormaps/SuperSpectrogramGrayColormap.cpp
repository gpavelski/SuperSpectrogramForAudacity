/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramGrayColormap.cpp

  Guilherme Pavelski

*******************************************************************/

#include <cstdint>
#include <memory>
#include <vector>

#include "Colormap/SuperSpectrogramColormap.h"
#include "Colormap/SuperSpectrogramColormapRegistration.h"

namespace
{
   std::vector<SuperSpectrogram::Color> GrayColormap()
   {
      std::vector<SuperSpectrogram::Color> cmap(256);

      for (int i = 0; i < 256; ++i)
      {
         const auto value = static_cast<std::uint8_t>(i);
         cmap[i] = { value, value, value };
      }

      return cmap;
   }

   ColormapRegistrar sGrayRegistrar{
       "gray",
       "Gray",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "gray",
               "Gray",
               GrayColormap()
           );
       }
   };
}
