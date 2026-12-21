/**********************************************************************

  Audacity: A Digital Audio Editor

  IPaintSurface.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Core/Types/Geometry.h"
#include "Core/Interfaces/IDrawingContext.h"


namespace SuperSpectrogram
{
    class IPaintSurface
    {
    public:
        virtual ~IPaintSurface() = default;

        virtual IDrawingContext& GetDrawingContext() = 0;
        virtual Size GetSize() const = 0;
    };
}
