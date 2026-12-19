/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramViridisColormap.cpp

  Guilherme Pavelski

*******************************************************************/

#include <memory>
#include <vector>

#include "Colormap/SuperSpectrogramColormap.h"
#include "Colormap/SuperSpectrogramColormapRegistration.h"

namespace
{
   std::vector<SuperSpectrogram::Color> ViridisAnchors()
   {
      return {
         {  68,   1,  84 },
         {  71,  44, 122 },
         {  59,  81, 139 },
         {  44, 113, 142 },
         {  33, 144, 141 },
         {  39, 173, 129 },
         {  92, 200,  99 },
         { 170, 220,  50 },
         { 253, 231,  37 }
      };
   }

   std::vector<SuperSpectrogram::Color> ViridisColormap()
   {
      return ColormapUtils::BuildFromAnchors(
         ViridisAnchors()
      );
   }

   ColormapRegistrar sViridisRegistrar{
       "viridis",
       "Viridis",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "viridis",
               "Viridis",
               ViridisColormap()
           );
       }
   };
}

