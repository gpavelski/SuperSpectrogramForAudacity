/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramColormap.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "Core/Types/Color.h"
#include "Colormap/SuperSpectrogramColormapUtils.h"

class IColormap
{
public:
   virtual ~IColormap() = default;

   virtual SuperSpectrogram::Color Map(double value) const = 0;

   virtual const std::string& GetID() const = 0;
   virtual const std::string& GetName() const = 0;
};

class LUTColormap : public IColormap
{
public:
   LUTColormap(
      std::string id,
      std::string name,
      std::vector<SuperSpectrogram::Color> colors)
      : mId(std::move(id)),
      mName(std::move(name)),
      mLut(std::move(colors))
   {
   }

   SuperSpectrogram::Color Map(double value) const override
   {
      if (mLut.empty())
         return { 0, 0, 0, 255 };

      value = std::clamp(value, 0.0, 1.0);

      const double position = value * (mLut.size() - 1);

      const std::size_t i =
         static_cast<std::size_t>(position);

      const std::size_t j =
         std::min(i + 1, mLut.size() - 1);

      const double t = position - i;

      return ColormapUtils::Lerp(
         mLut[i],
         mLut[j],
         t
      );
   }

   const std::string& GetID() const override
   {
      return mId;
   }

   const std::string& GetName() const override
   {
      return mName;
   }

private:
   std::string mId;
   std::string mName;

   std::vector<SuperSpectrogram::Color> mLut;
};

