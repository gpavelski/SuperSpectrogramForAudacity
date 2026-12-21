/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramModel.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include "Core/Interfaces/ISuperSpectrogramModel.h"
#include "Config/SuperSpectrogramConstants.h"
#include "Model/STFTProcessor.h"

class SuperSpectrogramModel : public ISuperSpectrogramModel
{
public:
    SuperSpectrogramModel();

    SuperSpectrogramFrame ComputeFrame(
        const float* data,
        std::size_t length,
        double sampleRate,
        const SuperSpectrogramAnalysisParameters& params
    ) override;

    const std::vector<std::vector<double>>&
    GetMatrix() const override;

    double GetAnalysisMaxFreq() const;
    std::size_t GetAnalysisNumSamples() const;

private:
    void Compute(
        const float* data,
        std::size_t length,
        double sampleRate,
        const SuperSpectrogramAnalysisParameters& params
    );

    std::vector<std::vector<double>> mMatrix;

    double mMaxFreq{};
    std::size_t mNumSamples{};

    static double MapDetailToTargetRate(std::size_t detailLevel)
    {
        auto it =
            SuperSpectrogramConstants::Model::kDetailToTargetRate.find(
                detailLevel
            );

        if (it == SuperSpectrogramConstants::Model::kDetailToTargetRate.end())
            throw std::invalid_argument("Invalid detail level");

        return it->second;
    }
};


