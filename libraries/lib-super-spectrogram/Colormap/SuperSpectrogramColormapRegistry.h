/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramColormapRegistry.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "Colormap/SuperSpectrogramColormap.h"

class SuperSpectrogramColormapRegistry
{
public:
   using Factory = std::function<std::unique_ptr<IColormap>()>;

   struct Entry
   {
      std::string id;
      std::string displayName;
      Factory factory;
   };

   static SuperSpectrogramColormapRegistry& Instance();

   void Register(
      const std::string& id,
      const std::string& displayName,
      Factory factory);

   std::unique_ptr<IColormap> Create(
      const std::string& id) const;

   const std::vector<Entry>& GetEntries() const;

private:
   std::vector<Entry> mEntries;
};

