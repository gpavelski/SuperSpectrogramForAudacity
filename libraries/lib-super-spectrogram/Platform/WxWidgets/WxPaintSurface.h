/**********************************************************************

  Audacity: A Digital Audio Editor

  WxPaintSurface.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <wx/dcbuffer.h>
#include <wx/window.h>

#include "Core/Interfaces/IPaintSurface.h"
#include "Platform/WxWidgets/WxDrawingContext.h"


class WxPaintSurface final :
    public SuperSpectrogram::IPaintSurface
{
public:
    explicit WxPaintSurface(wxWindow* window);

    SuperSpectrogram::IDrawingContext& GetDrawingContext() override;
    SuperSpectrogram::Size GetSize() const override;

private:
    wxAutoBufferedPaintDC mDc;
    WxDrawingContext mDrawingContext;
};
