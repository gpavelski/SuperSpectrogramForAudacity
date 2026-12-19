/**********************************************************************

  Audacity: A Digital Audio Editor

  WxConfigRepository.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Config/IConfigRepository.h"

class WxConfigRepository : public IConfigRepository
{
public:

    SuperSpectrogramConfig Load() override;

    void Save(
        const SuperSpectrogramConfig& config
    ) override;

private:

    static constexpr const char* kConfigPath =
        "/SuperSpectrogram";
};
