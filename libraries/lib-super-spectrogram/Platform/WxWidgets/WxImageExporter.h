/**********************************************************************

  Audacity: A Digital Audio Editor

  WxImageExporter.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Core/Interfaces/IImageExporter.h"

class WxImageExporter : public IImageExporter
{
public:
    bool ExportPNG(
        const SuperSpectrogram::Image& image,
        const std::string& filePath
    ) override;
};
