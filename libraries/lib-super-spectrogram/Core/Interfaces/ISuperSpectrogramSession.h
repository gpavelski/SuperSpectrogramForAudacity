/**********************************************************************

  Audacity: A Digital Audio Editor

  ISuperSpectrogramSession.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include "Config/SuperSpectrogramConfig.h"
#include "Core/Types/SuperSpectrogramAudioData.h"

class ISuperSpectrogramSession
{
public:
    virtual ~ISuperSpectrogramSession() = default;

    virtual bool InitializeAudio() = 0;

    virtual SuperSpectrogram::AudioData GetAudio() const = 0;

    virtual SuperSpectrogramConfig& GetConfig() = 0;

    virtual const SuperSpectrogramConfig& GetConfig() const = 0;

    virtual void SaveConfig() = 0;
};
