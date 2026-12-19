/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramColormapUtils.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>

#include "Core/Types/Color.h"

namespace ColormapUtils
{
   inline SuperSpectrogram::Color Lerp(
      const SuperSpectrogram::Color& a,
      const SuperSpectrogram::Color& b,
      double t)
   {
      return {
          static_cast<std::uint8_t>(
              a.r + t * (static_cast<int>(b.r) - a.r)
          ),

          static_cast<std::uint8_t>(
              a.g + t * (static_cast<int>(b.g) - a.g)
          ),

          static_cast<std::uint8_t>(
              a.b + t * (static_cast<int>(b.b) - a.b)
          ),

          static_cast<std::uint8_t>(
              a.a + t * (static_cast<int>(b.a) - a.a)
          )
      };
   }

   inline std::vector<SuperSpectrogram::Color> BuildFromAnchors(
      const std::vector<SuperSpectrogram::Color>& anchors,
      std::size_t resolution = 256)
   {
      if (anchors.empty() || resolution == 0)
         return {};

      if (anchors.size() == 1 || resolution == 1)
         return { anchors.front() };

      std::vector<SuperSpectrogram::Color> cmap;
      cmap.reserve(resolution);

      const std::size_t segments = anchors.size() - 1;

      for (std::size_t i = 0; i < resolution; ++i)
      {
         const double x =
            static_cast<double>(i) /
            static_cast<double>(resolution - 1);

         const double scaled = x * segments;

         const std::size_t idx =
            static_cast<std::size_t>(scaled);

         const double t = scaled - idx;

         if (idx >= segments)
         {
            cmap.push_back(anchors.back());
         }
         else
         {
            cmap.push_back(
               Lerp(anchors[idx], anchors[idx + 1], t)
            );
         }
      }

      return cmap;
   }
}
