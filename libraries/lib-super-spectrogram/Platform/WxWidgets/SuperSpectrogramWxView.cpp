/**********************************************************************

  Audacity: A Digital Audio Editor

  SuperSpectrogramWindow.cpp

  Guilherme Pavelski

*******************************************************************//**

 * @class SuperSpectrogramWxView
 * @brief Dialog-based view responsible for presenting the Super Spectrogram UI.
 *
 * This class implements the "View" in the MVC architecture. It owns the
 * SuperSpectrogramWxPanel, which performs the actual rendering of the
 * spectrogram matrix.
 *
 * Responsibilities:
 *  - Create and manage all UI controls (toolbar, selectors, export button).
 *  - Own and update the SuperSpectrogramWxPanel for visualization.
 *  - Forward user interactions to the controller via callback functions.
 *  - Apply configuration and data received from the controller.
 *  - Manage layout and sizing based on spectrogram content.
 *  - Provide rendering output (e.g., bitmap export) to the controller.
 *
 * 
*//*******************************************************************/

#include <cstddef>
#include <cstdint>

#include "Platform/WxWidgets/SuperSpectrogramWxView.h"

static const wxString SuperSpectrogramTitle = "Super Spectrogram";

//-----------------------------------------------------------------
// wxWidgets event table: maps UI events to view handlers.
// Handlers forward user actions to the controller.
//-----------------------------------------------------------------
BEGIN_EVENT_TABLE(SuperSpectrogramWxView, wxDialogWrapper)
  EVT_CHOICE(ID_NoiseFloorChoice, SuperSpectrogramWxView::OnConfigChanged)
  EVT_CHOICE(ID_HighestNoteChoice, SuperSpectrogramWxView::OnConfigChanged)
  EVT_CHOICE(ID_ColormapChoice, SuperSpectrogramWxView::OnConfigChanged)
  EVT_CHOICE(ID_NoteNamingChoice, SuperSpectrogramWxView::OnConfigChanged)
  EVT_CHOICE(ID_TimeTickChoice, SuperSpectrogramWxView::OnConfigChanged)

  EVT_CHECKBOX(ID_ShowNoteLinesCheck,
     SuperSpectrogramWxView::OnConfigChanged)

  EVT_BUTTON(wxID_SAVE, SuperSpectrogramWxView::OnExport)
END_EVENT_TABLE()

//-----------------------------------------------------------------
// Lifecycle
//-----------------------------------------------------------------
SuperSpectrogramWxView::SuperSpectrogramWxView(
    wxWindow* parent,
    wxWindowID id,
    const TranslatableString& title,
    const wxPoint& pos)
    : wxDialogWrapper(
        parent,
        id,
        title,
        pos,
        wxSize(
            SuperSpectrogramConstants::UI::kDefaultWidth,
            SuperSpectrogramConstants::UI::kDefaultHeight
        ),
        wxDEFAULT_DIALOG_STYLE |
        wxRESIZE_BORDER |
        wxMAXIMIZE_BOX
    ),
      mPresentation(
          std::make_shared<SuperSpectrogramPresentation>()
      )
{
    SetName();

    auto* mainSizer = new wxBoxSizer(wxVERTICAL);

    CreateControls(mainSizer);

    mPanel = new SuperSpectrogramWxPanel(
        this,
        mPresentation
    );

    mainSizer->Add(
        mPanel,
        1,
        wxEXPAND | wxALL,
        5
    );

    SetSizer(mainSizer);
}

SuperSpectrogramWxView::~SuperSpectrogramWxView() = default;

//-----------------------------------------------------------------
// Rendering API
//-----------------------------------------------------------------
void SuperSpectrogramWxView::Render(
    const SuperSpectrogramFrame& frame)
{
    if (!mPresentation)
        return;

    mPresentation->SetData(frame);

    ApplyDataDrivenMinSize();

    if (mPanel)
        mPanel->Refresh();
}

void SuperSpectrogramWxView::ApplyConfig(
    const SuperSpectrogramConfig& config)
{
    ApplyConfigToControls(config);

    if (mPresentation)
    {
        mPresentation->SetColormap(config.colormapId);
        mPresentation->SetNoteNamingStyle(config.noteNaming);
        mPresentation->SetShowNoteLines(config.showNoteLines);
        mPresentation->SetTimeTickMode(config.timeTickMode);
    }

    if (mPanel)
        mPanel->Refresh();
}

void SuperSpectrogramWxView::ApplyConfigToControls(
   const SuperSpectrogramConfig& config)
{
   SetChoiceByValue(
      mNoiseFloorChoice,
      mNoiseFloorIndexMap,
      config.noiseFloor
   );

   SetChoiceByValue(
      mHighestNoteChoice,
      mHighestNoteIndexMap,
      config.detailLevel
   );

   SetChoiceByValue(
      mColormapChoice,
      mColormapIndexMap,
      config.colormapId
   );

   SetChoiceByValue(
      mNoteNamingChoice,
      mNoteNamingIndexMap,
      config.noteNaming
   );

   SetChoiceByValue(
      mTimeTickChoice,
      mTimeTickIndexMap,
      config.timeTickMode
   );

   if (mShowNoteLinesCheck)
      mShowNoteLinesCheck->SetValue(config.showNoteLines);
}

wxBitmap SuperSpectrogramWxView::RenderToBitmap() const
{
   // Render current panel contents to a bitmap (used for export)
   if (!mPanel)
      return {};

   return mPanel->RenderCurrentViewToBitmap();
}

SuperSpectrogram::ImageBuffer
SuperSpectrogramWxView::RenderToImageBuffer() const
{
   SuperSpectrogram::ImageBuffer result;

   const wxBitmap bitmap = RenderToBitmap();

   if (!bitmap.IsOk())
      return result;

   const wxImage image = bitmap.ConvertToImage();

   if (!image.IsOk())
      return result;

   const int width = image.GetWidth();
   const int height = image.GetHeight();

   if (width <= 0 || height <= 0)
      return result;

   const unsigned char* rgb = image.GetData();

   if (!rgb)
      return result;

   const unsigned char* alpha =
      image.HasAlpha() ? image.GetAlpha() : nullptr;

   result.width = width;
   result.height = height;

   result.pixels.resize(
      static_cast<std::size_t>(width) *
      static_cast<std::size_t>(height)
   );

   for (std::size_t i = 0; i < result.pixels.size(); ++i)
   {
      result.pixels[i] = {
          rgb[i * 3 + 0],
          rgb[i * 3 + 1],
          rgb[i * 3 + 2],
          alpha ? alpha[i] : static_cast<std::uint8_t>(255)
      };
   }

   return result;
}

//-----------------------------------------------------------------
// Layout management
//-----------------------------------------------------------------
void SuperSpectrogramWxView::ApplyDataDrivenMinSize()
{
    if (!mPresentation)
        return;

    const std::size_t columns =
        mPresentation->GetColumnCount();

    if (columns == 0)
        return;

    const std::size_t visibleColumns = std::min(
        columns,
        static_cast<std::size_t>(
            SuperSpectrogramConstants::UI::kMaxVisibleColumns
        )
    );

    const int minWidth =
        static_cast<int>(visibleColumns) *
        SuperSpectrogramConstants::UI::kPixelsPerColumn;

    wxDisplay display(GetParent() ? GetParent() : this);
    const wxRect clientArea = display.GetClientArea();

    int minHeight = static_cast<int>(
        clientArea.GetHeight() *
        SuperSpectrogramConstants::UI::kHeightRatio
    );

    minHeight = std::max(
        minHeight,
        SuperSpectrogramConstants::UI::kMinHeightFallback
    );

    SetMinSize(wxSize(minWidth, minHeight));
}

//-----------------------------------------------------------------
// UI construction helpers
//-----------------------------------------------------------------
void SuperSpectrogramWxView::CreateControls(wxSizer* parentSizer)
{
   // Build toolbar containing all user-adjustable parameters
   auto* toolbarSizer = new wxBoxSizer(wxHORIZONTAL);

   // ---------------------------------------------------------
   // Noise floor
   // ---------------------------------------------------------
   toolbarSizer->Add(
      new wxStaticText(this, wxID_ANY, _("Noise floor:")),
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      5);

   mNoiseFloorChoice = CreateChoice(
      this,
      ID_NoiseFloorChoice,
      SuperSpectrogramUIOptions::NoiseFloorOptions(),
      SuperSpectrogramUIOptions::DefaultNoiseFloor(),
      mNoiseFloorIndexMap,
      mNoiseFloorValueMap
   );

   toolbarSizer->Add(
      mNoiseFloorChoice,
      0,
      wxALIGN_CENTER_VERTICAL | wxRIGHT,
      10);

   // ---------------------------------------------------------
   // Detail level
   // ---------------------------------------------------------
   toolbarSizer->Add(
      new wxStaticText(this, wxID_ANY, _("Highest Note:")),
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      5);

   mHighestNoteChoice = CreateChoice(
      this,
      ID_HighestNoteChoice,
      SuperSpectrogramUIOptions::DetailLevelOptions(),
      SuperSpectrogramUIOptions::DefaultDetailLevel(),
      mHighestNoteIndexMap,
      mHighestNoteValueMap
   );

   toolbarSizer->Add(
      mHighestNoteChoice,
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      15);

   // ---------------------------------------------------------
   // Note naming
   // ---------------------------------------------------------
   toolbarSizer->Add(
      new wxStaticText(this, wxID_ANY, _("Note naming:")),
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      5);

   mNoteNamingChoice = CreateChoice(
      this,
      ID_NoteNamingChoice,
      SuperSpectrogramUIOptions::NoteNamingOptions(),
      SuperSpectrogramUIOptions::DefaultNoteNaming(),
      mNoteNamingIndexMap,
      mNoteNamingValueMap
   );

   toolbarSizer->Add(
      mNoteNamingChoice,
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      10);

   // ---------------------------------------------------------
   // Colormap
   // ---------------------------------------------------------
   toolbarSizer->Add(
      new wxStaticText(this, wxID_ANY, _("Colormap:")),
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      5);

   mColormapChoice = CreateChoice(
      this,
      ID_ColormapChoice,
      SuperSpectrogramUIOptions::ColormapOptions(),
      SuperSpectrogramUIOptions::DefaultColormap(),
      mColormapIndexMap,
      mColormapValueMap
   );

   toolbarSizer->Add(
      mColormapChoice,
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      10);

   // ---------------------------------------------------------
   // Note overlay toggle
   // ---------------------------------------------------------
   mShowNoteLinesCheck = new wxCheckBox(
      this,
      ID_ShowNoteLinesCheck,
      _("Show notes"));

   mShowNoteLinesCheck->SetValue(mInitialShowNoteLines);

   toolbarSizer->Add(
      mShowNoteLinesCheck,
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      10);

   // ---------------------------------------------------------
   // Time scale
   // ---------------------------------------------------------
   toolbarSizer->Add(
      new wxStaticText(this, wxID_ANY, _("Time scale:")),
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      5);

   mTimeTickChoice = CreateChoice(
      this,
      ID_TimeTickChoice,
      SuperSpectrogramUIOptions::TimeTickOptions(),
      SuperSpectrogramUIOptions::DefaultTimeTick(),
      mTimeTickIndexMap,
      mTimeTickValueMap
   );

   toolbarSizer->Add(
      mTimeTickChoice,
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      10);

   // ---------------------------------------------------------
   // Export
   // ---------------------------------------------------------
   mExportButton = new wxButton(this, wxID_SAVE, _("Export…"));

   toolbarSizer->Add(
      mExportButton,
      0,
      wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT,
      5);

   toolbarSizer->AddStretchSpacer();

   parentSizer->Add(
      toolbarSizer,
      0,
      wxEXPAND | wxALL,
      5);
}

template<typename T>
wxChoice* SuperSpectrogramWxView::CreateChoice(
   wxWindow* parent,
   int id,
   const std::vector<SuperSpectrogramOption<T>>& options,
   const T& defaultValue,
   std::unordered_map<T, int>& indexMap,
   std::unordered_map<int, T>& valueMap)
{
   wxArrayString labels;
   labels.Alloc(options.size());

   indexMap.clear();
   valueMap.clear();

   for (std::size_t i = 0; i < options.size(); ++i)
   {
      labels.Add(wxString::FromUTF8(options[i].label.c_str()));

      const int index = static_cast<int>(i);

      indexMap[options[i].value] = index;
      valueMap[index] = options[i].value;
   }

   wxChoice* choice = new wxChoice(
      parent,
      id,
      wxDefaultPosition,
      wxDefaultSize,
      labels
   );

   const auto it = indexMap.find(defaultValue);

   if (it != indexMap.end())
      choice->SetSelection(it->second);
   else if (!options.empty())
      choice->SetSelection(0);

   return choice;
}

template<typename T>
T SuperSpectrogramWxView::GetValueFromChoice(
   wxChoice* choice,
   const std::unordered_map<int, T>& valueMap) const
{
   if (!choice)
      return T{};

   const int selection = choice->GetSelection();

   const auto it = valueMap.find(selection);

   if (it != valueMap.end())
      return it->second;

   return T{};
}

template<typename T>
void SuperSpectrogramWxView::SetChoiceByValue(
   wxChoice* choice,
   const std::unordered_map<T, int>& indexMap,
   const T& value)
{
   if (!choice)
      return;

   const auto it = indexMap.find(value);

   if (it != indexMap.end())
      choice->SetSelection(it->second);
}


SuperSpectrogramConfig SuperSpectrogramWxView::BuildConfigFromUI() const
{
   SuperSpectrogramConfig config;

   config.noiseFloor = GetValueFromChoice(
      mNoiseFloorChoice,
      mNoiseFloorValueMap
   );

   config.detailLevel = GetValueFromChoice(
      mHighestNoteChoice,
      mHighestNoteValueMap
   );

   config.colormapId = GetValueFromChoice(
      mColormapChoice,
      mColormapValueMap
   );

   config.noteNaming = GetValueFromChoice(
      mNoteNamingChoice,
      mNoteNamingValueMap
   );

   config.timeTickMode = GetValueFromChoice(
      mTimeTickChoice,
      mTimeTickValueMap
   );

   if (mShowNoteLinesCheck)
      config.showNoteLines = mShowNoteLinesCheck->GetValue();

   return config;
}

//-----------------------------------------------------------------
// UI event handlers (View -> Controller)
//-----------------------------------------------------------------
void SuperSpectrogramWxView::OnConfigChanged(wxCommandEvent& event)
{
   const auto config = BuildConfigFromUI();

   if (mConfigChangedHandler)
      mConfigChangedHandler(config);

   event.Skip();
}

void SuperSpectrogramWxView::ShowError(
    const std::string& message)
{
    wxMessageBox(
        wxString::FromUTF8(message.c_str()),
        SuperSpectrogramTitle,
        wxOK | wxICON_ERROR,
        this
    );
}

void SuperSpectrogramWxView::ShowWarning(
    const std::string& message)
{
    wxMessageBox(
        wxString::FromUTF8(message.c_str()),
        SuperSpectrogramTitle,
        wxOK | wxICON_WARNING,
        this
    );
}

void SuperSpectrogramWxView::SetExportEnabled(bool enabled)
{
   if (mExportButton)
      mExportButton->Enable(enabled);
}

void SuperSpectrogramWxView::OnExport(wxCommandEvent&)
{
   if (!mExportRequestedHandler)
      return;

   wxArrayString choices;
   choices.Add("Export matrix as text (.txt)");
   choices.Add("Export current view as image (.png)");

   wxSingleChoiceDialog dlg(
      this,
      "Choose export format",
      "Export Spectrogram",
      choices
   );

   if (dlg.ShowModal() != wxID_OK)
      return;

   const int selection = dlg.GetSelection();

   wxFileDialog fileDlg(
      this,
      "Save file",
      "",
      selection == 0 ? "spectrogram.txt" : "spectrogram.png",
      selection == 0
      ? "Text files (*.txt)|*.txt"
      : "PNG files (*.png)|*.png",
      wxFD_SAVE | wxFD_OVERWRITE_PROMPT
   );

   if (fileDlg.ShowModal() != wxID_OK)
      return;

   const wxScopedCharBuffer utf8Path = fileDlg.GetPath().ToUTF8();

   if (!utf8Path)
      return;

   const std::filesystem::path path(
      fileDlg.GetPath().ToStdWstring()
   );

   SuperSpectrogramExportFormat format;

   switch (selection)
   {
   case 0:
      format = SuperSpectrogramExportFormat::Matrix;
      break;

   case 1:
      format = SuperSpectrogramExportFormat::PNG;
      break;

   default:
      return;
   }

   mExportRequestedHandler(format, path);
}
