/**********************************************************************

  Audacity: A Digital Audio Editor

  WxPaintSurface.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Platform/WxWidgets/WxPaintSurface.h"

WxPaintSurface::WxPaintSurface(wxWindow* window)
    : mDc(window),
      mDrawingContext(mDc)
{
}

SuperSpectrogram::IDrawingContext&
WxPaintSurface::GetDrawingContext()
{
    return mDrawingContext;
}

SuperSpectrogram::Size WxPaintSurface::GetSize() const
{
    const wxSize size = mDc.GetSize();

    return {
        size.GetWidth(),
        size.GetHeight()
    };
}
