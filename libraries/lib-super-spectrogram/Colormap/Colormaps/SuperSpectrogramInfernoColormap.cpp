/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramInfernoColormap.cpp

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
   std::vector<SuperSpectrogram::Color> InfernoAnchors()
   {
      return {
          { 0,   0,   4 },
          { 31,  12,  72 },
          { 85,  15, 109 },
          { 136, 34, 106 },
          { 186, 54,  85 },
          { 227, 89,  51 },
          { 249, 140, 10 },
          { 252, 195, 65 },
          { 252, 255, 164 }
      };
   }

   std::vector<SuperSpectrogram::Color> InfernoColormap()
   {
      return ColormapUtils::BuildFromAnchors(
         InfernoAnchors()
      );
   }

   ColormapRegistrar sInfernoRegistrar{
       "inferno",
       "Inferno",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "inferno",
               "Inferno",
               InfernoColormap()
           );
       }
   };
}
