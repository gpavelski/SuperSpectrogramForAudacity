/**********************************************************************

  Audacity: A Digital Audio Editor

  IImageExporter.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <string>

#include "Core/Types/Image.h"

class IImageExporter
{
public:
    virtual ~IImageExporter() = default;

    virtual bool ExportPNG(
        const SuperSpectrogram::Image& image,
        const std::string& filePath
    ) = 0;
};
