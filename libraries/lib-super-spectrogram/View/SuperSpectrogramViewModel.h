/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramViewModel.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Config/SuperSpectrogramConfig.h"
#include "Colormap/SuperSpectrogramColormap.h"
#include "Colormap/SuperSpectrogramColormapRegistry.h"
#include "Core/Interfaces/IDrawingContext.h"
#include "Core/Types/Geometry.h"
#include "Core/Types/SuperSpectrogramFrame.h"
#include "DataAdapter/SuperSpectrogramDataAdapter.h"
#include "Controller/SuperSpectrogramInteractionController.h"
#include "View/SuperSpectrogramMouseEvent.h"
#include "View/SuperSpectrogramViewport.h"
#include "Overlay/SuperSpectrogramOverlay.h"
#include "View/SuperSpectrogramRenderContext.h"
#include "Overlay/SuperSpectrogramNotesLinesOverlay.h"
#include "Overlay/SuperSpectrogramTimeTicksOverlay.h"


class SuperSpectrogramViewModel
{
public:
   SuperSpectrogramViewModel();

   // Data lifecycle
   void SetData(const SuperSpectrogramFrame& frame);
   void ResetView();
   void Clear();

   std::size_t GetColumnCount() const;

   // Configuration
   void SetColormap(const std::string& id);

   void SetNoteNamingStyle(SuperSpectrogramConfig::NoteNaming style);
   void SetShowNoteLines(bool show);

   void SetTimeTickMode(SuperSpectrogramConfig::TimeTickMode mode);
   SuperSpectrogramConfig::TimeTickMode GetTimeTickMode() const;

   // Interaction
   bool HandleMouse(
      const SuperSpectrogramMouseEvent& e,
      const SuperSpectrogram::Size& size
   );

   bool HandleWheel(
      const SuperSpectrogramMouseEvent& e,
      const SuperSpectrogram::Size& size
   );

   // Rendering
   bool HasData() const;

   SuperSpectrogramRenderContext BuildRenderContext() const;

   const std::vector<std::unique_ptr<ISpectrogramOverlay>>&
      GetOverlays() const
   {
      return m_overlays;
   }

   const SuperSpectrogramDataAdapter& GetData() const
   {
      return m_data;
   }

   void RenderOverlays(
      SuperSpectrogram::IDrawingContext& dc,
      const SuperSpectrogram::Size& size
   ) const;

private:
   std::unique_ptr<IColormap> m_colormap;

   SuperSpectrogramDataAdapter m_data;
   SuperSpectrogramViewport m_viewport;

   SuperSpectrogramInteractionController m_interactionController;

   std::vector<std::unique_ptr<ISpectrogramOverlay>> m_overlays;

   SuperSpectrogramNotesLinesOverlay* m_notesOverlay = nullptr;
   SuperSpectrogramTimeTicksOverlay* m_timeOverlay = nullptr;
};

