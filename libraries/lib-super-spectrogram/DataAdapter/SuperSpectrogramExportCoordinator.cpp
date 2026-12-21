/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramExportCoordinator.cpp

  Guilherme Pavelski

*******************************************************************/

#include "DataAdapter/SuperSpectrogramExportCoordinator.h"

#include <exception>
#include <utility>

SuperSpectrogramExportCoordinator::SuperSpectrogramExportCoordinator(
    SuperSpectrogramExportService& exportService,
    IDispatcher& dispatcher
)
    : m_exportService(exportService)
    , m_dispatcher(dispatcher)
{
}


SuperSpectrogramExportCoordinator::~SuperSpectrogramExportCoordinator()
{
    // Prevent queued callbacks from invoking completion handlers.
    m_state->alive.store(false);

    // The worker may still be using the export service and dispatcher.
    if (m_exportTask.valid())
        m_exportTask.wait();
}


bool SuperSpectrogramExportCoordinator::ExportMatrix(
    std::vector<std::vector<double>> matrix,
    std::filesystem::path path,
    CompletionHandler completion
)
{
    return StartExport(
        [
            this,
            matrix = std::move(matrix),
            path = std::move(path)
        ]()
        {
            if (!m_exportService.ExportMatrixAsText(matrix, path))
            {
                throw std::runtime_error(
                    "Unable to write the exported matrix."
                );
            }
        },
        std::move(completion)
    );
}


bool SuperSpectrogramExportCoordinator::ExportImage(
    SuperSpectrogram::ImageBuffer image,
    std::filesystem::path path,
    CompletionHandler completion
)
{
    return StartExport(
        [
            this,
            image = std::move(image),
            path = std::move(path)
        ]()
        {
            if (!m_exportService.ExportImageAsPNG(image, path))
            {
                throw std::runtime_error(
                    "Unable to write the PNG image."
                );
            }
        },
        std::move(completion)
    );
}


bool SuperSpectrogramExportCoordinator::StartExport(
    std::function<void()> exportFunction,
    CompletionHandler completion
)
{
    bool expected = false;

    if (!m_state->running.compare_exchange_strong(expected, true))
        return false;

    // Reclaim a previous, already-completed future.
    if (m_exportTask.valid())
        m_exportTask.get();

    auto state = m_state;
    auto* dispatcher = &m_dispatcher;

    try
    {
        m_exportTask = std::async(
            std::launch::async,
            [
                state,
                dispatcher,
                exportFunction = std::move(exportFunction),
                completion = std::move(completion)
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

                try
                {
                    dispatcher->Post(
                        [
                            state,
                            completion = std::move(completion),
                            errorMessage = std::move(errorMessage)
                        ]() mutable
                        {
                            if (!state->alive.load())
                                return;

                            state->running.store(false);

                            if (completion)
                                completion(errorMessage);
                        }
                    );
                }
                catch (...)
                {
                    // The dispatcher could not accept the callback.
                    state->running.store(false);
                }
            }
        );
    }
    catch (...)
    {
        m_state->running.store(false);
        throw;
    }

    return true;
}
