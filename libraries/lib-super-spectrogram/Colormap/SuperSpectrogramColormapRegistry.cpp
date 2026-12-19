/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramColormapRegistry.cpp

  Guilherme Pavelski

*******************************************************************/

#include "Colormap/SuperSpectrogramColormapRegistry.h"

#include <utility>

SuperSpectrogramColormapRegistry&
SuperSpectrogramColormapRegistry::Instance()
{
   static SuperSpectrogramColormapRegistry instance;
   return instance;
}

void SuperSpectrogramColormapRegistry::Register(
   const std::string& id,
   const std::string& displayName,
   Factory factory)
{
   mEntries.push_back({
       id,
       displayName,
       std::move(factory)
      });
}

std::unique_ptr<IColormap>
SuperSpectrogramColormapRegistry::Create(
   const std::string& id) const
{
   for (const auto& entry : mEntries)
   {
      if (entry.id == id)
         return entry.factory();
   }

   return nullptr;
}

const std::vector<
   SuperSpectrogramColormapRegistry::Entry>&
   SuperSpectrogramColormapRegistry::GetEntries() const
{
   return mEntries;
}
