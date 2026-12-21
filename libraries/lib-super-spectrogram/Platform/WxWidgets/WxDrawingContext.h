/**********************************************************************

  Audacity: A Digital Audio Editor

  WxDrawingContext.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <wx/dc.h>

#include "Core/Interfaces/IDrawingContext.h"


class WxDrawingContext final :
    public SuperSpectrogram::IDrawingContext
{
public:
    explicit WxDrawingContext(wxDC& dc);

    void SetPen(
        const SuperSpectrogram::Color& color,
        double width) override;

    void SetBrush(
        const SuperSpectrogram::Color& color) override;

    void SetFont(
        const SuperSpectrogram::Font& font) override;

    void SetTextColor(
        const SuperSpectrogram::Color& color) override;

    SuperSpectrogram::Size MeasureText(
        const std::string& text) const override;

    void DrawLine(
        const SuperSpectrogram::Point& from,
        const SuperSpectrogram::Point& to) override;

    void DrawRectangle(
        const SuperSpectrogram::Rect& rect) override;

    void DrawText(
        const std::string& text,
        const SuperSpectrogram::Point& position) override;

    void Clear(
        const SuperSpectrogram::Color& color) override;

    void DrawImage(
        const SuperSpectrogram::ImageBuffer& image,
        const SuperSpectrogram::Point& position) override;

private:
    static wxColour ToWxColor(
        const SuperSpectrogram::Color& color);

    static wxString ToWxString(
        const std::string& text);

private:
    wxDC& mDc;
};
