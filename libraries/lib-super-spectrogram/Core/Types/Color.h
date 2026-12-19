/**********************************************************************

  Audacity: A Digital Audio Editor

  Color.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstdint>

namespace SuperSpectrogram
{
    struct Color
    {
        std::uint8_t r = 0;
        std::uint8_t g = 0;
        std::uint8_t b = 0;
        std::uint8_t a = 255;
    };
}
