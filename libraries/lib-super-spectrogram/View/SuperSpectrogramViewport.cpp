/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramViewport.cpp

  Guilherme Pavelski

*******************************************************************/

#include "View/SuperSpectrogramViewport.h"

void SuperSpectrogramViewport::SetBounds(
   size_t rows,
   size_t cols
)
{
   m_rows = rows;
   m_cols = cols;
   Reset();
}

void SuperSpectrogramViewport::Reset()
{
   m_left = 0.0;
   m_right = static_cast<double>(m_cols);
   m_top = 0.0;
   m_bottom = static_cast<double>(m_rows);
}

void SuperSpectrogramViewport::Zoom(double factor, double fx, double fy)
{
   double width  = m_right - m_left;
   double height = m_bottom - m_top;

   double newWidth  = width * factor;
   double newHeight = height * factor;

   m_left += (width - newWidth) * fx;
   m_right = m_left + newWidth;

   m_top += (height - newHeight) * fy;
   m_bottom = m_top + newHeight;

   Clamp();
}

void SuperSpectrogramViewport::Pan(
   double dxPixels,
   double dyPixels,
   const SuperSpectrogram::Size& size)
{
   if (size.width <= 0 || size.height <= 0)
      return;

   const double width = m_right - m_left;
   const double height = m_bottom - m_top;

   const double dx =
      dxPixels / static_cast<double>(size.width) * width;

   const double dy =
      dyPixels / static_cast<double>(size.height) * height;

   m_left -= dx;
   m_right -= dx;
   m_top -= dy;
   m_bottom -= dy;

   Clamp();
}

void SuperSpectrogramViewport::Clamp()
{
   if (m_rows == 0 || m_cols == 0)
      return;

   const double maxX = static_cast<double>(m_cols);
   const double maxY = static_cast<double>(m_rows);

   // Horizontal
   double width = std::clamp(m_right - m_left, 2.0, maxX);
   m_left = std::clamp(m_left, 0.0, maxX - width);
   m_right = m_left + width;

   // Vertical
   double height = std::clamp(m_bottom - m_top, 2.0, maxY);
   m_top = std::clamp(m_top, 0.0, maxY - height);
   m_bottom = m_top + height;
}
