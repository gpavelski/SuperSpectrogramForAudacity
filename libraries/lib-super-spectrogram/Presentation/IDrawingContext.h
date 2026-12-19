/**********************************************************************

  Audacity: A Digital Audio Editor

  IDrawingContext.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <string>

#include "Core/Types/Geometry.h"
#include "Core/Types/Color.h"
#include "Core/Types/ImageBuffer.h"
#include "Core/Types/Font.h"

namespace SuperSpectrogram
{
    class IDrawingContext
    {
    public:
        virtual ~IDrawingContext() = default;

        virtual void SetPen(
            const Color& color,
            double width
        ) = 0;

        virtual void SetBrush(
            const Color& color
        ) = 0;

        virtual void SetFont(
            const Font& font
        ) = 0;

        virtual void SetTextColor(
            const Color& color
        ) = 0;

        virtual Size MeasureText(
            const std::string& text
        ) const = 0;

        virtual void DrawLine(
            const Point& from,
            const Point& to
        ) = 0;

        virtual void DrawRectangle(
            const Rect& rect
        ) = 0;

        virtual void DrawText(
            const std::string& text,
            const Point& position
        ) = 0;

        virtual void Clear(
            const Color& color
        ) = 0;

        virtual void DrawImage(
            const ImageBuffer& image,
            const Point& position
        ) = 0;
    };
}
