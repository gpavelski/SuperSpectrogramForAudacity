/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramExportCoordinator.h

  Guilherme Pavelski

*******************************************************************/

#pragma once

#include <atomic>
#include <filesystem>
#include <functional>
#include <future>
#include <memory>
#include <string>
#include <vector>

#include "Core/Interfaces/IDispatcher.h"
#include "Core/Types/ImageBuffer.h"
#include "DataAdapter/SuperSpectrogramExportService.h"

class SuperSpectrogramExportCoordinator
{
public:
    using CompletionHandler =
        std::function<void(const std::string& error)>;

    SuperSpectrogramExportCoordinator(
        SuperSpectrogramExportService& exportService,
        IDispatcher& dispatcher
    );

    ~SuperSpectrogramExportCoordinator();

    SuperSpectrogramExportCoordinator(
        const SuperSpectrogramExportCoordinator&
    ) = delete;

    SuperSpectrogramExportCoordinator& operator=(
        const SuperSpectrogramExportCoordinator&
    ) = delete;

    bool ExportMatrix(
        std::vector<std::vector<double>> matrix,
        std::filesystem::path path,
        CompletionHandler completion
    );

    bool ExportImage(
        SuperSpectrogram::ImageBuffer image,
        std::filesystem::path path,
        CompletionHandler completion
    );

private:
    bool StartExport(
        std::function<void()> exportFunction,
        CompletionHandler completion
    );

    struct SharedState
    {
        std::atomic_bool alive{ true };
        std::atomic_bool running{ false };
    };

    SuperSpectrogramExportService& m_exportService;
    IDispatcher& m_dispatcher;

    std::shared_ptr<SharedState> m_state =
        std::make_shared<SharedState>();

    std::future<void> m_exportTask;
};
