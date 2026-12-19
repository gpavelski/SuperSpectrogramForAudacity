/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramController.cpp

  Guilherme Pavelski

**********************************************************************/

#include "Controller/SuperSpectrogramController.h"

SuperSpectrogramController::SuperSpectrogramController(
   SuperSpectrogramExportService& exportService,
   SuperSpectrogramModel& model,
   ISuperSpectrogramSession& session,
   ISuperSpectrogramView& view,
   IDispatcher& dispatcher
)
   : m_exportService(exportService)
   , m_model(model)
   , m_session(session)
   , m_view(view)
   , m_dispatcher(dispatcher)
{
   m_exportLifetime->view = &view;
}


SuperSpectrogramController::~SuperSpectrogramController()
{
   m_view.SetConfigChangedHandler({});
   m_view.SetExportRequestedHandler({});

   // Prevent queued completion callbacks from accessing the view.
   m_exportLifetime->alive.store(false);

   // Wait until the worker has finished using the export service
   // and dispatcher.
   if (m_exportTask.valid())
      m_exportTask.wait();
}

//------------------------------------------------------------
// Initialization
//------------------------------------------------------------
bool SuperSpectrogramController::Initialize()
{
   if (!m_session.InitializeAudio())
      return false;

   m_view.ApplyConfig(m_session.GetConfig());

   Recompute();

   return true;
}

//------------------------------------------------------------
// Recompute (core orchestration)
//------------------------------------------------------------
void SuperSpectrogramController::Recompute()
{
   const auto& cfg = m_session.GetConfig();
   const auto audio = m_session.GetAudio();

   if (!audio.IsValid())
   {
      m_view.ShowError("No valid audio data available.");
      return;
   }

   SuperSpectrogramModel::Parameters params;
   params.noiseFloor = cfg.noiseFloor;
   params.detailLevel = cfg.detailLevel;

   auto frame = m_model.ComputeFrame(
      audio.samples,
      audio.length,
      audio.sampleRate,
      params
   );

   m_view.Render(frame);
}

//------------------------------------------------------------
// Event Handlers
//------------------------------------------------------------
void SuperSpectrogramController::ApplyConfigChange(
   const SuperSpectrogramConfig& newConfig)
{
   auto& current = m_session.GetConfig();
   
   if (current == newConfig)
    return;

   const auto diff = ComputeDiff(current, newConfig);

   current = newConfig;
   m_session.SaveConfig();

   if (diff.needsRecompute)
      Recompute();

   if (diff.needsViewUpdate)
      m_view.ApplyConfig(current);
}

SuperSpectrogramController::ConfigDiff
SuperSpectrogramController::ComputeDiff(
   const SuperSpectrogramConfig& oldCfg,
   const SuperSpectrogramConfig& newCfg
) const
{
   ConfigDiff d;

   d.needsRecompute =
      oldCfg.noiseFloor != newCfg.noiseFloor ||
      oldCfg.detailLevel != newCfg.detailLevel;

   d.needsViewUpdate =
      oldCfg.colormapId != newCfg.colormapId ||
      oldCfg.noteNaming != newCfg.noteNaming ||
      oldCfg.showNoteLines != newCfg.showNoteLines ||
      oldCfg.timeTickMode != newCfg.timeTickMode;

   return d;
}


void SuperSpectrogramController::StartExport(
   std::function<void()> exportFunction
)
{
   m_view.SetExportEnabled(false);

   // These are captured independently of the controller.
   IDispatcher* dispatcher = &m_dispatcher;

   std::weak_ptr<ExportLifetime> weakLifetime =
      m_exportLifetime;

   m_exportTask = std::async(
      std::launch::async,
      [
         dispatcher,
         weakLifetime,
         exportFunction = std::move(exportFunction)
      ]() mutable
      {
         std::string errorMessage;

         try
         {
            exportFunction();
         }
         catch (const std::exception& e)
         {
            errorMessage = e.what();
         }
         catch (...)
         {
            errorMessage = "Unknown error during export.";
         }

         dispatcher->Post(
            [
               weakLifetime,
               errorMessage = std::move(errorMessage)
            ]() mutable
            {
               // Check whether the controller still exists.
               const auto lifetime = weakLifetime.lock();

               if (!lifetime)
                  return;

               if (!lifetime->alive.load())
                  return;

               auto* view = lifetime->view;

               if (!view)
                  return;

               view->SetExportEnabled(true);

               if (!errorMessage.empty())
                  view->ShowError(errorMessage);
            }
         );
      }
   );
}


void SuperSpectrogramController::ExportMatrix(
   const std::filesystem::path& path
)
{
   auto matrixCopy = m_model.GetMatrix();

   auto* exportService = &m_exportService;

   StartExport(
      [
         exportService,
         matrixCopy = std::move(matrixCopy),
         path
      ]()
      {
         if (!exportService->ExportMatrixAsText(
            matrixCopy,
            path))
         {
            throw std::runtime_error(
               "Unable to write the exported matrix."
            );
         }
      }
   );
}


void SuperSpectrogramController::ExportCurrentView(
   const std::filesystem::path& path
)
{
   // Rendering must happen on the UI thread.
   auto image = m_view.RenderToImageBuffer();

   if (!image.IsValid())
   {
      m_view.ShowError(
         "Unable to render the spectrogram image."
      );
      return;
   }

   auto* exportService = &m_exportService;

   StartExport(
      [
         exportService,
         image = std::move(image),
         path
      ]()
      {
         if (!exportService->ExportImageAsPNG(
            image,
            path))
         {
            throw std::runtime_error(
               "Unable to write the PNG image."
            );
         }
      }
   );
}

void SuperSpectrogramController::BindView()
{
   m_view.SetConfigChangedHandler(
      [this](const SuperSpectrogramConfig& config)
      {
         ApplyConfigChange(config);
      }
   );

   m_view.SetExportRequestedHandler(
      [this](
         SuperSpectrogramExportFormat format,
         const std::filesystem::path& path)
      {
         if (format == SuperSpectrogramExportFormat::Matrix)
            ExportMatrix(path);
         else if (format == SuperSpectrogramExportFormat::PNG)
            ExportCurrentView(path);
      }
   );
}

