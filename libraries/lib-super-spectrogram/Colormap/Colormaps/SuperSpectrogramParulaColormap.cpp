/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramParulaColormap.cpp

  Guilherme Pavelski

*******************************************************************/

#include <memory>
#include <vector>

#include "Colormap/SuperSpectrogramColormap.h"
#include "Colormap/SuperSpectrogramColormapRegistration.h"

namespace
{
   std::vector<SuperSpectrogram::Color> ParulaAnchors()
   {
      return {
         {  53,  42, 135 },
         {  15,  92, 221 },
         {  18, 125, 216 },
         {   7, 156, 207 },
         {  21, 177, 180 },
         {  89, 189, 140 },
         { 165, 190, 107 },
         { 225, 185,  82 },
         { 252, 206,  46 },
         { 249, 251,  14 }
      };
   }

   std::vector<SuperSpectrogram::Color> ParulaColormap()
   {
      return ColormapUtils::BuildFromAnchors(
         ParulaAnchors()
      );
   }

   ColormapRegistrar sParulaRegistrar{
       "parula",
       "Parula",
       []() -> std::unique_ptr<IColormap>
       {
           return std::make_unique<LUTColormap>(
               "parula",
               "Parula",
               ParulaColormap()
           );
       }
   };
}
