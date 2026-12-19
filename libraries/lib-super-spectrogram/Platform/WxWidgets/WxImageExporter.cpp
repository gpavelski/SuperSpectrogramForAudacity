/**********************************************************************

  Audacity: A Digital Audio Editor

  WxImageExporter.cpp

  Guilherme Pavelski

*******************************************************************/

#include <wx/image.h>
#include <wx/bitmap.h>

#include "Platform/WxWidgets/WxImageExporter.h"

bool WxImageExporter::ExportPNG(
   const SuperSpectrogram::Image& image,
   const std::string& filePath)
{
   if (!image.IsValid())
      return false;

   wxImage wxImage(
      image.width,
      image.height,
      false
   );

   if (!wxImage.IsOk())
      return false;

   // Allocate an alpha channel.
   wxImage.InitAlpha();

   unsigned char* rgb = wxImage.GetData();
   unsigned char* alpha = wxImage.GetAlpha();

   if (!rgb || !alpha)
      return false;

   const std::size_t pixelCount =
      static_cast<std::size_t>(image.width) *
      static_cast<std::size_t>(image.height);

   for (std::size_t i = 0; i < pixelCount; ++i)
   {
      rgb[i * 3 + 0] = image.pixels[i * 4 + 0];
      rgb[i * 3 + 1] = image.pixels[i * 4 + 1];
      rgb[i * 3 + 2] = image.pixels[i * 4 + 2];

      alpha[i] = image.pixels[i * 4 + 3];
   }

   return wxImage.SaveFile(
      filePath,
      wxBITMAP_TYPE_PNG
   );
}
