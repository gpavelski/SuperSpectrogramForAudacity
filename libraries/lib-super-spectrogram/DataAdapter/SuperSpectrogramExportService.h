/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramExportService.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <filesystem>
#include <vector>

#include "Core/Types/ImageBuffer.h"

class SuperSpectrogramExportService
{
public:
   bool ExportMatrixAsText(
      const std::vector<std::vector<double>>& matrix,
      const std::filesystem::path& filePath
   ) const;

   bool ExportImageAsPNG(
      const SuperSpectrogram::ImageBuffer& image,
      const std::filesystem::path& filePath
   ) const;
};

