/**********************************************************************

  Audacity: A Digital Audio Editor

  ISuperSpectrogramImageRenderer.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Core/Types/ImageBuffer.h"

class ISuperSpectrogramImageRenderer
{
public:
    virtual ~ISuperSpectrogramImageRenderer() = default;

    // Must be called on the UI thread.
    // Captures the currently displayed spectrogram, including
    // its current viewport and presentation settings.
    virtual SuperSpectrogram::ImageBuffer
    RenderCurrentView() const = 0;
};
