/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramNotesLinesOverlay.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Overlay/SuperSpectrogramNotesLinesOverlay.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>

//------------------------------------------------------------
// Drawing constants
//------------------------------------------------------------
namespace
{
   constexpr SuperSpectrogram::Color kWhite{
       255, 255, 255, 255
   };

   constexpr SuperSpectrogram::Color kBlack{
       0, 0, 0, 255
   };

   constexpr SuperSpectrogram::Color kTransparent{
       0, 0, 0, 0
   };

   constexpr int kFontSize = 8;
   constexpr int kLineWidth = 1;

   constexpr int kLabelLeft = 5;
   constexpr int kLabelBackgroundLeft = 2;
   constexpr int kLabelBackgroundPaddingX = 6;
   constexpr int kLabelBackgroundPaddingY = 2;
   constexpr int kLabelSpacing = 4;
}

//------------------------------------------------------------
// Constructor
//------------------------------------------------------------
SuperSpectrogramNotesLinesOverlay::SuperSpectrogramNotesLinesOverlay(
   SuperSpectrogramConfig::NoteNaming style)
   : m_style(style)
{
   RebuildLabels(style);
}

//------------------------------------------------------------
// Enable / Disable
//------------------------------------------------------------
void SuperSpectrogramNotesLinesOverlay::SetEnabled(bool enabled)
{
   m_enabled = enabled;
}

//------------------------------------------------------------
// Update naming strategy
//------------------------------------------------------------
void SuperSpectrogramNotesLinesOverlay::SetNoteNamingStyle(
   SuperSpectrogramConfig::NoteNaming style)
{
   if (m_style == style)
      return;

   m_style = style;
   RebuildLabels(style);
}

//------------------------------------------------------------
// Label generation
//------------------------------------------------------------
void SuperSpectrogramNotesLinesOverlay::RebuildLabels(
   SuperSpectrogramConfig::NoteNaming style)
{
   const auto* names =
      &SuperSpectrogramConstants::Notes::kMixedNames;

   switch (style)
   {
   case SuperSpectrogramConfig::NoteNaming::Sharps:
      names = &SuperSpectrogramConstants::Notes::kSharpNames;
      break;

   case SuperSpectrogramConfig::NoteNaming::Flats:
      names = &SuperSpectrogramConstants::Notes::kFlatNames;
      break;

   case SuperSpectrogramConfig::NoteNaming::Mixed:
      names = &SuperSpectrogramConstants::Notes::kMixedNames;
      break;

   default:
      break;
   }

   m_labels.clear();

   m_labels.reserve(
      SuperSpectrogramConstants::Notes::kMaxNote -
      SuperSpectrogramConstants::Notes::kMinNote + 2
   );

   m_labels.emplace_back("sil");

   for (int note = SuperSpectrogramConstants::Notes::kMinNote;
      note <= SuperSpectrogramConstants::Notes::kMaxNote;
      ++note)
   {
      const int pitch = note % 12;
      const int octave = note / 12;

      m_labels.emplace_back(
         std::string((*names)[pitch]) + std::to_string(octave)
      );
   }
}

//------------------------------------------------------------
// Frequency conversion
//------------------------------------------------------------
double SuperSpectrogramNotesLinesOverlay::FreqToWidgetY(
   double freq,
   const SuperSpectrogram::Size& size,
   const SuperSpectrogramDataAdapter& data,
   const SuperSpectrogramViewport& viewport
) const
{
   const double fNyq = data.GetAnalysisMaxFreq();
   const std::size_t rows = data.Rows();

   if (fNyq <= 0.0 ||
      rows < 2 ||
      size.height <= 0)
   {
      return -1.0;
   }

   if (freq < 0.0 || freq > fNyq)
      return -1.0;

   const double top = viewport.GetTop();
   const double bottom = viewport.GetBottom();
   const double visibleRows = bottom - top;

   if (visibleRows <= 0.0)
      return -1.0;

   // Matrix already inverted:
   // high frequencies -> small row indices
   // low frequencies  -> large row indices
   const double binIndex =
      ((fNyq - freq) / fNyq) * (rows - 1);

   if (binIndex < top || binIndex > bottom)
      return -1.0;

   const double relativePosition =
      (binIndex - top) / visibleRows;

   return relativePosition * size.height;
}

//------------------------------------------------------------
// Overlay Rendering
//------------------------------------------------------------
void SuperSpectrogramNotesLinesOverlay::Render(
   SuperSpectrogram::IDrawingContext& dc,
   const SuperSpectrogram::Size& size,
   const SuperSpectrogramDataAdapter& data,
   const SuperSpectrogramViewport& viewport
) const
{
   if (!m_enabled ||
      size.width <= 0 ||
      size.height <= 0 ||
      data.GetNormalized().empty())
   {
      return;
   }

   const auto& freqs =
      SuperSpectrogramConstants::Notes::kFrequencies;

   // The labels array contains one additional "sil" entry.
   // Do not access a label if its corresponding index is unavailable.
   const std::size_t count =
      std::min(freqs.size(), m_labels.size());

   if (count == 0)
      return;

   dc.SetFont(SuperSpectrogram::Font{ kFontSize, false, false });
   dc.SetTextColor(kWhite);

   dc.SetPen(kWhite, kLineWidth);
   dc.SetBrush(kTransparent);

   double lastLabelY = -1e9;

   for (std::size_t index = count; index-- > 0;)
   {
      const double y = FreqToWidgetY(
         freqs[index], size, data, viewport
      );

      if (y < 0.0)
         continue;

      const int lineY = static_cast<int>(y);

      dc.DrawLine(
         { 0, lineY },
         { size.width, lineY }
      );

      const std::string& label = m_labels[index];

      const SuperSpectrogram::Size textSize =
         dc.MeasureText(label);

      const double labelY =
         y - textSize.height - 2.0;

      if (labelY < lastLabelY + textSize.height + kLabelSpacing)
         continue;

      const int textY = static_cast<int>(labelY);

      // Draw the opaque background without a visible outline.
      dc.SetBrush(kBlack);
      dc.SetPen(kTransparent, 0.0);

      dc.DrawRectangle({
          kLabelBackgroundLeft,
          textY - 1,
          textSize.width + kLabelBackgroundPaddingX,
          textSize.height + kLabelBackgroundPaddingY
         });

      // Restore the line pen for subsequent note lines.
      dc.SetPen(kWhite, kLineWidth);
      dc.SetBrush(kTransparent);

      dc.DrawText(label, {
          kLabelLeft,
          textY
         });

      lastLabelY = labelY;
   }
}
