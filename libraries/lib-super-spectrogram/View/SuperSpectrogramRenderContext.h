/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramRenderContext.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>
#include <vector>

class IColormap;
class SuperSpectrogramViewport;

struct SuperSpectrogramRenderContext
{
   const std::vector<float>& normalized;

   std::size_t rows{ 0 };
   std::size_t cols{ 0 };

   const IColormap& colormap;
   const SuperSpectrogramViewport& viewport;
};
