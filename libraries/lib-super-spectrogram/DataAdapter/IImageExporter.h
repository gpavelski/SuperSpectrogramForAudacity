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
