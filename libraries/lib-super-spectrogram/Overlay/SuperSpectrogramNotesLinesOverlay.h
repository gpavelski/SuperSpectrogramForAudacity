/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramNotesLinesOverlay.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <string>
#include <vector>

#include "Config/SuperSpectrogramConfig.h"
#include "Config/SuperSpectrogramConstants.h"
#include "Core/Interfaces/IDrawingContext.h"
#include "Core/Types/Geometry.h"
#include "Overlay/SuperSpectrogramOverlay.h"
#include "DataAdapter/SuperSpectrogramDataAdapter.h"
#include "View/SuperSpectrogramViewport.h"


class SuperSpectrogramNotesLinesOverlay : public ISpectrogramOverlay
{
public:
   explicit SuperSpectrogramNotesLinesOverlay(
      SuperSpectrogramConfig::NoteNaming style);

   void SetEnabled(bool enabled) override;
   bool IsEnabled() const override { return m_enabled; }

   void SetNoteNamingStyle(SuperSpectrogramConfig::NoteNaming style);

   void Render(
      SuperSpectrogram::IDrawingContext& dc,
      const SuperSpectrogram::Size& size,
      const SuperSpectrogramDataAdapter& data,
      const SuperSpectrogramViewport& viewport
   ) const override;

private:
   void RebuildLabels(SuperSpectrogramConfig::NoteNaming style);

   double FreqToWidgetY(
      double freq,
      const SuperSpectrogram::Size& size,
      const SuperSpectrogramDataAdapter& data,
      const SuperSpectrogramViewport& viewport
   ) const;

private:
   std::vector<std::string> m_labels;

   SuperSpectrogramConfig::NoteNaming m_style;
   bool m_enabled{ true };
};
