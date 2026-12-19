/**********************************************************************

  Audacity: A Digital Audio Editor

  ISuperSpectrogramView.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <filesystem>
#include <functional>
#include <string>

#include "Config/SuperSpectrogramConfig.h"
#include "Core/Types/SuperSpectrogramExportFormat.h"
#include "Core/Types/ImageBuffer.h"

class SuperSpectrogramFrame;

class ISuperSpectrogramView
{
public:
    using ConfigChangedHandler =
        std::function<void(const SuperSpectrogramConfig&)>;

    using ExportRequestedHandler =
       std::function<void(
          SuperSpectrogramExportFormat,
          const std::filesystem::path&
          )>;

    virtual ~ISuperSpectrogramView() = default;

    virtual void Render(
        const SuperSpectrogramFrame& frame
    ) = 0;

    virtual void ApplyConfig(
        const SuperSpectrogramConfig& config
    ) = 0;

    virtual void ShowError(
        const std::string& message
    ) = 0;

    virtual void ShowWarning(
        const std::string& message
    ) = 0;

    virtual void SetExportEnabled(
        bool enabled
    ) = 0;

    virtual SuperSpectrogram::ImageBuffer RenderToImageBuffer() const = 0;

    virtual void SetConfigChangedHandler(
        ConfigChangedHandler handler
    ) = 0;

    virtual void SetExportRequestedHandler(
        ExportRequestedHandler handler
    ) = 0;
};
