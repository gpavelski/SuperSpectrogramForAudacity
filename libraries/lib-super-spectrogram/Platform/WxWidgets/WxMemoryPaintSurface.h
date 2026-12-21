/**********************************************************************

  Audacity: A Digital Audio Editor

  WxMemoryPaintSurface.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <wx/dcmemory.h>

#include "Core/Interfaces/IPaintSurface.h"
#include "Platform/WxWidgets/WxDrawingContext.h"


class WxMemoryPaintSurface final :
    public SuperSpectrogram::IPaintSurface
{
public:
    explicit WxMemoryPaintSurface(wxBitmap& bitmap);

    ~WxMemoryPaintSurface() override;
    SuperSpectrogram::IDrawingContext& GetDrawingContext() override;
    SuperSpectrogram::Size GetSize() const override;

private:
    wxMemoryDC mDc;
    WxDrawingContext mDrawingContext;
};
