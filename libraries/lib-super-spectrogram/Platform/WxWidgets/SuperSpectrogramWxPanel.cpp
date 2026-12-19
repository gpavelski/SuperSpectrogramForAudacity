/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramWxPanel.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Platform/WxWidgets/SuperSpectrogramWxPanel.h"

#include "Platform/WxWidgets/WxPaintSurface.h"

//------------------------------------------------------------
// Event table
//------------------------------------------------------------

wxBEGIN_EVENT_TABLE(SuperSpectrogramWxPanel, wxPanel)
    EVT_PAINT(SuperSpectrogramWxPanel::OnPaint)
    EVT_SIZE(SuperSpectrogramWxPanel::OnSize)
    EVT_LEFT_DOWN(SuperSpectrogramWxPanel::OnMouse)
    EVT_LEFT_UP(SuperSpectrogramWxPanel::OnMouse)
    EVT_MOTION(SuperSpectrogramWxPanel::OnMouse)
    EVT_RIGHT_DOWN(SuperSpectrogramWxPanel::OnRightClick)
    EVT_MOUSEWHEEL(SuperSpectrogramWxPanel::OnWheel)
wxEND_EVENT_TABLE()

//------------------------------------------------------------
// Construction
//------------------------------------------------------------

SuperSpectrogramWxPanel::SuperSpectrogramWxPanel(
    wxWindow* parent,
    std::shared_ptr<SuperSpectrogramPresentation> presentation)
    : wxPanel(parent),
      mPresentation(std::move(presentation))
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);
}


wxBitmap SuperSpectrogramWxPanel::RenderCurrentViewToBitmap() const
{
   if (!mPresentation)
      return {};

   const wxSize size = GetClientSize();

   if (size.x <= 0 || size.y <= 0)
      return {};

   wxBitmap bitmap(size.x, size.y, 32);

   if (!bitmap.IsOk())
      return {};

   {
      WxMemoryPaintSurface surface(bitmap);
      mPresentation->Render(surface);
   }

   return bitmap;
}

//------------------------------------------------------------
// Interaction handling
//------------------------------------------------------------

void SuperSpectrogramWxPanel::OnWheel(wxMouseEvent& event)
{
    if (!mPresentation)
        return;

    SuperSpectrogramMouseEvent e;

    e.x = event.GetX();
    e.y = event.GetY();
    e.wheelRotation = event.GetWheelRotation();

    const wxSize clientSize = GetClientSize();

    const SuperSpectrogram::Size size{
        clientSize.GetWidth(),
        clientSize.GetHeight()
    };

    if (mPresentation->HandleWheel(e, size))
        Refresh();

    event.Skip();
}

void SuperSpectrogramWxPanel::OnMouse(wxMouseEvent& event)
{
    if (!mPresentation)
        return;

    SuperSpectrogramMouseEvent e;

    e.x = event.GetX();
    e.y = event.GetY();

    e.leftDown = event.LeftDown();
    e.leftUp = event.LeftUp();
    e.dragging = event.Dragging() && event.LeftIsDown();

    if (event.LeftDown() && !HasCapture())
        CaptureMouse();

    if (event.LeftUp() && HasCapture())
        ReleaseMouse();

    const wxSize clientSize = GetClientSize();

    const SuperSpectrogram::Size size{
        clientSize.GetWidth(),
        clientSize.GetHeight()
    };

    if (mPresentation->HandleMouse(e, size))
        Refresh();

    event.Skip();
}

//------------------------------------------------------------
// View control
//------------------------------------------------------------

void SuperSpectrogramWxPanel::OnRightClick(wxMouseEvent& event)
{
    if (mPresentation)
    {
        mPresentation->ResetView();
        Refresh();
    }

    event.Skip();
}

//------------------------------------------------------------
// Painting
//------------------------------------------------------------

void SuperSpectrogramWxPanel::OnPaint(wxPaintEvent&)
{
    if (!mPresentation)
        return;

    WxPaintSurface surface(this);
    mPresentation->Render(surface);
}

void SuperSpectrogramWxPanel::OnSize(wxSizeEvent& event)
{
    Refresh();
    event.Skip();
}
