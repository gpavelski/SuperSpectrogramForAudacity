/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramDialog.cpp

  Guilherme Pavelski

**********************************************************************/

#include "SuperSpectrogramDialog.h"

#include <memory>
#include <unordered_map>

#include "Platform/WxWidgets/SuperSpectrogramWxSession.h"

//------------------------------------------------------------
// Session registry
//------------------------------------------------------------

namespace
{
   using SessionMap = std::unordered_map<
      AudacityProject*,
      std::unique_ptr<SuperSpectrogramWxSession>
   >;

   SessionMap& GetSessions()
   {
      static SessionMap sessions;
      return sessions;
   }
}

//------------------------------------------------------------
// Public API
//------------------------------------------------------------

void SuperSpectrogramDialog::Show(
   AudacityProject& project,
   wxWindow* parent)
{
   auto& sessions = GetSessions();

   // Close the existing session for this project, if any.
   auto it = sessions.find(&project);

   if (it != sessions.end())
   {
      it->second.reset();
      sessions.erase(it);
   }

   // Create a fresh session using the current project selection.
   auto session =
      std::make_unique<SuperSpectrogramWxSession>(
         project,
         parent
      );

   auto* sessionPtr = session.get();

   sessions.emplace(
      &project,
      std::move(session)
   );

   sessionPtr->Show();
}

void SuperSpectrogramDialog::Close(
   AudacityProject& project)
{
   auto& sessions = GetSessions();

   auto it = sessions.find(&project);

   if (it == sessions.end())
      return;

   // Destroy the session before removing its registry entry.
   it->second.reset();

   sessions.erase(it);
}

void SuperSpectrogramDialog::Shutdown()
{
   auto& sessions = GetSessions();

   // Destroy every project-specific session.
   sessions.clear();
}

namespace
{
   void OnPlotSuperSpectrogram(const CommandContext& context)
   {
      auto* parent = &GetProjectFrame(context.project);

      SuperSpectrogramDialog::Show(
         context.project,
         parent
      );
   }

   using namespace MenuRegistry;

   AttachedItem sAttachment{
       Command(
           wxT("PlotSuperSpectrogram"),
           XXO("Plot Super Spectrogram..."),
           OnPlotSuperSpectrogram,
           AudioIONotBusyFlag()
              | WaveTracksSelectedFlag()
              | TimeSelectedFlag()
       ),
       wxT("Analyze/Analyzers/Windows")
   };
}

