/**********************************************************************

  Audacity: A Digital Audio Editor

  FFTWContainer.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>
#include <vector>

#include "fftw3.h"
#include "Model/FFTData.h"

class FFTWContainer {
public:
   explicit FFTWContainer(int numSegments, int windowLength);
   ~FFTWContainer();

   FFTWContainer(const FFTWContainer&) = delete;
   FFTWContainer& operator=(const FFTWContainer&) = delete;

   FFTData& operator[](std::size_t i) { return container[i]; }
   const FFTData& operator[](std::size_t i) const { return container[i]; }

   std::vector<FFTData>& data() { return container; }
   const std::vector<FFTData>& data() const { return container; }

   std::size_t size() const { return container.size(); }

private:
   std::vector<FFTData> container;
};
