/**********************************************************************

  Audacity: A Digital Audio Editor

  WxDrawingContext.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Platform/WxWidgets/WxDrawingContext.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

#include <wx/brush.h>
#include <wx/colour.h>
#include <wx/font.h>
#include <wx/image.h>
#include <wx/pen.h>

WxDrawingContext::WxDrawingContext(wxDC& dc)
    : mDc(dc)
{
}

//------------------------------------------------------------
// Conversion helpers
//------------------------------------------------------------

wxColour WxDrawingContext::ToWxColor(
    const SuperSpectrogram::Color& color)
{
    return wxColour(
        color.r,
        color.g,
        color.b,
        color.a
    );
}

wxString WxDrawingContext::ToWxString(
    const std::string& text)
{
    return wxString::FromUTF8(text.c_str());
}

//------------------------------------------------------------
// Drawing state
//------------------------------------------------------------

void WxDrawingContext::SetPen(
    const SuperSpectrogram::Color& color,
    double width)
{
    const int penWidth = std::max(
        1,
        static_cast<int>(std::lround(width))
    );

    mDc.SetPen(wxPen(ToWxColor(color), penWidth));
}

void WxDrawingContext::SetBrush(
    const SuperSpectrogram::Color& color)
{
    mDc.SetBrush(wxBrush(ToWxColor(color)));
}

void WxDrawingContext::SetFont(
    const SuperSpectrogram::Font& font)
{
    wxFontInfo info(std::max(1, font.size));

    info.Bold(font.bold);
    info.Italic(font.italic);

    mDc.SetFont(wxFont(info));
}

void WxDrawingContext::SetTextColor(
    const SuperSpectrogram::Color& color)
{
    mDc.SetTextForeground(ToWxColor(color));
}

//------------------------------------------------------------
// Text measurement
//------------------------------------------------------------

SuperSpectrogram::Size WxDrawingContext::MeasureText(
    const std::string& text) const
{
    wxCoord width = 0;
    wxCoord height = 0;

    mDc.GetTextExtent(
        ToWxString(text),
        &width,
        &height
    );

    return {
        static_cast<int>(width),
        static_cast<int>(height)
    };
}

//------------------------------------------------------------
// Primitive drawing
//------------------------------------------------------------

void WxDrawingContext::DrawLine(
    const SuperSpectrogram::Point& from,
    const SuperSpectrogram::Point& to)
{
    mDc.DrawLine(
        from.x,
        from.y,
        to.x,
        to.y
    );
}

void WxDrawingContext::DrawRectangle(
    const SuperSpectrogram::Rect& rect)
{
    mDc.DrawRectangle(
        rect.x,
        rect.y,
        rect.width,
        rect.height
    );
}

void WxDrawingContext::DrawText(
    const std::string& text,
    const SuperSpectrogram::Point& position)
{
    mDc.DrawText(
        ToWxString(text),
        position.x,
        position.y
    );
}

//------------------------------------------------------------
// Surface operations
//------------------------------------------------------------

void WxDrawingContext::Clear(
    const SuperSpectrogram::Color& color)
{
    mDc.SetBackground(wxBrush(ToWxColor(color)));
    mDc.Clear();
}

void WxDrawingContext::DrawImage(
    const SuperSpectrogram::ImageBuffer& image,
    const SuperSpectrogram::Point& position)
{
    if (!image.IsValid())
        return;

    wxImage wxImageBuffer(
        image.width,
        image.height,
        false
    );

    unsigned char* rgb = wxImageBuffer.GetData();

    if (!rgb)
        return;

    wxImageBuffer.InitAlpha();

    unsigned char* alpha = wxImageBuffer.GetAlpha();

    if (!alpha)
        return;

    const std::size_t pixelCount = image.pixels.size();

    for (std::size_t i = 0; i < pixelCount; ++i)
    {
        const auto& pixel = image.pixels[i];

        const std::size_t rgbIndex = i * 3;

        rgb[rgbIndex]     = pixel.r;
        rgb[rgbIndex + 1] = pixel.g;
        rgb[rgbIndex + 2] = pixel.b;

        alpha[i] = pixel.a;
    }

    const wxBitmap bitmap(wxImageBuffer);

    if (!bitmap.IsOk())
        return;

    mDc.DrawBitmap(
        bitmap,
        position.x,
        position.y,
        true
    );
}
