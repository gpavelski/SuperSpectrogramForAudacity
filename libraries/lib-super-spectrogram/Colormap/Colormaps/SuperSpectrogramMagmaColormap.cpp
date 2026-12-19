/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramMagmaColormap.cpp

  Guilherme Pavelski

*******************************************************************/

#include <memory>
#include <vector>

#include "Colormap/SuperSpectrogramColormap.h"
#include "Colormap/SuperSpectrogramColormapRegistration.h"

namespace
{
   std::vector<SuperSpectrogram::Color> MagmaAnchors()
   {
      return {
         {   0,   0,   4 },
         {  28,  16,  68 },
         {  79,  18, 123 },
         { 129,  37, 129 },
         { 181,  54, 122 },
         { 229,  80, 100 },
         { 251, 135,  97 },
         { 254, 194, 135 },
         { 252, 253, 191 }
      };
   }

   std::vector<SuperSpectrogram::Color> MagmaColormap()
   {
      return ColormapUtils::BuildFromAnchors(
         MagmaAnchors()
      );
   }

   ColormapRegistrar sMagmaRegistrar{
       "magma",
       "Magma",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "magma",
               "Magma",
               MagmaColormap()
           );
       }
   };
}
