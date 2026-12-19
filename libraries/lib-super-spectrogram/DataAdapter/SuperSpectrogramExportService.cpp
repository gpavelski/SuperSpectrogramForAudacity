/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramExportService.cpp

  Guilherme Pavelski

**********************************************************************/

#include <fstream>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

#include "DataAdapter/SuperSpectrogramExportService.h"
#include "ThirdParty/LodePNG/lodepng.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION

bool SuperSpectrogramExportService::ExportMatrixAsText(
   const std::vector<std::vector<double>>& matrix,
   const std::filesystem::path& filePath
) const
{
   std::ofstream out(filePath);

   if (!out.is_open())
      return false;

   for (const auto& column : matrix)
   {
      for (std::size_t i = 0; i < column.size(); ++i)
      {
         out << column[i];

         if (i + 1 < column.size())
            out << '\t';
      }

      out << '\n';
   }

   out.close();

   return !out.fail();
}


bool SuperSpectrogramExportService::ExportImageAsPNG(
   const SuperSpectrogram::ImageBuffer& image,
   const std::filesystem::path& filePath
) const
{
   if (!image.IsValid())
      return false;

   const std::size_t width =
      static_cast<std::size_t>(image.width);

   const std::size_t height =
      static_cast<std::size_t>(image.height);

   if (height > std::numeric_limits<std::size_t>::max() / width)
      return false;

   const std::size_t pixelCount = width * height;

   if (pixelCount > std::numeric_limits<std::size_t>::max() / 4)
      return false;

   std::vector<unsigned char> rgba(pixelCount * 4);

   for (std::size_t i = 0; i < pixelCount; ++i)
   {
      const auto& color = image.pixels[i];

      rgba[i * 4 + 0] = color.r;
      rgba[i * 4 + 1] = color.g;
      rgba[i * 4 + 2] = color.b;
      rgba[i * 4 + 3] = color.a;
   }

   // Encode PNG into memory.
   std::vector<unsigned char> png;

   const unsigned error = lodepng::encode(
      png,
      rgba,
      static_cast<unsigned>(image.width),
      static_cast<unsigned>(image.height),
      LCT_RGBA,
      8
   );

   if (error != 0)
      return false;

   // Write the encoded PNG using the native filesystem path.
   std::ofstream out(filePath, std::ios::binary);

   if (!out.is_open())
      return false;

   out.write(
      reinterpret_cast<const char*>(png.data()),
      static_cast<std::streamsize>(png.size())
   );

   out.close();

   return !out.fail();
}
