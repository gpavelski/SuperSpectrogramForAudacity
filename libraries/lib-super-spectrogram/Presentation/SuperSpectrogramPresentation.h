/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramPresentation.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>
#include <string>

#include "Config/SuperSpectrogramConfig.h"
#include "Core/Types/Geometry.h"
#include "Core/Types/SuperSpectrogramFrame.h"
#include "Core/Interfaces/IPaintSurface.h"
#include "View/SuperSpectrogramMouseEvent.h"
#include "View/SuperSpectrogramRenderer.h"
#include "View/SuperSpectrogramViewModel.h"

class SuperSpectrogramPresentation
{
public:
    // Data lifecycle
    void SetData(const SuperSpectrogramFrame& frame);
    void ResetView();
    void Clear();

    // Configuration
    void SetColormap(const std::string& colormapId);
    void SetNoteNamingStyle(
        SuperSpectrogramConfig::NoteNaming style);
    void SetShowNoteLines(bool show);
    void SetTimeTickMode(
        SuperSpectrogramConfig::TimeTickMode mode);

    SuperSpectrogramConfig::TimeTickMode GetTimeTickMode() const;

    // State
    std::size_t GetColumnCount() const;
    bool HasData() const;

    // Interaction
    bool HandleMouse(
        const SuperSpectrogramMouseEvent& event,
        const SuperSpectrogram::Size& size);

    bool HandleWheel(
        const SuperSpectrogramMouseEvent& event,
        const SuperSpectrogram::Size& size);

    // Rendering
    void Render(SuperSpectrogram::IPaintSurface& surface) const;

private:
    SuperSpectrogramViewModel mViewModel;
    SuperSpectrogramRenderer mRenderer;
};