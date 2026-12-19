/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramCividisColormap.cpp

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
   std::vector<SuperSpectrogram::Color> CividisAnchors()
   {
      return {
          {0,  32, 76},
          {0,  55, 90},
          {39, 77, 95},
          {73, 99, 98},
          {109,122,100},
          {146,145,99},
          {184,168,94},
          {221,192,85},
          {255,221,70}
      };
   }

   // LUT generator from anchors
   std::vector<SuperSpectrogram::Color> CividisColormap()
   {
      return ColormapUtils::BuildFromAnchors(
          CividisAnchors()
      );
   }

   ColormapRegistrar sCividisRegistrar{
       "cividis",
       "Cividis",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "cividis",
               "Cividis",
               CividisColormap()
           );
       }
   };
}
