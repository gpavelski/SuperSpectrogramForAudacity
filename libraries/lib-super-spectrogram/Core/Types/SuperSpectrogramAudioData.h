/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramAudioData.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>

namespace SuperSpectrogram
{
    struct AudioData
    {
        const float* samples = nullptr;
        std::size_t length = 0;
        double sampleRate = 0.0;

        bool IsValid() const
        {
            return samples != nullptr
                && length > 0
                && sampleRate > 0.0;
        }
    };
}
