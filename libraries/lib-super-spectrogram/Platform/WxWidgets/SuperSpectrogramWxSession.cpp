/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramWxSession.cpp

  Guilherme Pavelski

**********************************************************************/

#include "Platform/WxWidgets/SuperSpectrogramWxSession.h"
#include "Platform/WxWidgets/WxDispatcher.h"
#include "Controller/SuperSpectrogramController.h"
#include "DataAdapter/SuperSpectrogramExportCoordinator.h"

//------------------------------------------------------------
// Construction / Destruction
//------------------------------------------------------------
SuperSpectrogramWxSession::SuperSpectrogramWxSession(
   AudacityProject& project,
   wxWindow* parent)
   :
   mProject(project),
   mParent(parent)
{
}

SuperSpectrogramWxSession::~SuperSpectrogramWxSession()
{
   Destroy();
}

//------------------------------------------------------------
// Public API
//------------------------------------------------------------
void SuperSpectrogramWxSession::Show()
{
   if (mView) {
      mView->Raise();
      mView->SetFocus();
      return;
   }

   Create();
}

bool SuperSpectrogramWxSession::InitializeAudio()
{
   mAudio.reset();

   if (!mAudioExtractor)
      return false;

   auto result = mAudioExtractor->Extract();

   using Status =
      SuperSpectrogramAudioExtractor::AudioExtractionResult::Status;

   switch (result.status)
   {
   case Status::Success:
      break;

   case Status::RateTooLow:
      wxMessageBox(
         "Sampling rate too low (min 8820 Hz)",
         "Super Spectrogram",
         wxOK | wxICON_ERROR
      );
      return false;

   case Status::TooShort:
      wxMessageBox(
         "Not enough samples selected.",
         "Super Spectrogram",
         wxOK | wxICON_ERROR
      );
      return false;

   case Status::MismatchedSampleRate:
      wxMessageBox(
         "Tracks must share same sample rate.",
         "Super Spectrogram",
         wxOK | wxICON_ERROR
      );
      return false;

   case Status::ReadError:
      wxMessageBox(
         "Audio analysis failed. Try rendering or resetting processing.",
         "Super Spectrogram",
         wxOK | wxICON_ERROR
      );
      return false;

   case Status::Truncated:
      wxMessageBox(
         "Audio truncated for analysis.",
         "Super Spectrogram",
         wxOK | wxICON_WARNING
      );
      break;

   case Status::NoSelection:
      wxMessageBox(
         "No audio selected.",
         "Super Spectrogram",
         wxOK | wxICON_WARNING
      );
      return false;
   }

   if (!result.data)
      return false;

   mAudio = OwnedAudioData{
       std::move(*result.data),
       result.length,
       result.rate
   };

   return true;
}

SuperSpectrogram::AudioData
SuperSpectrogramWxSession::GetAudio() const
{
   if (!mAudio)
      return {};

   return {
       mAudio->data.get(),
       mAudio->length,
       mAudio->rate
   };
}

SuperSpectrogramConfig& SuperSpectrogramWxSession::GetConfig()
{
   return *mConfig;
}

const SuperSpectrogramConfig& SuperSpectrogramWxSession::GetConfig() const
{
   return *mConfig;
}

//------------------------------------------------------------
// Lifecycle
//------------------------------------------------------------
void SuperSpectrogramWxSession::Create()
{
   // --- Core services ---
   mAudioExtractor =
      std::make_unique<SuperSpectrogramAudioExtractor>(mProject);

   mExportService =
      std::make_unique<SuperSpectrogramExportService>();

   mModel =
      std::make_unique<SuperSpectrogramModel>();

   mConfigRepository =
      std::make_unique<WxConfigRepository>();

   mConfig = std::make_unique<SuperSpectrogramConfig>(
      mConfigRepository->Load()
   );

   // ------------------------------------------------------------
   // Resolve window geometry from config
   // ------------------------------------------------------------
   wxSize size(
      SuperSpectrogramConstants::UI::kDefaultWidth,
      SuperSpectrogramConstants::UI::kDefaultHeight
   );

   wxPoint pos{ 150, 150 };

   if (mConfig->window.valid)
   {
      size = wxSize(
         mConfig->window.width,
         mConfig->window.height
      );

      if (mConfig->window.posX != wxDefaultCoord &&
         mConfig->window.posY != wxDefaultCoord)
      {
         pos = wxPoint(
            mConfig->window.posX,
            mConfig->window.posY
         );
      }
   }

   // --- View ---
   mView = new SuperSpectrogramWxView(
      mParent,
      wxID_ANY,
      XO("Super Spectrogram"),
      pos
   );

   mView->SetSize(size);

   // --- Dispatcher ---
   mDispatcher = std::make_unique<WxDispatcher>(*mView);

   // -- Export Coordinator --
   mExportCoordinator =
      std::make_unique<SuperSpectrogramExportCoordinator>(
         *mExportService,
         *mDispatcher
      );

   // ------------------------------------------------------------
   // Persist window geometry on resize
   // ------------------------------------------------------------
   mView->Bind(wxEVT_SIZE, [this](wxSizeEvent& evt) {
      if (!mView || !mConfig)
         return;

      // Avoid saving maximized state as raw size
      if (!mView->IsMaximized())
      {
         auto size = mView->GetSize();
         auto pos = mView->GetPosition();

         auto& win = mConfig->window;
         win.width = size.GetWidth();
         win.height = size.GetHeight();
         win.posX = pos.x;
         win.posY = pos.y;
         win.valid = true;

         mConfigRepository->Save(*mConfig);
      }

      evt.Skip();
      });

   // --- Controller ---
   mController = std::make_unique<SuperSpectrogramController>(
      *mModel,
      *this,
      *mView,
      *mView,
      *mExportCoordinator
   );

   mController->BindView();

   if (!mController->Initialize()) {
      Destroy();
      return;
   }

   // ------------------------------------------------------------
   // Save geometry on close as well (final snapshot)
   // ------------------------------------------------------------
   mView->Bind(wxEVT_CLOSE_WINDOW, [this](wxCloseEvent& evt) {
      if (mView && mConfig && !mView->IsMaximized())
      {
         auto size = mView->GetSize();
         auto pos = mView->GetPosition();

         auto& win = mConfig->window;
         win.width = size.GetWidth();
         win.height = size.GetHeight();
         win.posX = pos.x;
         win.posY = pos.y;
         win.valid = true;

         mConfigRepository->Save(*mConfig);
      }

      Destroy();
      evt.Skip();
      });

   mView->Show(true);
}

void SuperSpectrogramWxSession::Destroy()
{
   // Stop the controller while its dependencies are still alive.
   mController.reset();

   // Release the dispatcher before destroying its event handler.
   mDispatcher.reset();

   if (mView)
   {
      mView->Destroy();
      mView = nullptr;
   }

   mAudioExtractor.reset();
   mModel.reset();
   mExportService.reset();

   mConfig.reset();
   mConfigRepository.reset();
   mAudio.reset();
}

void SuperSpectrogramWxSession::SaveWindowGeometry()
{
   if (!mView || !mConfig)
      return;

   auto size = mView->GetSize();
   auto pos = mView->GetPosition();

   auto& win = mConfig->window;
   win.width = size.GetWidth();
   win.height = size.GetHeight();
   win.posX = pos.x;
   win.posY = pos.y;
   win.valid = true;

   mConfigRepository->Save(*mConfig);
}

void SuperSpectrogramWxSession::SaveConfig()
{
   if (!mConfigRepository || !mConfig)
      return;

   mConfigRepository->Save(*mConfig);
}
