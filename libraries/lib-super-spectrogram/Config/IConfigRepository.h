/**********************************************************************

  Audacity: A Digital Audio Editor

  IConfigRepository.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Config/SuperSpectrogramConfig.h"

class IConfigRepository
{
public:
    virtual ~IConfigRepository() = default;

    virtual SuperSpectrogramConfig Load() = 0;

    virtual void Save(
        const SuperSpectrogramConfig& config
    ) = 0;
};
