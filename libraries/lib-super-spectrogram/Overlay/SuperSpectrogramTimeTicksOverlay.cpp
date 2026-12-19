/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramTimeTicksOverlay.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Overlay/SuperSpectrogramTimeTicksOverlay.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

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

   constexpr double kTargetPixelsPerTick = 80.0;

   constexpr int kLabelBottomMargin = 2;
   constexpr int kLabelBackgroundPaddingX = 4;
   constexpr int kLabelBackgroundPaddingY = 2;

   constexpr double kSecondTickSteps[] = {
       0.005, 0.01, 0.05, 0.1, 0.5, 1, 2, 5,
       10, 20, 30, 60, 120, 300, 600, 1800
   };

   constexpr double kSampleTickSteps[] = {
       1, 10, 50, 100, 500, 1000, 5000,
       10000, 50000, 100000, 500000, 1000000
   };

   //--------------------------------------------------------
   // Select a tick interval based on available pixel spacing
   //--------------------------------------------------------
   template <std::size_t N>
   double SelectTickStep(
      const double(&steps)[N],
      double unitsPerPixel)
   {
      if (unitsPerPixel <= 0.0)
         return steps[N - 1];

      const double minimumStep =
         kTargetPixelsPerTick * unitsPerPixel;

      for (double step : steps)
      {
         if (step >= minimumStep)
            return step;
      }

      return steps[N - 1];
   }

   //--------------------------------------------------------
   // Format time labels
   //--------------------------------------------------------
   std::string FormatTimeLabel(double seconds)
   {
      std::ostringstream stream;

      if (seconds < 60.0)
      {
         stream << std::setprecision(6)
            << std::defaultfloat
            << seconds;
      }
      else
      {
         const auto minutes =
            static_cast<long long>(std::floor(seconds / 60.0));

         const auto remainingSeconds =
            static_cast<long long>(
               std::floor(std::fmod(seconds, 60.0) + 0.5)
               );

         stream << minutes << ':'
            << std::setfill('0') << std::setw(2)
            << remainingSeconds;
      }

      return stream.str();
   }

   //--------------------------------------------------------
   // Format sample labels
   //--------------------------------------------------------
   std::string FormatSampleLabel(double samples)
   {
      std::ostringstream stream;

      stream << std::fixed
         << std::setprecision(0)
         << samples;

      return stream.str();
   }
}

//------------------------------------------------------------
// Constructor
//------------------------------------------------------------
SuperSpectrogramTimeTicksOverlay::SuperSpectrogramTimeTicksOverlay(
   SuperSpectrogramConfig::TimeTickMode mode)
   : m_mode(mode)
{
}

//------------------------------------------------------------
// Public API
//------------------------------------------------------------
void SuperSpectrogramTimeTicksOverlay::SetMode(
   SuperSpectrogramConfig::TimeTickMode mode)
{
   m_mode = mode;
}

//------------------------------------------------------------
// Enable / Disable
//------------------------------------------------------------
void SuperSpectrogramTimeTicksOverlay::SetEnabled(bool enabled)
{
   m_enabled = enabled;
}

//------------------------------------------------------------
// Rendering
//------------------------------------------------------------
void SuperSpectrogramTimeTicksOverlay::Render(
   SuperSpectrogram::IDrawingContext& dc,
   const SuperSpectrogram::Size& size,
   const SuperSpectrogramDataAdapter& data,
   const SuperSpectrogramViewport& viewport
) const
{
   if (!m_enabled ||
      m_mode == SuperSpectrogramConfig::TimeTickMode::None ||
      size.width <= 0 ||
      size.height <= 0 ||
      data.GetAnalysisNumSamples() == 0 ||
      data.GetNormalized().empty())
   {
      return;
   }

   const std::size_t numFrames = data.Cols();

   if (numFrames == 0)
      return;

   const double viewLeftFrame = viewport.GetLeft();
   const double viewRightFrame = viewport.GetRight();

   const double frameSpan =
      viewRightFrame - viewLeftFrame;

   if (frameSpan <= 0.0)
      return;

   dc.SetFont(SuperSpectrogram::Font{
       kFontSize, false, false
      });

   dc.SetTextColor(kWhite);

   //--------------------------------------------------------
   // Mode: SECONDS
   //--------------------------------------------------------
   if (m_mode == SuperSpectrogramConfig::TimeTickMode::Seconds)
   {
      const double maxFrequency =
         data.GetAnalysisMaxFreq();

      if (maxFrequency <= 0.0)
         return;

      const double totalDuration =
         static_cast<double>(data.GetAnalysisNumSamples()) /
         (2.0 * maxFrequency);

      const double viewLeftTime =
         (viewLeftFrame / numFrames) * totalDuration;

      const double viewRightTime =
         (viewRightFrame / numFrames) * totalDuration;

      const double viewWidthSec =
         viewRightTime - viewLeftTime;

      if (viewWidthSec <= 0.0)
         return;

      const double secondsPerPixel =
         viewWidthSec / size.width;

      const double step =
         SelectTickStep(kSecondTickSteps, secondsPerPixel);

      double tick =
         std::ceil(viewLeftTime / step) * step;

      while (tick <= viewRightTime)
      {
         const double fx =
            (tick - viewLeftTime) /
            viewWidthSec * size.width;

         DrawTickLabel(
            dc,
            size,
            fx,
            FormatTimeLabel(tick)
         );

         tick += step;
      }
   }

   //--------------------------------------------------------
   // Mode: SAMPLES
   //--------------------------------------------------------
   else if (m_mode == SuperSpectrogramConfig::TimeTickMode::Samples)
   {
      const double samplesPerFrame =
         static_cast<double>(data.GetOriginalNumSamples()) /
         numFrames;

      if (samplesPerFrame <= 0.0)
         return;

      const double viewLeftSample =
         viewLeftFrame * samplesPerFrame;

      const double viewRightSample =
         viewRightFrame * samplesPerFrame;

      const double viewWidthSamples =
         viewRightSample - viewLeftSample;

      if (viewWidthSamples <= 0.0)
         return;

      const double samplesPerPixel =
         viewWidthSamples / size.width;

      const double step =
         SelectTickStep(kSampleTickSteps, samplesPerPixel);

      double tick =
         std::ceil(viewLeftSample / step) * step;

      while (tick <= viewRightSample)
      {
         const double fx =
            (tick - viewLeftSample) /
            viewWidthSamples * size.width;

         DrawTickLabel(
            dc,
            size,
            fx,
            FormatSampleLabel(tick)
         );

         tick += step;
      }
   }
}

//------------------------------------------------------------
// Draw tick label
//------------------------------------------------------------
void SuperSpectrogramTimeTicksOverlay::DrawTickLabel(
   SuperSpectrogram::IDrawingContext& dc,
   const SuperSpectrogram::Size& size,
   double fx,
   const std::string& label
) const
{
   const SuperSpectrogram::Size textSize =
      dc.MeasureText(label);

   const int x =
      static_cast<int>(fx - textSize.width / 2.0);

   const int y =
      size.height - textSize.height - kLabelBottomMargin;

   // Draw an opaque black background without an outline.
   dc.SetBrush(kBlack);
   dc.SetPen(kTransparent, 0.0);

   dc.DrawRectangle({
       x - kLabelBackgroundPaddingX / 2,
       y - 1,
       textSize.width + kLabelBackgroundPaddingX,
       textSize.height + kLabelBackgroundPaddingY
      });

   dc.DrawText(label, { x, y });
}
