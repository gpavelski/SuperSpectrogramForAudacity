/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramDialog.h

  Guilherme Pavelski

**********************************************************************/

#ifndef __AUDACITY_SUPER_SPECTROGRAM_DIALOG__
#define __AUDACITY_SUPER_SPECTROGRAM_DIALOG__

#include <wx/window.h>

#include "CommandContext.h"
#include "CommandManager.h"
#include "ProjectWindows.h"
#include "CommonCommandFlags.h"

class AudacityProject;

DECLARE_EXPORTED_EVENT_TYPE(
   AUDACITY_DLL_API,
   EVT_SUPER_SPECTROGRAM_RECALC,
   -1
);

class SuperSpectrogramDialog final
{
public:
   // Show or raise the SuperSpectrogram belonging to this project.
   static void Show(
      AudacityProject& project,
      wxWindow* parent
   );

   // Destroy the session associated with this project.
   static void Close(
      AudacityProject& project
   );

   // Destroy all sessions.
   static void Shutdown();
};

#endif // __AUDACITY_SUPER_SPECTROGRAM_DIALOG__
