/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramController.cpp

  Guilherme Pavelski

**********************************************************************/

#include "Controller/SuperSpectrogramController.h"

SuperSpectrogramController::SuperSpectrogramController(
   ISuperSpectrogramModel& model,
   ISuperSpectrogramSession& session,
   ISuperSpectrogramView& view,
   ISuperSpectrogramImageRenderer& imageRenderer,
   SuperSpectrogramExportCoordinator& exportCoordinator
)
   : m_model(model)
   , m_session(session)
   , m_view(view)
   , m_imageRenderer(imageRenderer)
   , m_exportCoordinator(exportCoordinator)
{
   m_exportLifetime->view = &view;
}


SuperSpectrogramController::~SuperSpectrogramController()
{
   m_view.SetConfigChangedHandler({});
   m_view.SetExportRequestedHandler({});

   m_exportLifetime->alive.store(false);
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

   SuperSpectrogramAnalysisParameters params;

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


void SuperSpectrogramController::ExportMatrix(
   const std::filesystem::path& path
)
{
   auto matrixCopy = m_model.GetMatrix();

   m_view.SetExportEnabled(false);

   std::weak_ptr<ExportLifetime> weakLifetime =
      m_exportLifetime;

   const bool started = m_exportCoordinator.ExportMatrix(
      std::move(matrixCopy),
      path,
      [weakLifetime](const std::string& errorMessage)
      {
         const auto lifetime = weakLifetime.lock();

         if (!lifetime || !lifetime->alive.load())
            return;

         auto* view = lifetime->view;

         if (!view)
            return;

         view->SetExportEnabled(true);

         if (!errorMessage.empty())
            view->ShowError(errorMessage);
      }
   );

   if (!started)
   {
      m_view.SetExportEnabled(true);
      m_view.ShowError("An export operation is already running.");
   }
}


void SuperSpectrogramController::ExportCurrentView(
   const std::filesystem::path& path
)
{
   // Rendering must happen on the UI thread.
   auto image = m_imageRenderer.RenderCurrentView();

   if (!image.IsValid())
   {
      m_view.ShowError(
         "Unable to render the spectrogram image."
      );
      return;
   }

   m_view.SetExportEnabled(false);

   std::weak_ptr<ExportLifetime> weakLifetime =
      m_exportLifetime;

   const bool started = m_exportCoordinator.ExportImage(
      std::move(image),
      path,
      [weakLifetime](const std::string& errorMessage)
      {
         const auto lifetime = weakLifetime.lock();

         if (!lifetime || !lifetime->alive.load())
            return;

         auto* view = lifetime->view;

         if (!view)
            return;

         view->SetExportEnabled(true);

         if (!errorMessage.empty())
            view->ShowError(errorMessage);
      }
   );

   if (!started)
   {
      m_view.SetExportEnabled(true);
      m_view.ShowError("An export operation is already running.");
   }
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

