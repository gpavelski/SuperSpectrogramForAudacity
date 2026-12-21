/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramFrame.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <cstddef>
#include <vector>


struct SuperSpectrogramFrame
{
    std::vector<std::vector<double>> matrix;

    // Analysis-domain metadata
    double analysisMaxFreq = 0.0;
    std::size_t analysisNumSamples = 0;

    // Source-domain metadata
    std::size_t originalNumSamples = 0;
    double originalSampleRate = 0.0;
};
