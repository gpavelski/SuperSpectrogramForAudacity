/**********************************************************************

  Audacity: A Digital Audio Editor

  WxMemoryPaintSurface.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Platform/WxWidgets/WxMemoryPaintSurface.h"


WxMemoryPaintSurface::WxMemoryPaintSurface(wxBitmap& bitmap)
    : mDc(bitmap),
      mDrawingContext(mDc)
{
}

WxMemoryPaintSurface::~WxMemoryPaintSurface()
{
    mDc.SelectObject(wxNullBitmap);
}

SuperSpectrogram::IDrawingContext&
WxMemoryPaintSurface::GetDrawingContext()
{
    return mDrawingContext;
}

SuperSpectrogram::Size WxMemoryPaintSurface::GetSize() const
{
    const wxSize size = mDc.GetSize();

    return {
        size.GetWidth(),
        size.GetHeight()
    };
}
