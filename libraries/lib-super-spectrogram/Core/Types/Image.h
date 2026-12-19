/**********************************************************************

  Audacity: A Digital Audio Editor

  Image.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstdint>
#include <vector>

namespace SuperSpectrogram
{
    struct Image
    {
        int width = 0;
        int height = 0;

        // RGBA pixel data
        std::vector<std::uint8_t> pixels;

        bool IsValid() const
        {
            return width > 0 &&
                   height > 0 &&
                   pixels.size() ==
                       static_cast<std::size_t>(width) *
                       height * 4;
        }
    };
}
