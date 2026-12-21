/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramModel.cpp

  Guilherme Pavelski

**********************************************************************/

#include "Model/SuperSpectrogramModel.h"

#include <stdexcept>

SuperSpectrogramModel::SuperSpectrogramModel() = default;


void SuperSpectrogramModel::Compute(
    const float* data,
    std::size_t length,
    double sampleRate,
    const SuperSpectrogramAnalysisParameters& params
)
{
    if (!data || length == 0 || sampleRate <= 0.0)
        throw std::invalid_argument("Invalid audio input.");

    const double targetRate =
        MapDetailToTargetRate(params.detailLevel);

    // Decimation
    Decimator decimator(sampleRate, targetRate);
    auto decimatedSignal = decimator.process(data, length);

    // STFT
    STFTProcessor stftProcessor(params.detailLevel);
    stftProcessor.setLowerThreshold(params.noiseFloor);

    auto matrix = stftProcessor.processFullSTFTMatrix(decimatedSignal);

    // Commit the new result only after computation succeeds.
    mMatrix = std::move(matrix);

    // Analysis metadata
    mMaxFreq = targetRate / 2.0;
    mNumSamples = stftProcessor.getResizedSignalLength();
}


SuperSpectrogramFrame SuperSpectrogramModel::ComputeFrame(
    const float* data,
    std::size_t length,
    double sampleRate,
    const SuperSpectrogramAnalysisParameters& params
)
{
    Compute(data, length, sampleRate, params);

    SuperSpectrogramFrame frame;

    frame.matrix = mMatrix;

    frame.analysisMaxFreq = mMaxFreq;
    frame.analysisNumSamples = mNumSamples;

    frame.originalNumSamples = length;
    frame.originalSampleRate = sampleRate;

    return frame;
}


const std::vector<std::vector<double>>&
SuperSpectrogramModel::GetMatrix() const
{
    return mMatrix;
}


double SuperSpectrogramModel::GetAnalysisMaxFreq() const
{
    return mMaxFreq;
}


std::size_t SuperSpectrogramModel::GetAnalysisNumSamples() const
{
    return mNumSamples;
}

