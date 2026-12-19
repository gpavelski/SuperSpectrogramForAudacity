#pragma once

#include "DataAdapter/IImageExporter.h"

class WxImageExporter : public IImageExporter
{
public:
    bool ExportPNG(
        const SuperSpectrogram::Image& image,
        const std::string& filePath
    ) override;
};
