/**********************************************************************

  Audacity: A Digital Audio Editor

  ISuperSpectrogramModel.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <cstddef>
#include <vector>

#include "Core/Types/SuperSpectrogramAnalysisParameters.h"
#include "Core/Types/SuperSpectrogramFrame.h"

class ISuperSpectrogramModel
{
public:
    virtual ~ISuperSpectrogramModel() = default;

    virtual SuperSpectrogramFrame ComputeFrame(
        const float* data,
        std::size_t length,
        double sampleRate,
        const SuperSpectrogramAnalysisParameters& params
    ) = 0;

    virtual const std::vector<std::vector<double>>&
    GetMatrix() const = 0;
};
