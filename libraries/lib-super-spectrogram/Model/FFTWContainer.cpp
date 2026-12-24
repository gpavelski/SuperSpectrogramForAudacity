/**********************************************************************

  Audacity: A Digital Audio Editor

  FFTWContainer.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Model/FFTWContainer.h"

#include <stdexcept>

FFTWContainer::FFTWContainer(int numSegments, int windowLength)
   : container(numSegments)
{
   if (numSegments < 0 || windowLength <= 0)
      throw std::invalid_argument("Invalid FFTW container dimensions");

   for (auto& instance : container) {
      instance.signal = FFTWBuffer(
         static_cast<std::size_t>(windowLength));

      instance.result = FFTWBuffer(
         static_cast<std::size_t>(windowLength));

      instance.plan = fftw_plan_dft_1d(
         windowLength,
         instance.signal.get(),
         instance.result.get(),
         FFTW_FORWARD,
         FFTW_ESTIMATE);

      if (!instance.plan)
         throw std::runtime_error("Failed to create FFTW plan");
   }
}

FFTWContainer::~FFTWContainer() = default;

