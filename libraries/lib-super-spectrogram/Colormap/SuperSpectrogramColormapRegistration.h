/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramColormapRegistration.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <string>
#include <utility>

#include "Colormap/SuperSpectrogramColormapRegistry.h"

class ColormapRegistrar
{
public:
   ColormapRegistrar(
      std::string id,
      std::string name,
      SuperSpectrogramColormapRegistry::Factory factory)
   {
      SuperSpectrogramColormapRegistry::Instance().Register(
         id,
         name,
         std::move(factory)
      );
   }
};
