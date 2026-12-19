/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramRenderer.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Core/Types/Geometry.h"
#include "Core/Types/ImageBuffer.h"
#include "View/SuperSpectrogramRenderContext.h"

class SuperSpectrogramRenderer
{
public:
    SuperSpectrogram::ImageBuffer Render(
        const SuperSpectrogramRenderContext& ctx,
        const SuperSpectrogram::Size& targetSize
    ) const;
};
