/**********************************************************************

  Audacity: A Digital Audio Editor

  ImageBuffer.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>
#include <vector>

#include "Core/Types/Color.h"

namespace SuperSpectrogram
{
    struct ImageBuffer
    {
        int width = 0;
        int height = 0;

        std::vector<Color> pixels;

        bool IsValid() const
        {
            return width > 0 &&
                   height > 0 &&
                   pixels.size() ==
                       static_cast<std::size_t>(width) *
                       static_cast<std::size_t>(height);
        }
    };
}
