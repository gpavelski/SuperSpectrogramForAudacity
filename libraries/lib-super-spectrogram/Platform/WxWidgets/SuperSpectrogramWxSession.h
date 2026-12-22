/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramWxSession.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <memory>
#include <optional>

#include <wx/event.h>
#include <wx/weakref.h>
#include <wx/window.h>

#include "AudioExtractor/SuperSpectrogramAudioExtractor.h"
#include "Config/SuperSpectrogramConfig.h"
#include "Core/Interfaces/IConfigRepository.h"
#include "Core/Interfaces/IDispatcher.h"
#include "Core/Interfaces/ISuperSpectrogramSession.h"
#include "DataAdapter/SuperSpectrogramExportService.h"
#include "Model/SuperSpectrogramModel.h"
#include "Platform/WxWidgets/WxConfigRepository.h"
#include "Platform/WxWidgets/SuperSpectrogramWxView.h"

class SuperSpectrogramController;
class SuperSpectrogramExportCoordinator;
class SuperSpectrogramWxView;
class AudacityProject;


class SUPER_SPECTROGRAM_API SuperSpectrogramWxSession
   : public ISuperSpectrogramSession
{
public:
   explicit SuperSpectrogramWxSession(
      AudacityProject& project,
      wxWindow* parent);

   ~SuperSpectrogramWxSession();

   // UI entry point
   void Show();

   struct OwnedAudioData
   {
      Floats data;
      std::size_t length = 0;
      double rate = 0.0;
   };

   // Audio ownership (Session = source of truth)
   bool InitializeAudio() override;

   SuperSpectrogram::AudioData GetAudio() const override;

   SuperSpectrogramConfig& GetConfig() override;

   const SuperSpectrogramConfig& GetConfig() const override;

   void SaveConfig() override;

private:
   void Create();
   void Destroy(bool destroyView = true);

   void SaveWindowGeometry();

private:
   AudacityProject& mProject;
   wxWindow* mParent = nullptr;

   // View (owned, raw pointer due to wx lifetime rules)
   wxWeakRef<SuperSpectrogramWxView> mView;

   // Core components
   std::unique_ptr<SuperSpectrogramAudioExtractor> mAudioExtractor;
   std::unique_ptr<SuperSpectrogramModel> mModel;
   std::unique_ptr<SuperSpectrogramExportService> mExportService;
   std::unique_ptr<IDispatcher> mDispatcher;
   std::unique_ptr<SuperSpectrogramExportCoordinator> mExportCoordinator;
   std::unique_ptr<SuperSpectrogramController> mController;

   // Persistent config (owned here now)
   std::unique_ptr<IConfigRepository> mConfigRepository;
   std::unique_ptr<SuperSpectrogramConfig> mConfig;
   std::optional<OwnedAudioData> mAudio;

};
