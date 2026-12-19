/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramController.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <atomic>
#include <exception>
#include <filesystem>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <utility>

#include "AudioExtractor/SuperSpectrogramAudioExtractor.h"
#include "Config/SuperSpectrogramConfig.h"
#include "Core/Interfaces/IDispatcher.h"
#include "Core/Interfaces/ISuperSpectrogramSession.h"
#include "Core/Types/SuperSpectrogramExportFormat.h"
#include "DataAdapter/SuperSpectrogramExportService.h"
#include "Model/SuperSpectrogramModel.h"
#include "View/ISuperSpectrogramView.h"

class SuperSpectrogramController
{
public:
   SuperSpectrogramController(
      SuperSpectrogramExportService& exportService,
      SuperSpectrogramModel& model,
      ISuperSpectrogramSession& session,
      ISuperSpectrogramView& view,
      IDispatcher& dispatcher
   );

    ~SuperSpectrogramController();

    SuperSpectrogramController(
        const SuperSpectrogramController&
    ) = delete;

    SuperSpectrogramController& operator=(
        const SuperSpectrogramController&
    ) = delete;

    bool Initialize();
    void BindView();

    void Recompute();

    void ApplyConfigChange(
        const SuperSpectrogramConfig& newConfig
    );

    struct ConfigDiff
    {
        bool needsRecompute{ false };
        bool needsViewUpdate{ false };
    };

    ConfigDiff ComputeDiff(
        const SuperSpectrogramConfig& oldCfg,
        const SuperSpectrogramConfig& newCfg
    ) const;

private:
    void ExportMatrix(const std::filesystem::path& path);
    void ExportCurrentView(const std::filesystem::path& path);

    void StartExport(std::function<void()> exportFunction);

    struct ExportLifetime
    {
       std::atomic_bool alive{ true };
       ISuperSpectrogramView* view = nullptr;
    };

    std::shared_ptr<ExportLifetime> m_exportLifetime =
       std::make_shared<ExportLifetime>();

    SuperSpectrogramExportService& m_exportService;
    SuperSpectrogramModel& m_model;

    ISuperSpectrogramSession& m_session;
    ISuperSpectrogramView& m_view;

    IDispatcher& m_dispatcher;

    std::future<void> m_exportTask;
};


