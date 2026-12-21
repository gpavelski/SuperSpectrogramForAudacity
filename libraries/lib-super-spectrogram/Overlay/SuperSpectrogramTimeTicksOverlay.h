/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramTimeTicksOverlay.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <string>

#include "Core/Types/Geometry.h"
#include "Core/Interfaces/IDrawingContext.h"
#include "Config/SuperSpectrogramConfig.h"
#include "DataAdapter/SuperSpectrogramDataAdapter.h"
#include "Overlay/SuperSpectrogramOverlay.h"
#include "View/SuperSpectrogramViewport.h"


class SuperSpectrogramTimeTicksOverlay : public ISpectrogramOverlay
{
public:
   explicit SuperSpectrogramTimeTicksOverlay(
      SuperSpectrogramConfig::TimeTickMode mode);

   void SetMode(SuperSpectrogramConfig::TimeTickMode mode);

   SuperSpectrogramConfig::TimeTickMode GetMode() const
   {
      return m_mode;
   }

   void Render(
      SuperSpectrogram::IDrawingContext& dc,
      const SuperSpectrogram::Size& size,
      const SuperSpectrogramDataAdapter& data,
      const SuperSpectrogramViewport& viewport
   ) const override;

   void SetEnabled(bool enabled) override;
   bool IsEnabled() const override { return m_enabled; }

private:
   void DrawTickLabel(
      SuperSpectrogram::IDrawingContext& dc,
      const SuperSpectrogram::Size& size,
      double fx,
      const std::string& label
   ) const;

private:
   SuperSpectrogramConfig::TimeTickMode m_mode;
   bool m_enabled{ true };
};
