/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramWxView.h

  Guilherme Pavelski

**********************************************************************/

#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <utility>

#include <wx/choice.h>
#include <wx/display.h>
#include <wx/font.h>
#include <wx/wx.h>

#include "Config/SuperSpectrogramConfig.h"
#include "Config/SuperSpectrogramConstants.h"
#include "Config/SuperSpectrogramUIOptions.h"
#include "Core/Interfaces/ISuperSpectrogramImageRenderer.h"
#include "Core/Interfaces/ISuperSpectrogramView.h"
#include "Core/Types/SuperSpectrogramFrame.h"
#include "Platform/WxWidgets/SuperSpectrogramWxPanel.h"
#include "Presentation/SuperSpectrogramPresentation.h"
#include "wxPanelWrapper.h"


class SuperSpectrogramWxView final :
    public wxDialogWrapper
   , public ISuperSpectrogramView
   , public ISuperSpectrogramImageRenderer
{
public:
   // ---------------------------------------------------------
   // Construction
   // ---------------------------------------------------------

   SuperSpectrogramWxView(
      wxWindow* parent,
      wxWindowID id,
      const TranslatableString& title,
      const wxPoint& pos = wxDefaultPosition
   );

   ~SuperSpectrogramWxView() override;

   // ---------------------------------------------------------
   // Controller -> View API
   // ---------------------------------------------------------

   void Render(
       const SuperSpectrogramFrame& frame
    ) override;

   void ApplyConfig(
      const SuperSpectrogramConfig& config
   ) override;

   void ShowError(
       const std::string& message
    ) override;

   void ShowWarning(
       const std::string& message
    ) override;

    // wxWidgets-specific functionality

   wxBitmap RenderToBitmap() const;

   void ApplyDataDrivenMinSize();
   
   // ---------------------------------------------------------
   // Controller callbacks
   // ---------------------------------------------------------

   void SetExportEnabled(bool enabled) override;

   void SetConfigChangedHandler(
      ConfigChangedHandler handler
   ) override
   {
      mConfigChangedHandler = std::move(handler);
   }

   void SetExportRequestedHandler(
      ExportRequestedHandler handler
   ) override
   {
      mExportRequestedHandler = std::move(handler);
   }

   SuperSpectrogram::ImageBuffer
      RenderCurrentView() const override;

private:
   // ---------------------------------------------------------
   // Widget identifiers
   // ---------------------------------------------------------

   enum
   {
      ID_NoiseFloorChoice = wxID_HIGHEST + 200,
      ID_HighestNoteChoice,
      ID_ColormapChoice,
      ID_ShowNoteLinesCheck,
      ID_TimeTickChoice,
      ID_NoteNamingChoice
   };

   // ---------------------------------------------------------
   // UI construction helpers
   // ---------------------------------------------------------

   void CreateControls(wxSizer* parentSizer);

   template<typename T>
   wxChoice* CreateChoice(
      wxWindow* parent,
      wxWindowID id,
      const std::vector<SuperSpectrogramOption<T>>& options,
      const T& defaultValue,
      std::unordered_map<T, int>& outIndexMap,
      std::unordered_map<int, T>& outValueMap
   );

   template<typename T>
   void SetChoiceByValue(
      wxChoice* choice,
      const std::unordered_map<T, int>& indexMap,
      const T& value
   );

   template<typename T>
   T GetValueFromChoice(
      wxChoice* choice,
      const std::unordered_map<int, T>& valueMap
   ) const;

   // ---------------------------------------------------------
   // Configuration synchronization
   // ---------------------------------------------------------

   void ApplyConfigToControls(
      const SuperSpectrogramConfig& config
   );

   SuperSpectrogramConfig BuildConfigFromUI() const;

   // ---------------------------------------------------------
   // UI event handlers
   // ---------------------------------------------------------

   void OnConfigChanged(wxCommandEvent& event);

   void OnExport(wxCommandEvent& event);

private:
   // ---------------------------------------------------------
   // Controls
   // ---------------------------------------------------------

   wxChoice* mNoiseFloorChoice = nullptr;
   wxChoice* mHighestNoteChoice = nullptr;
   wxChoice* mColormapChoice = nullptr;
   wxChoice* mNoteNamingChoice = nullptr;
   wxChoice* mTimeTickChoice = nullptr;

   wxCheckBox* mShowNoteLinesCheck = nullptr;

   wxButton* mExportButton = nullptr;

   ConfigChangedHandler mConfigChangedHandler;
   ExportRequestedHandler mExportRequestedHandler;

   // ---------------------------------------------------------
   // Choice mappings
   //
   // value -> index
   // index -> value
   // ---------------------------------------------------------

    std::unordered_map<int, int> mNoiseFloorIndexMap;
    std::unordered_map<int, int> mHighestNoteIndexMap;
    std::unordered_map<std::string, int> mColormapIndexMap;
    std::unordered_map<SuperSpectrogramConfig::NoteNaming, int>
       mNoteNamingIndexMap;
    std::unordered_map<SuperSpectrogramConfig::TimeTickMode, int>
       mTimeTickIndexMap;

    std::unordered_map<int, int> mNoiseFloorValueMap;
    std::unordered_map<int, int> mHighestNoteValueMap;
    std::unordered_map<int, std::string> mColormapValueMap;
    std::unordered_map<int, SuperSpectrogramConfig::NoteNaming>
       mNoteNamingValueMap;
    std::unordered_map<int, SuperSpectrogramConfig::TimeTickMode>
       mTimeTickValueMap;

   // ---------------------------------------------------------
   // Initial UI state
   // ---------------------------------------------------------

   bool mInitialShowNoteLines = true;

    // Framework-independent presentation state
    std::shared_ptr<SuperSpectrogramPresentation> mPresentation;

    // Native wxWidgets child window
    SuperSpectrogramWxPanel* mPanel = nullptr;

   wxDECLARE_EVENT_TABLE();
};
