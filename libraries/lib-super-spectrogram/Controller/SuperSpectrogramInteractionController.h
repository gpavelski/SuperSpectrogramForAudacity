/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramInteractionController.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include "View/SuperSpectrogramMouseEvent.h"
#include "View/SuperSpectrogramViewport.h"
#include "Core/Types/Geometry.h"


class SuperSpectrogramViewport;

class SuperSpectrogramInteractionController
{
public:
   // Processes mouse drag / press / release events and updates viewport
   bool OnMouse(
      const SuperSpectrogramMouseEvent& event,
      SuperSpectrogramViewport& viewport,
      const SuperSpectrogram::Size& size);

   // Processes zoom gesture from wheel input
   bool OnWheel(
      const SuperSpectrogramMouseEvent& event,
      SuperSpectrogramViewport& viewport,
      const SuperSpectrogram::Size& size);

private:
   SuperSpectrogram::Point m_lastMouse{ 0, 0 };
};

