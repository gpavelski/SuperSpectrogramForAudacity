/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramOverlay.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Core/Types/Geometry.h"
#include "Presentation/IDrawingContext.h"

class SuperSpectrogramDataAdapter;
class SuperSpectrogramViewport;

class ISpectrogramOverlay
{
public:
    virtual ~ISpectrogramOverlay() = default;

    virtual void Render(
        SuperSpectrogram::IDrawingContext& dc,
        const SuperSpectrogram::Size& size,
        const SuperSpectrogramDataAdapter& data,
        const SuperSpectrogramViewport& viewport
    ) const = 0;

    virtual void SetEnabled(bool enabled) = 0;

    virtual bool IsEnabled() const = 0;
};