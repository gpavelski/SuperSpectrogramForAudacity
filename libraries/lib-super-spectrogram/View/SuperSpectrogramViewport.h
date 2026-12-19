/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramViewport.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>
#include <algorithm>

#include "Core/Types/Geometry.h"

class SuperSpectrogramViewport
{
public:
   void SetBounds(std::size_t rows, std::size_t cols);
   void Reset();
   void Zoom(double factor, double fx, double fy);

   void Pan(
      double dx,
      double dy,
      const SuperSpectrogram::Size& size
   );

   void Clamp();

   double GetLeft() const { return m_left; }
   double GetRight() const { return m_right; }
   double GetTop() const { return m_top; }
   double GetBottom() const { return m_bottom; }

private:
   std::size_t m_rows{ 0 };
   std::size_t m_cols{ 0 };

   double m_left{ 0.0 };
   double m_right{ 1.0 };
   double m_top{ 0.0 };
   double m_bottom{ 1.0 };
};
