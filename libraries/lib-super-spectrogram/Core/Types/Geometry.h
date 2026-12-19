/**********************************************************************

  Audacity: A Digital Audio Editor

  Geometry.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

namespace SuperSpectrogram
{
    struct Point
    {
        int x = 0;
        int y = 0;
    };

    struct Size
    {
        int width = 0;
        int height = 0;
    };

    struct Rect
    {
        int x = 0;
        int y = 0;
        int width = 0;
        int height = 0;
    };

    struct Vector2D
    {
        double x = 0.0;
        double y = 0.0;
    };
}
