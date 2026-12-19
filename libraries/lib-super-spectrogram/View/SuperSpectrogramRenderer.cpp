/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramRenderer.cpp

  Guilherme Pavelski

*******************************************************************/

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <limits>

#include "View/SuperSpectrogramRenderer.h"
#include "View/SuperSpectrogramViewport.h"
#include "Colormap/SuperSpectrogramColormap.h"

SuperSpectrogram::ImageBuffer SuperSpectrogramRenderer::Render(
   const SuperSpectrogramRenderContext& ctx,
   const SuperSpectrogram::Size& target
) const
{
   SuperSpectrogram::ImageBuffer image;

   if (target.width <= 0 ||
      target.height <= 0 ||
      ctx.cols == 0 ||
      ctx.rows == 0 ||
      ctx.normalized.empty())
   {
      return image;
   }

   const auto width = static_cast<std::size_t>(target.width);
   const auto height = static_cast<std::size_t>(target.height);

   if (height > std::numeric_limits<std::size_t>::max() / width)
      return image;

   if (ctx.rows > std::numeric_limits<std::size_t>::max() / ctx.cols)
      return image;

   const std::size_t expectedDataSize = ctx.rows * ctx.cols;

   if (ctx.normalized.size() < expectedDataSize)
      return image;

   const double maxX = static_cast<double>(ctx.cols - 1);
   const double maxY = static_cast<double>(ctx.rows - 1);

   const double leftBound = ctx.viewport.GetLeft();
   const double rightBound = ctx.viewport.GetRight();
   const double topBound = ctx.viewport.GetTop();
   const double bottomBound = ctx.viewport.GetBottom();

   if (!std::isfinite(leftBound) ||
      !std::isfinite(rightBound) ||
      !std::isfinite(topBound) ||
      !std::isfinite(bottomBound) ||
      rightBound <= leftBound ||
      bottomBound <= topBound)
   {
      return image;
   }

   const double dx =
      (rightBound - leftBound) / static_cast<double>(width);

   const double dy =
      (bottomBound - topBound) / static_cast<double>(height);

   image.width = target.width;
   image.height = target.height;
   image.pixels.resize(width * height);

   for (int py = 0; py < image.height; ++py)
   {
      for (int px = 0; px < image.width; ++px)
      {
         const double fx = leftBound + px * dx;
         const double fy = topBound + py * dy;

         const double clampedX = std::clamp(fx, 0.0, maxX);
         const double clampedY = std::clamp(fy, 0.0, maxY);

         const auto ix = static_cast<std::size_t>(clampedX);
         const auto iy = static_cast<std::size_t>(clampedY);

         const std::size_t dataIndex = iy * ctx.cols + ix;

         const float value = ctx.normalized[dataIndex];

         const SuperSpectrogram::Color color =
            ctx.colormap.Map(value);

         const std::size_t pixelIndex =
            static_cast<std::size_t>(py) * width +
            static_cast<std::size_t>(px);

         image.pixels[pixelIndex] = color;
      }
   }

   return image;
}
