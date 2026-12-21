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

#include "Config/SuperSpectrogramConfig.h"
#include "Core/Interfaces/IDispatcher.h"
#include "Core/Interfaces/ISuperSpectrogramSession.h"
#include "Core/Interfaces/ISuperSpectrogramImageRenderer.h"
#include "Core/Interfaces/ISuperSpectrogramView.h"
#include "Core/Types/SuperSpectrogramExportFormat.h"
#include "DataAdapter/SuperSpectrogramExportCoordinator.h"
#include "DataAdapter/SuperSpectrogramExportService.h"
#include "Model/SuperSpectrogramModel.h"

class SuperSpectrogramController
{
public:
   SuperSpectrogramController(
      ISuperSpectrogramModel& model,
      ISuperSpectrogramSession& session,
      ISuperSpectrogramView& view,
      ISuperSpectrogramImageRenderer& imageRenderer,
      SuperSpectrogramExportCoordinator& exportCoordinator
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

private:
    void ExportMatrix(const std::filesystem::path& path);
    void ExportCurrentView(const std::filesystem::path& path);

    void StartExport(std::function<void()> exportFunction);

    struct ConfigDiff
    {
       bool needsRecompute{ false };
       bool needsViewUpdate{ false };
    };

    ConfigDiff ComputeDiff(
       const SuperSpectrogramConfig& oldCfg,
       const SuperSpectrogramConfig& newCfg
    ) const;

    struct ExportLifetime
    {
       std::atomic_bool alive{ true };
       ISuperSpectrogramView* view = nullptr;
    };

    std::shared_ptr<ExportLifetime> m_exportLifetime =
       std::make_shared<ExportLifetime>();

    ISuperSpectrogramModel& m_model;

    ISuperSpectrogramSession& m_session;
    ISuperSpectrogramView& m_view;
    ISuperSpectrogramImageRenderer& m_imageRenderer;

    SuperSpectrogramExportCoordinator& m_exportCoordinator;
};
