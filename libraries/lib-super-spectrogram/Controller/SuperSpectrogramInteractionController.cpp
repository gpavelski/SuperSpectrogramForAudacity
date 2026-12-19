/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramInteractionController.cpp

  Guilherme Pavelski

**********************************************************************/

#include "SuperSpectrogramInteractionController.h"

//------------------------------------------------------------
// Mouse handling (pan)
//------------------------------------------------------------
bool SuperSpectrogramInteractionController::OnMouse(
    const SuperSpectrogramMouseEvent& event,
    SuperSpectrogramViewport& viewport,
    const SuperSpectrogram::Size& size
)
{
    if (event.leftDown)
    {
        m_lastMouse = { event.x, event.y };
        return false;
    }
    else if (event.dragging)
    {
        SuperSpectrogram::Point pos{
            event.x,
            event.y
        };

        int dx = pos.x - m_lastMouse.x;
        int dy = pos.y - m_lastMouse.y;

        m_lastMouse = pos;

        viewport.Pan(dx, dy, size);

        return true;
    }

    return false;
}

//------------------------------------------------------------
// Wheel handling (zoom)
//------------------------------------------------------------
bool SuperSpectrogramInteractionController::OnWheel(
   const SuperSpectrogramMouseEvent& event,
   SuperSpectrogramViewport& viewport,
   const SuperSpectrogram::Size& size)
{
   if (event.wheelRotation == 0)
      return false;

   if (size.width <= 0 || size.height <= 0)
      return false;

   const double factor =
      (event.wheelRotation > 0) ? 0.8 : 1.25;

   const double fx =
      static_cast<double>(event.x) / size.width;

   const double fy =
      static_cast<double>(event.y) / size.height;

   viewport.Zoom(factor, fx, fy);

   return true;
}

