/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramPresentation.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Presentation/SuperSpectrogramPresentation.h"

void SuperSpectrogramPresentation::SetData(
    const SuperSpectrogramFrame& frame)
{
    mViewModel.SetData(frame);
}

void SuperSpectrogramPresentation::ResetView()
{
    mViewModel.ResetView();
}

void SuperSpectrogramPresentation::Clear()
{
    mViewModel.Clear();
}

void SuperSpectrogramPresentation::SetColormap(
    const std::string& colormapId)
{
    mViewModel.SetColormap(colormapId);
}

void SuperSpectrogramPresentation::SetNoteNamingStyle(
    SuperSpectrogramConfig::NoteNaming style)
{
    mViewModel.SetNoteNamingStyle(style);
}

void SuperSpectrogramPresentation::SetShowNoteLines(bool show)
{
    mViewModel.SetShowNoteLines(show);
}

void SuperSpectrogramPresentation::SetTimeTickMode(
    SuperSpectrogramConfig::TimeTickMode mode)
{
    mViewModel.SetTimeTickMode(mode);
}

SuperSpectrogramConfig::TimeTickMode
SuperSpectrogramPresentation::GetTimeTickMode() const
{
    return mViewModel.GetTimeTickMode();
}

std::size_t SuperSpectrogramPresentation::GetColumnCount() const
{
    return mViewModel.GetColumnCount();
}

bool SuperSpectrogramPresentation::HasData() const
{
    return mViewModel.HasData();
}

bool SuperSpectrogramPresentation::HandleMouse(
    const SuperSpectrogramMouseEvent& event,
    const SuperSpectrogram::Size& size)
{
    return mViewModel.HandleMouse(event, size);
}

bool SuperSpectrogramPresentation::HandleWheel(
    const SuperSpectrogramMouseEvent& event,
    const SuperSpectrogram::Size& size)
{
    return mViewModel.HandleWheel(event, size);
}

void SuperSpectrogramPresentation::Render(
    SuperSpectrogram::IPaintSurface& surface) const
{
    auto& drawingContext = surface.GetDrawingContext();
    const auto size = surface.GetSize();

    drawingContext.Clear({ 0, 0, 0, 255 });

    if (!mViewModel.HasData() ||
        size.width <= 0 ||
        size.height <= 0)
    {
        return;
    }

    const auto renderContext = mViewModel.BuildRenderContext();

    const auto image = mRenderer.Render(
        renderContext,
        size
    );

    if (!image.IsValid())
        return;

    drawingContext.DrawImage(image, { 0, 0 });

    mViewModel.RenderOverlays(drawingContext, size);
}
