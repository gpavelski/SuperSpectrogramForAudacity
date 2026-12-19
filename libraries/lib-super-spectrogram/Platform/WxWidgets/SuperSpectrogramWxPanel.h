/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramWxPanel.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <memory>

#include <wx/wx.h>

#include "Presentation/SuperSpectrogramPresentation.h"
#include "Platform/WxWidgets/WxMemoryPaintSurface.h"

class SuperSpectrogramWxPanel final : public wxPanel
{
public:
    SuperSpectrogramWxPanel(
        wxWindow* parent,
        std::shared_ptr<SuperSpectrogramPresentation> presentation
    );

    wxBitmap RenderCurrentViewToBitmap() const;

private:
    void OnPaint(wxPaintEvent& event);
    void OnSize(wxSizeEvent& event);
    void OnMouse(wxMouseEvent& event);
    void OnRightClick(wxMouseEvent& event);
    void OnWheel(wxMouseEvent& event);

private:
    std::shared_ptr<SuperSpectrogramPresentation> mPresentation;

    wxDECLARE_EVENT_TABLE();
};
