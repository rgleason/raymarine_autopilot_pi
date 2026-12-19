///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 3.10.1-0-g8feb16b3)
// http://www.wxformbuilder.org/
//
///////////////////////////////////////////////////////////////////////////

#include "autopilotgui.h"
#include "ocpn_plugin.h"
#include <wx/filename.h>
#include <wx/dcscreen.h>
#include <wx/scrolwin.h>
#include <wx/version.h>
#if wxCHECK_VERSION(3, 1, 6)
#include <wx/bmpbndl.h>
#endif
#include <cmath>
#include <cstdlib>

#ifdef __OCPN__ANDROID__
// wxQt: a window's GetHandle() is its QWidget.
#include <QtWidgets/QWidget>
#include <QtCore/QString>
#endif

static double s_ui_scale = 0;

void ApUiScaleRefresh() { s_ui_scale = 0; }

double ApUiScale()
{
	if (s_ui_scale > 0)
		return s_ui_scale;
#if defined(__WXMSW__)
	// wx's FromDIP() scales for the monitor, and rescales when the window
	// moves to a monitor with another DPI.
	s_ui_scale = 1.0;
#elif defined(__OCPN__ANDROID__)
	// OpenCPN works in physical pixels on Android, and sizes its toolbar
	// tools (32 design px) at about 45 dp times the user's GUI scale. The
	// dialog's 34 px buttons are tool sized, so they become touch targets of
	// about 7-8 mm, and follow the same setting.
	double scale = GetOCPNGUIToolScaleFactor_PlugIn();
	// Keep the dialog (about 160 x 260 design px with its title row) on a
	// screen in either orientation.
	const wxRect area = ApUsableArea();
	const double fit = 0.9 * wxMin(area.width, area.height) / 260.0;
	s_ui_scale = wxMax(1.0, wxMin(scale, fit));
#else
	// macOS and GTK3 already work in logical pixels. A desktop that enlarges
	// only the fonts (a raised font DPI) would leave text bigger than its
	// boxes, so grow the boxes with the text.
	wxScreenDC dc;
	dc.SetFont(wxFont(8, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Arial")));
	wxCoord w = 0, h = 0;
	dc.GetTextExtent(wxT("Ag"), &w, &h);
	const double ratio = h / 12.5;  // 8 pt bold Arial at 96 dpi
	s_ui_scale = ratio > 1.15 ? wxMin(ratio, 3.0) : 1.0;
#endif
	return s_ui_scale;
}

wxSize ApScaleSize(const wxSize& size)
{
	const double s = ApUiScale();
	return wxSize(size.x > 0 ? wxRound(size.x * s) : size.x,
	              size.y > 0 ? wxRound(size.y * s) : size.y);
}

#ifdef __OCPN__ANDROID__
wxRect ApUsableArea()
{
	// OpenCPN's frame: Android sizes it to the screen minus the system bars.
	wxWindow* canvas = GetOCPNCanvasWindow();
	wxWindow* frame = canvas ? wxGetTopLevelParent(canvas) : NULL;
	if (frame) {
		const wxSize size = frame->GetClientSize();
		if (size.x > 0 && size.y > 0)
			return wxRect(frame->ClientToScreen(wxPoint(0, 0)), size);
	}
	return wxRect(wxPoint(0, 0), ::wxGetDisplaySize());
}
#endif

wxFont m_dialog::ApFont(double points, wxFontStyle style, wxFontWeight weight)
{
#ifdef __OCPN__ANDROID__
	// Start from OpenCPN's own dialog font, which it sizes for the device and
	// the user's font settings, so the text matches OpenCPN's dialogs. Most
	// text is designed at 8 pt: that gets the dialog font as is. The other
	// design sizes (6 to 13 pt) keep their order, but closer together, so the
	// big status line still fits its box and the small lists stay readable.
	const double skale = m_skale > 0.1 ? m_skale : 1.0;
	const double ratio = std::sqrt(points / (8.0 * skale));
	wxFont* base = GetOCPNScaledFont_PlugIn(_T("Dialog"), 0);
	const bool ok = base && base->IsOk();
	const double size = (ok ? base->GetPointSize() : 10) * ratio * skale;
	return wxFont(wxMax(1, wxRound(size)), wxFONTFAMILY_SWISS, style, weight,
	              false, ok ? base->GetFaceName() : wxString());
#else
	// Points: the platform scales them together with FromDIP().
	return wxFont((int)points, wxFONTFAMILY_SWISS, style, weight, false, wxT("Arial"));
#endif
}

///////////////////////////////////////////////////////////////////////////

m_dialog::m_dialog(wxWindow* parent, double Skalefaktor, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style, const wxString& name) : wxDialog(parent, id, title, pos, size, style, name)
{
	ApUiScaleRefresh();  // follow a changed OpenCPN GUI scale
	m_skale = Skalefaktor;
#ifdef __OCPN__ANDROID__
	this->SetSizeHints(wxDefaultSize, wxDefaultSize);
	m_dragging = false;
#else
	this->SetSizeHints(Skalefaktor * FromDIP(wxSize(160, 194)), Skalefaktor * FromDIP(wxSize(160, 220)));
#endif
	this->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_WINDOW));
	this->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_MENU));

	wxBoxSizer* bSizer10;
	bSizer10 = new wxBoxSizer(wxVERTICAL);

#ifdef __OCPN__ANDROID__
	wxBoxSizer* titleSizer = new wxBoxSizer(wxHORIZONTAL);
	TitleText = new wxStaticText(this, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, 0);
	TitleText->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	TitleText->SetMinSize(wxSize(-1, wxRound(Skalefaktor * FromDIP(wxSize(34, 34)).y)));
	titleSizer->Add(TitleText, 1, wxEXPAND | wxLEFT, 5);
	buttonClose = new wxButton(this, wxID_ANY, wxT("X"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(34, 34)), 0);
	buttonClose->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonClose->SetMinSize(Skalefaktor * FromDIP(wxSize(34, 34)));
	titleSizer->Add(buttonClose, 0, wxALIGN_CENTER_VERTICAL, 0);
	bSizer10->Add(titleSizer, 0, wxEXPAND, 0);
#endif

	StaticLine1 = new wxStaticLine(this, wxID_ANY, wxDefaultPosition, wxSize(-1, wxRound(Skalefaktor * FromDIP(wxSize(2, 2)).y)), wxLI_HORIZONTAL);
	StaticLine1->SetMinSize(FromDIP(wxSize(-1, Skalefaktor * 2)));
	StaticLine1->SetMaxSize(FromDIP(wxSize(-1, Skalefaktor * 2)));

	bSizer10->Add(StaticLine1, 0, wxEXPAND | wxALL, 3);

	TextStatus = new wxTextCtrl(this, wxID_ANY, ("----------"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(120, 30)), wxTE_CENTER | wxTE_READONLY);
	TextStatus->SetFont(ApFont(Skalefaktor * 13, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_BOLD));
	TextStatus->SetForegroundColour(wxColour(0, 0, 128));
	TextStatus->SetBackgroundColour(wxColour(255, 255, 225));

	bSizer10->Add(TextStatus, 0, wxALIGN_CENTER_HORIZONTAL, 5);

	TextCompass = new wxTextCtrl(this, wxID_ANY, ("---"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(120, 20)), wxTE_READONLY | wxTE_CENTER);
	TextCompass->SetFont(ApFont(Skalefaktor * 10, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	TextCompass->SetForegroundColour(wxColour(0, 0, 64));
	TextCompass->SetBackgroundColour(wxColour(255, 255, 225));

	bSizer10->Add(TextCompass, 0, wxALIGN_CENTER_HORIZONTAL, 5);

	StaticLine2 = new wxStaticLine(this, wxID_ANY, wxDefaultPosition, wxSize(-1, wxRound(Skalefaktor * FromDIP(wxSize(2, 2)).y)), wxLI_HORIZONTAL);
	StaticLine2->SetMaxSize(FromDIP(wxSize(-1, Skalefaktor * 2)));

	bSizer10->Add(StaticLine2, 0, wxALL | wxEXPAND, 4);

	wxFlexGridSizer* fgSizer4;
	fgSizer4 = new wxFlexGridSizer(0, 3, 0, 0);
	fgSizer4->SetFlexibleDirection(wxBOTH);
	fgSizer4->SetNonFlexibleGrowMode(wxFLEX_GROWMODE_SPECIFIED);

	wxString ParameterChoiseChoices[] = { ("------------"), ("Response"), ("WindTrim"), ("RudderGain") };
	int ParameterChoiseNChoices = sizeof(ParameterChoiseChoices) / sizeof(wxString);
	ParameterChoise = new wxChoice(this, wxID_ANY, wxDefaultPosition, Skalefaktor * FromDIP(wxSize(69, 18)), ParameterChoiseNChoices, ParameterChoiseChoices, 0);
	ParameterChoise->SetSelection(3);
	ParameterChoise->SetFont(ApFont(Skalefaktor * 6, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	ParameterChoise->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_MENU));
	ParameterChoise->SetMinSize(FromDIP(wxSize(Skalefaktor * 69, -1)));

	fgSizer4->Add(ParameterChoise, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_CENTER_HORIZONTAL, 0);

	wxString ParameterValueChoices[] = { ("-"), ("1"), ("2"), ("3"), ("4"), ("5"), ("6"), ("7"), ("8"), ("9") };
	int ParameterValueNChoices = sizeof(ParameterValueChoices) / sizeof(wxString);
	ParameterValue = new wxChoice(this, wxID_ANY, wxDefaultPosition, Skalefaktor * FromDIP(wxSize(28, 18)), ParameterValueNChoices, ParameterValueChoices, 0);
	ParameterValue->SetSelection(5);
	ParameterValue->SetFont(ApFont(Skalefaktor * 6, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	ParameterValue->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_MENU));
	ParameterValue->SetMinSize(FromDIP(wxSize(Skalefaktor * 28, -1)));

	fgSizer4->Add(ParameterValue, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_CENTER_HORIZONTAL, 0);

	buttonSet = new wxButton(this, wxID_ANY, _("Set"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(38, 18)), 0);
	buttonSet->SetFont(ApFont(Skalefaktor * 6, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonSet->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	buttonSet->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER));
	buttonSet->SetMinSize(Skalefaktor * FromDIP(wxSize(38, 18)));

	fgSizer4->Add(buttonSet, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 0);

	bSizer10->Add(fgSizer4, 0, wxALIGN_CENTER_HORIZONTAL | wxALL, 0);

	StaticLine3 = new wxStaticLine(this, wxID_ANY, wxDefaultPosition, wxSize(-1, wxRound(Skalefaktor * FromDIP(wxSize(2, 2)).y)), wxLI_HORIZONTAL);
	StaticLine3->SetMaxSize(FromDIP(wxSize(-1, Skalefaktor * 2)));

	bSizer10->Add(StaticLine3, 0, wxALIGN_CENTER_HORIZONTAL | wxALL | wxEXPAND, 3);

	wxFlexGridSizer* fgSizer5;
	fgSizer5 = new wxFlexGridSizer(0, 4, 0, 0);
	fgSizer5->SetFlexibleDirection(wxBOTH);
	fgSizer5->SetNonFlexibleGrowMode(wxFLEX_GROWMODE_SPECIFIED);

	buttonDecOne = new wxButton(this, wxID_ANY, ("-1"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(34, 34)), 0);
	buttonDecOne->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonDecOne->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER));

	fgSizer5->Add(buttonDecOne, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 1);

	buttonDecTen = new wxButton(this, wxID_ANY, ("-10"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(30, 30)), 0);
	buttonDecTen->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonDecTen->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER));

	fgSizer5->Add(buttonDecTen, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT, 1);

	buttonIncTen = new wxButton(this, wxID_ANY, ("+10"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(30, 30)), 0);
	buttonIncTen->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonIncTen->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER));

	fgSizer5->Add(buttonIncTen, 0, wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT, 1);

	buttonIncOne = new wxButton(this, wxID_ANY, ("+1"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(34, 34)), 0);
	buttonIncOne->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonIncOne->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER));

	fgSizer5->Add(buttonIncOne, 0, wxALIGN_CENTER_VERTICAL, 1);

	bSizer10->Add(fgSizer5, 0, wxALIGN_CENTER_HORIZONTAL | wxALL, 0);

	wxGridSizer* gSizer7;
	gSizer7 = new wxGridSizer(0, 2, 0, 0);

	buttonAuto = new wxButton(this, wxID_ANY, ("Auto"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(65, 28)), 0 | wxBORDER_DEFAULT);
	buttonAuto->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonAuto->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	buttonAuto->SetBackgroundColour(wxColour(255, 0, 0));

	gSizer7->Add(buttonAuto, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP | wxALIGN_CENTER_VERTICAL, 1);

	buttonStandby = new wxButton(this, wxID_ANY, ("Standby"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(65, 28)), 0);
	buttonStandby->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonStandby->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	buttonStandby->SetBackgroundColour(wxColour(0, 255, 0));

	gSizer7->Add(buttonStandby, 0, wxALIGN_CENTER_HORIZONTAL | wxTOP | wxALIGN_CENTER_VERTICAL, 1);

	buttonAutoWind = new wxButton(this, wxID_ANY, ("Auto-Wind"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(65, 28)), 0);
	buttonAutoWind->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
	buttonAutoWind->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	buttonAutoWind->SetBackgroundColour(wxColour(255, 128, 128));

	gSizer7->Add(buttonAutoWind, 0, wxALIGN_CENTER_HORIZONTAL | wxBOTTOM | wxALIGN_CENTER_VERTICAL, 1);

	buttonTrack = new wxButton(this, wxID_ANY, ("Track"), wxDefaultPosition, Skalefaktor * FromDIP(wxSize(65, 28)), 0);
	buttonTrack->SetFont(ApFont(Skalefaktor * 8, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_BOLD));
	buttonTrack->SetForegroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNTEXT));
	buttonTrack->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_ACTIVEBORDER));

	gSizer7->Add(buttonTrack, 0, wxALIGN_CENTER_HORIZONTAL | wxALIGN_CENTER_VERTICAL, 1);

	bSizer10->Add(gSizer7, 0, wxALIGN_CENTER | wxALL, 0);

#ifdef __OCPN__ANDROID__
	// The text comes from OpenCPN's font settings, the boxes from its toolbar
	// scale: grow a box that is lower than its text.
	wxWindow* texts[] = { TextStatus, TextCompass, ParameterChoise, ParameterValue,
		buttonSet, buttonDecOne, buttonDecTen, buttonIncTen, buttonIncOne,
		buttonAuto, buttonStandby, buttonAutoWind, buttonTrack };
	for (wxWindow* w : texts) {
		const int need = w->GetCharHeight() * 3 / 2;
		const wxSize min = w->GetMinSize();
		if (min.y < need)
			w->SetMinSize(wxSize(min.x, need));
	}
#endif

	this->SetSizer(bSizer10);
	this->Layout();

	this->Centre(wxBOTH);

	// Connect Events
	this->Connect(wxEVT_ACTIVATE_APP, wxActivateEventHandler(m_dialog::OnActiveApp));
	this->Connect(wxEVT_CLOSE_WINDOW, wxCloseEventHandler(m_dialog::OnCloseApp));
	TextStatus->Connect(wxEVT_LEFT_DOWN, wxMouseEventHandler(m_dialog::OnKlickInDisplay), NULL, this);
	TextCompass->Connect(wxEVT_LEFT_DOWN, wxMouseEventHandler(m_dialog::OnKlickInDisplay), NULL, this);
	ParameterChoise->Connect(wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler(m_dialog::OnSelectParameter), NULL, this);
	buttonSet->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnSetParameterValue), NULL, this);
	buttonDecOne->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnDecrementOne), NULL, this);
	buttonDecTen->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnDecrementTen), NULL, this);
	buttonIncTen->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnIncrementTen), NULL, this);
	buttonIncOne->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnIncrementOne), NULL, this);
	buttonAuto->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnAuto), NULL, this);
	buttonStandby->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnStandby), NULL, this);
	buttonAutoWind->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnAutoWind), NULL, this);
	buttonTrack->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnTrack), NULL, this);

#ifdef __OCPN__ANDROID__
	buttonClose->Connect(wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler(m_dialog::OnCloseButton), NULL, this);
	// Only the title moves the dialog. A drag that starts on a button must
	// not end up as a course change. Qt turns the touch into mouse events,
	// so no gesture code (and no private wxQt header) is needed.
	TitleText->Connect(wxEVT_LEFT_DOWN, wxMouseEventHandler(m_dialog::OnTitleMouse), NULL, this);
	TitleText->Connect(wxEVT_LEFT_UP, wxMouseEventHandler(m_dialog::OnTitleMouse), NULL, this);
	TitleText->Connect(wxEVT_MOTION, wxMouseEventHandler(m_dialog::OnTitleMouse), NULL, this);
	TitleText->Connect(wxEVT_MOUSE_CAPTURE_LOST, wxMouseCaptureLostEventHandler(m_dialog::OnTitleCaptureLost), NULL, this);
	// The plugin recolours the buttons and displays as the pilot's state
	// changes, all through wx: pick that up whenever the dialog goes idle.
	this->Connect(wxEVT_IDLE, wxIdleEventHandler(m_dialog::OnIdleColours));
	SyncColours();
	// Long press on the display opens the menu.
	m_longPress.SetOwner(this, wxID_ANY);
	this->Bind(wxEVT_TIMER, &m_dialog::OnLongPressTimer, this, m_longPress.GetId());
	wxWindow* displays[] = { TextStatus, TextCompass };
	for (wxWindow* d : displays) {
		d->Connect(wxEVT_LEFT_DOWN, wxMouseEventHandler(m_dialog::OnDisplayMouse), NULL, this);
		d->Connect(wxEVT_LEFT_UP, wxMouseEventHandler(m_dialog::OnDisplayMouse), NULL, this);
		d->Connect(wxEVT_MOTION, wxMouseEventHandler(m_dialog::OnDisplayMouse), NULL, this);
	}
#endif
}

#ifdef __OCPN__ANDROID__
void m_dialog::MoveOnScreen(wxPoint pos)
{
	const wxRect area = ApUsableArea();
	const wxSize size = GetSize();
	pos.x = wxMax(area.x, wxMin(pos.x, area.GetRight() + 1 - size.x));
	pos.y = wxMax(area.y, wxMin(pos.y, area.GetBottom() + 1 - size.y));
	Move(pos);
}

void m_dialog::FitOnScreen()
{
	SetSizeHints(wxDefaultSize, wxDefaultSize);
	Layout();
	Fit();
	MoveOnScreen(GetPosition());
}

void m_dialog::StartDrag(wxPoint mouse)
{
	m_dragging = true;
	m_dragPos = GetPosition();
	m_dragMouse = mouse;
}

void m_dialog::DragTo(wxPoint mouse)
{
	if (m_dragging)
		MoveOnScreen(m_dragPos + mouse - m_dragMouse);
}

void m_dialog::EndDrag()
{
	m_dragging = false;
	if (TitleText->HasCapture())
		TitleText->ReleaseMouse();
}

// Screen positions are taken from the event: the title moves with the
// dialog, so its client position alone would drift while dragging.
void m_dialog::OnTitleMouse(wxMouseEvent& event)
{
	const wxPoint mouse = TitleText->ClientToScreen(event.GetPosition());
	if (event.LeftDown()) {
		StartDrag(mouse);
		StartLongPress(mouse);
		if (!TitleText->HasCapture())
			TitleText->CaptureMouse();
	}
	else if (event.LeftUp()) {
		m_longPress.Stop();
		EndDrag();
	}
	else if (event.Dragging()) {
		TrackLongPress(mouse);
		DragTo(mouse);
	}
}

// The display's own tap handling (OnKlickInDisplay) still runs.
void m_dialog::OnDisplayMouse(wxMouseEvent& event)
{
	wxWindow* w = static_cast<wxWindow*>(event.GetEventObject());
	const wxPoint mouse = w->ClientToScreen(event.GetPosition());
	if (event.LeftDown())
		StartLongPress(mouse);
	else if (event.LeftUp())
		m_longPress.Stop();
	else if (event.Dragging())
		TrackLongPress(mouse);
	event.Skip();
}

void m_dialog::StartLongPress(const wxPoint& screenPos)
{
	m_pressPos = screenPos;
	m_longPress.StartOnce(600);
}

// A finger that moves is dragging or scrolling, not holding.
void m_dialog::TrackLongPress(const wxPoint& screenPos)
{
	const int slop = FromDIP(wxSize(10, 10)).x;
	if (std::abs(screenPos.x - m_pressPos.x) > slop || std::abs(screenPos.y - m_pressPos.y) > slop)
		m_longPress.Stop();
}

void m_dialog::OnLongPressTimer(wxTimerEvent& event)
{
	EndDrag();  // the menu takes over from a title press
	OnLongPress(m_pressPos);
}

void m_dialog::OnTitleCaptureLost(wxMouseCaptureLostEvent& event)
{
	m_dragging = false;
}

static wxString ApCssColour(const wxColour& c)
{
	return wxString::Format(wxT("#%02x%02x%02x"), c.Red(), c.Green(), c.Blue());
}

static int ApLuma(const wxColour& c)
{
	return (299 * c.Red() + 587 * c.Green() + 114 * c.Blue()) / 1000;
}

// wx hands the dialog's own foreground (the system window colour, white on
// most themes) down to controls that set none. Keep text readable.
static wxColour ApReadable(const wxColour& fg, const wxColour& bg)
{
	if (std::abs(ApLuma(fg) - ApLuma(bg)) >= 100)
		return fg;
	return ApLuma(bg) > 128 ? *wxBLACK : *wxWHITE;
}

// Qt's Android style draws native-looking controls from its own images and
// ignores the palette that wx's SetBackgroundColour() and
// SetForegroundColour() set. A Qt style sheet replaces that drawing, so give
// each control one with its wx colours, and renew it when they change.
void m_dialog::SyncColours()
{
	struct Item { wxWindow* w; const wxChar* sel; bool button; };
	const Item items[] = {
		{ this, wxT("QDialog"), false }, { TitleText, wxT("QLabel"), false },
		{ TextStatus, NULL, false }, { TextCompass, NULL, false },
		{ ParameterChoise, NULL, false }, { ParameterValue, NULL, false },
		{ buttonSet, wxT("QPushButton"), true },
		{ buttonDecOne, wxT("QPushButton"), true }, { buttonDecTen, wxT("QPushButton"), true },
		{ buttonIncTen, wxT("QPushButton"), true }, { buttonIncOne, wxT("QPushButton"), true },
		{ buttonAuto, wxT("QPushButton"), true }, { buttonStandby, wxT("QPushButton"), true },
		{ buttonAutoWind, wxT("QPushButton"), true }, { buttonTrack, wxT("QPushButton"), true },
		{ buttonClose, wxT("QPushButton"), true },
	};
	wxASSERT(WXSIZEOF(items) <= WXSIZEOF(m_css));
	for (size_t i = 0; i < WXSIZEOF(items); i++) {
		wxWindow* w = items[i].w;
		if (!w)
			continue;
		const wxColour bg = w->GetBackgroundColour();
		const wxColour fg0 = w->GetForegroundColour();
		if (!bg.IsOk() || !fg0.IsOk())
			continue;
		const wxColour fg = ApReadable(fg0, bg);
		const wxString body = wxT("background-color: ") + ApCssColour(bg) +
		                      wxT("; color: ") + ApCssColour(fg) + wxT(";");
		wxString css;
		if (w == TitleText) {
			// The title sits on the dialog's background, not its own.
			css = wxT("QLabel { background: transparent; color: ") +
			      ApCssColour(ApReadable(fg0, GetBackgroundColour())) + wxT("; }");
		}
		else if (items[i].button) {
			// A border is what makes Qt draw the button from the sheet.
			css = wxString(items[i].sel) + wxT(" { ") + body +
			      wxT(" border: 1px solid #808080; border-radius: 4px; padding: 0px; } ") +
			      items[i].sel + wxT(":pressed { background-color: ") +
			      ApCssColour(bg.ChangeLightness(75)) + wxT("; }");
		}
		else if (items[i].sel)
			css = wxString(items[i].sel) + wxT(" { ") + body + wxT(" }");
		else
			css = body + wxT(" border: 1px solid #808080;");
		if (css == m_css[i])
			continue;
		m_css[i] = css;
		QWidget* q = static_cast<QWidget*>(w->GetHandle());
		if (q)
			q->setStyleSheet(QString::fromUtf8(css.utf8_str()));
	}
}

void m_dialog::OnIdleColours(wxIdleEvent& event)
{
	SyncColours();
	event.Skip();
}
#endif

m_dialog::~m_dialog()
{
	// Disconnect Events
	this->Disconnect( wxEVT_ACTIVATE_APP, wxActivateEventHandler( m_dialog::OnActiveApp ) );
	this->Disconnect( wxEVT_CLOSE_WINDOW, wxCloseEventHandler( m_dialog::OnCloseApp ) );
	TextStatus->Disconnect( wxEVT_LEFT_DOWN, wxMouseEventHandler( m_dialog::OnKlickInDisplay ), NULL, this );
	TextCompass->Disconnect( wxEVT_LEFT_DOWN, wxMouseEventHandler( m_dialog::OnKlickInDisplay ), NULL, this );
	ParameterChoise->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( m_dialog::OnSelectParameter ), NULL, this );
	buttonSet->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnSetParameterValue ), NULL, this );
	buttonDecOne->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnDecrementOne ), NULL, this );
	buttonDecTen->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnDecrementTen ), NULL, this );
	buttonIncTen->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnIncrementTen ), NULL, this );
	buttonIncOne->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnIncrementOne ), NULL, this );
	buttonAuto->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnAuto ), NULL, this );
	buttonStandby->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnStandby ), NULL, this );
	buttonAutoWind->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnAutoWind ), NULL, this );
	buttonTrack->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_dialog::OnTrack ), NULL, this );

}

m_Parameterdialog::m_Parameterdialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	// The settings go on 'page'. On Android it scrolls, so OK and Cancel
	// below it stay on a phone screen.
#ifdef __OCPN__ANDROID__
	wxScrolledWindow* page = new wxScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL | wxVSCROLL);
	page->SetScrollRate(FromDIP(wxSize(10, 10)).x, FromDIP(wxSize(10, 10)).y);
#else
	wxWindow* page = this;
#endif

	wxBoxSizer* bSizer2;
	bSizer2 = new wxBoxSizer( wxVERTICAL );

    // The emblem is the panel artwork. On its own row, top left; the
    // autopilot type starts below it.
    wxString dataDir = GetPluginDataDir("raymarine_autopilot_pi") + wxFileName::GetPathSeparator() + _T("data") + wxFileName::GetPathSeparator();
#if wxCHECK_VERSION(3, 1, 6) && !defined(__OCPN__ANDROID__)
    // A bundle in logical pixels: wx draws it from the SVG for the screen's
    // DPI. (A plain bitmap at the DPI's pixel size would be scaled up again.)
    const wxSize emblemSize(40, 40);
    wxBitmapBundle emblem = wxBitmapBundle::FromSVGFile(dataDir + _T("RaymarineAuto_panel.svg"), emblemSize);
    if (!emblem.IsOk()) {
        wxImage png(dataDir + _T("RaymarineAuto_emblem.png"), wxBITMAP_TYPE_PNG);
        if (png.IsOk())
            emblem = wxBitmapBundle(wxBitmap(png.Rescale(emblemSize.x, emblemSize.y, wxIMAGE_QUALITY_HIGH)));
    }
#else
    // Draw it from the SVG at the size it is shown, the PNG only if that fails.
    wxSize emblemSize = FromDIP(wxSize(40, 40));
    wxBitmap emblem = GetBitmapFromSVGFile(dataDir + _T("RaymarineAuto_panel.svg"), emblemSize.x, emblemSize.y);
    if (!emblem.IsOk()) {
        wxImage png(dataDir + _T("RaymarineAuto_emblem.png"), wxBITMAP_TYPE_PNG);
        if (png.IsOk()) {
            png.Rescale(emblemSize.x, emblemSize.y, wxIMAGE_QUALITY_HIGH);
            emblem = wxBitmap(png);
        }
    }
#endif
    m_bitmap1 = new wxStaticBitmap(page, wxID_ANY, emblem, wxDefaultPosition, wxDefaultSize, 0);
    bSizer2->Add(m_bitmap1, 0, wxALL, 5);

	m_AutopilotTypeText = new wxStaticText( page, wxID_ANY, _("Autopilot Type  :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_AutopilotTypeText->Wrap( -1 );
	m_AutopilotTypeText->SetFont( wxFont( wxNORMAL_FONT->GetPointSize(), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxEmptyString ) );

	wxString m_AutopilotTypeChoices[] = { _("Raymarine Seatalk1 Autopilots (S1,S2,S3, ...), connected over NMEA0183/Seatalk1 translater"), _("Raymarine Seatalk1 Autopilot  connected over N2K/SeatalkNG Raymarine E22158 converter"), _("Raymarine EVO Autopilot (connected over N2K / SeatalkNG)"), _("Raymarine EVO Autopilot (connected over Seasmart NMEA0183 $PCDIN)") };
	int m_AutopilotTypeNChoices = sizeof( m_AutopilotTypeChoices ) / sizeof( wxString );
	m_AutopilotType = new wxChoice( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_AutopilotTypeNChoices, m_AutopilotTypeChoices, 0 );
	m_AutopilotType->SetSelection( 0 );

	wxBoxSizer* typeRow = new wxBoxSizer( wxHORIZONTAL );
	typeRow->Add( m_AutopilotTypeText, 0, wxALIGN_CENTER_VERTICAL | wxLEFT | wxRIGHT, 5 );
	typeRow->Add( m_AutopilotType, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5 );
	bSizer2->Add( typeRow, 0, wxEXPAND | wxBOTTOM, 5 );

	m_staticline42 = new wxStaticLine( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer2->Add( m_staticline42, 0, wxEXPAND | wxALL, 5 );
	m_checkParameters = new wxCheckBox( page, wxID_ANY, _("Autopilot Parameters changeable"), wxDefaultPosition, wxDefaultSize, 0 );
	m_checkParameters->SetValue(true);
	bSizer2->Add( m_checkParameters, 0, wxALL, 5 );

	wxFlexGridSizer* fgSizer51;
	fgSizer51 = new wxFlexGridSizer( 0, 3, 0, 0 );
	fgSizer51->SetFlexibleDirection( wxBOTH );
	fgSizer51->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer51->Add( 20, 0, 1, wxEXPAND, 5 );

	m_NoStandbyCounterValueText11 = new wxStaticText( page, wxID_ANY, _("Autopilot Control display zoom factor          "), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_NoStandbyCounterValueText11->Wrap( -1 );
	fgSizer51->Add( m_NoStandbyCounterValueText11, 0, wxALIGN_CENTER_VERTICAL|wxALL, 3 );

	m_Skalefaktor = new wxSlider( page, wxID_ANY, 0, 0, 10, wxDefaultPosition, FromDIP(wxSize( 220,-1 )), wxSL_BOTH|wxSL_BOTTOM|wxSL_HORIZONTAL|wxSL_LABELS );
	m_Skalefaktor->SetFont( wxFont( 7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );

	fgSizer51->Add( m_Skalefaktor, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 0 );


	bSizer2->Add( fgSizer51, 0, 0, 0 );

	m_SendNewAutoWind = new wxCheckBox( page, wxID_ANY, _("Send new \"Auto-Wind\" Command when \"Wind Shift\""), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_SendNewAutoWind, 0, wxALL, 5 );

	m_SendNewAutoonStandby = new wxCheckBox( page, wxID_ANY, _("Send new \"Auto\" or \"Auto-Wind\" Command, when \"Standby\" is not send from here, but the \"Auto\" was from here"), wxDefaultPosition, wxDefaultSize, 0 );
	m_SendNewAutoonStandby->SetMaxSize( FromDIP(wxSize( 680,-1 )) );

	bSizer2->Add( m_SendNewAutoonStandby, 0, wxALL|wxEXPAND, 5 );

	m_NewStandbyNoStandbyReceived = new wxCheckBox( page, wxID_ANY, _("Send new \"Auto\" Command, when No Standby-Information is received from other Instrument or from here"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_NewStandbyNoStandbyReceived, 0, wxALL, 5 );

	wxFlexGridSizer* fgSizer2;
	fgSizer2 = new wxFlexGridSizer( 0, 4, 0, 0 );
	fgSizer2->SetFlexibleDirection( wxBOTH );
	fgSizer2->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer2->Add( 18, 0, 1, wxEXPAND, 3 );

	m_NoStandbyCounter =  new wxTextCtrl( page, wxID_ANY, ("0"), wxDefaultPosition, FromDIP(wxSize( 40,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_NoStandbyCounter->HasFlag( wxTE_MULTILINE ) )
	{
	m_NoStandbyCounter->SetMaxLength( 2 );
	}
	#else
	m_NoStandbyCounter->SetMaxLength( 2 );
	#endif
	fgSizer2->Add( m_NoStandbyCounter, 0, wxALL|wxALIGN_CENTER_VERTICAL, 3 );

	m_NoStandbyCounterValueText = new wxStaticText( page, wxID_ANY, _("Counter for Autopilot is in Standby Mode, but without \"Standby\" Command received"), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_NoStandbyCounterValueText->Wrap( -1 );
	fgSizer2->Add( m_NoStandbyCounterValueText, 0, wxALL|wxALIGN_CENTER_VERTICAL, 3 );

	m_ResetStandbyCounter = new wxButton( page, wxID_ANY, _("Reset"), wxDefaultPosition, wxDefaultSize, 0 );
	m_ResetStandbyCounter->SetFont( wxFont( wxNORMAL_FONT->GetPointSize(), wxFONTFAMILY_DEFAULT, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );

	fgSizer2->Add( m_ResetStandbyCounter, 0, wxALL|wxALIGN_CENTER_VERTICAL, 0 );


	fgSizer2->Add( 0, 0, 1, wxEXPAND, 3 );

	wxString m_SelectCounterStandbyChoices[] = { ("1"), ("2"), ("3"), ("4"), ("5"), ("6"), ("7"), ("8"), ("9"), ("10") };
	int m_SelectCounterStandbyNChoices = sizeof( m_SelectCounterStandbyChoices ) / sizeof( wxString );
	m_SelectCounterStandby = new wxChoice( page, wxID_ANY, wxDefaultPosition, FromDIP(wxSize( 40,20 )), m_SelectCounterStandbyNChoices, m_SelectCounterStandbyChoices, 0 );
	m_SelectCounterStandby->SetSelection( 0 );
	fgSizer2->Add( m_SelectCounterStandby, 0, wxALL|wxALIGN_CENTER_VERTICAL|wxALIGN_CENTER_HORIZONTAL, 3 );

	m_Text = new wxStaticText( page, wxID_ANY, _("Value, for maximum  \"Not recived Standby Commands\" not sending \"Auto\" Command again"), wxDefaultPosition, FromDIP(wxSize( 500,-1 )), 0 );
	m_Text->Wrap( -1 );
	fgSizer2->Add( m_Text, 0, wxALL|wxALIGN_CENTER_VERTICAL, 3 );


	fgSizer2->Add( 0, 0, 1, wxEXPAND, 3 );


	fgSizer2->Add( 0, 0, 1, wxEXPAND, 3 );

	m_ChangeValueToLast = new wxCheckBox( page, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	m_ChangeValueToLast->SetValue(true);
	fgSizer2->Add( m_ChangeValueToLast, 0, wxALL|wxALIGN_CENTER_VERTICAL, 3 );

	m_Text1 = new wxStaticText( page, wxID_ANY, _("Change course value back to the last Compass course value, the Course Computer\nhad, before the Auto Signal lost"), wxDefaultPosition, FromDIP(wxSize( 500,-1 )), 0 );
	m_Text1->Wrap( -1 );
    fgSizer2->Add(m_Text1, 0, wxALL | wxALIGN_CENTER_VERTICAL, 3);

    fgSizer2->Add(0, 0, 1, wxEXPAND, 5);
    fgSizer2->Add(18, 0, 1, wxEXPAND, 5);
    fgSizer2->Add(40, 20, 1, wxEXPAND, 5);

    wxFlexGridSizer* fgSizer13;
    fgSizer13 = new wxFlexGridSizer(0, 2, 0, 0);
    fgSizer13->SetFlexibleDirection(wxBOTH);
    fgSizer13->SetNonFlexibleGrowMode(wxFLEX_GROWMODE_SPECIFIED);

    m_staticText18 = new wxStaticText(page, wxID_ANY, _("Max course change (deg) : "),  wxDefaultPosition, wxDefaultSize, 0);
    m_staticText18->Wrap(-1);
    fgSizer13->Add(m_staticText18, 0, wxALIGN_CENTER_VERTICAL | wxALL, 3);

    MaxNewAutoValue = new wxTextCtrl(page, wxID_ANY, _("40"), wxDefaultPosition, wxDefaultSize, wxTE_CENTER);
    MaxNewAutoValue->SetMaxLength(3);
    MaxNewAutoValue->SetMaxSize(wxSize(40, -1));

    fgSizer13->Add(MaxNewAutoValue, 0, wxALL, 0);

    fgSizer2->Add(fgSizer13, 1, wxEXPAND, 0);

	bSizer2->Add( fgSizer2, 0, wxEXPAND, 5 );

	m_SendTrack = new wxCheckBox( page, wxID_ANY, _("Send \"Track\" automatic when Autopilot has new Waypoint. Be careful with this normaly you have to accept yourself."), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_SendTrack, 0, wxALL, 5 );

	wxFlexGridSizer* fgSizer5;
	fgSizer5 = new wxFlexGridSizer( 0, 3, 0, 0 );
	fgSizer5->SetFlexibleDirection( wxBOTH );
	fgSizer5->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer5->Add( 18, 0, 1, wxEXPAND, 5 );

	m_TimeToSendNewWaypiont = new wxTextCtrl( page, wxID_ANY, ("10"), wxDefaultPosition, FromDIP(wxSize( 40,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_TimeToSendNewWaypiont->HasFlag( wxTE_MULTILINE ) )
	{
	m_TimeToSendNewWaypiont->SetMaxLength( 2 );
	}
	#else
	m_TimeToSendNewWaypiont->SetMaxLength( 2 );
	#endif
	fgSizer5->Add( m_TimeToSendNewWaypiont, 0, wxALL, 5 );

	m_NoStandbyCounterValueText1 = new wxStaticText( page, wxID_ANY, _("Time in seconds to wait before sending \"Track\" sentence."), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_NoStandbyCounterValueText1->Wrap( -1 );
	fgSizer5->Add( m_NoStandbyCounterValueText1, 0, wxALIGN_CENTER_VERTICAL|wxALL, 3 );


	bSizer2->Add( fgSizer5, 0, wxEXPAND, 5 );

	wxFlexGridSizer* fgSizer1;
	fgSizer1 = new wxFlexGridSizer( 0, 2, 0, 0 );
	fgSizer1->SetFlexibleDirection( wxBOTH );
	fgSizer1->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_STALKreceivename = new wxTextCtrl( page, wxID_ANY, ("STALK"), wxDefaultPosition, FromDIP(wxSize( 45,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_STALKreceivename->HasFlag( wxTE_MULTILINE ) )
	{
	m_STALKreceivename->SetMaxLength( 5 );
	}
	#else
	m_STALKreceivename->SetMaxLength( 6 ); // To support $PSMDST 
	#endif
	fgSizer1->Add( m_STALKreceivename, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_staticText11 = new wxStaticText( page, wxID_ANY, _("NMEA Sentencename from  Seatalk bus converted by SeatalkLink"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText11->Wrap( -1 );
	fgSizer1->Add( m_staticText11, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_STALKsendname = new wxTextCtrl( page, wxID_ANY, ("STALK"), wxDefaultPosition, FromDIP(wxSize( 45,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_STALKsendname->HasFlag( wxTE_MULTILINE ) )
	{
	m_STALKsendname->SetMaxLength( 5 );
	}
	#else
	m_STALKsendname->SetMaxLength( 6 ); // To support $PSMDST
	#endif
	fgSizer1->Add( m_STALKsendname, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_staticText21 = new wxStaticText( page, wxID_ANY, _("NMEA Sentencename to Seatalk bus converted by SeatalkLink"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText21->Wrap( -1 );
	fgSizer1->Add( m_staticText21, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	bSizer2->Add( fgSizer1, 0, wxEXPAND, 5 );

	m_WriteMessages = new wxCheckBox( page, wxID_ANY, _("Write Message Info to OPENCPN Logfile"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_WriteMessages, 0, wxALL, 5 );

    m_Soundoutput = new wxCheckBox(page, wxID_ANY, _("Give sound message outputs"), wxDefaultPosition, wxDefaultSize, 0);
    bSizer2->Add(m_Soundoutput, 0, wxALL, 5);
  
	m_WriteDebug = new wxCheckBox( page, wxID_ANY, _("Debug all \"$STALK\" Messages into OPENCPN Logfile"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_WriteDebug, 0, wxALL, 5 );

	m_ModyfyRMC = new wxCheckBox( page, wxID_ANY, _("Modify RMC Sentence as \"$ECRMC\" and replace or fill with Variationfield with the value from WMM Plugin"), wxDefaultPosition, FromDIP(wxSize(690, -1)), 0 );
	bSizer2->Add( m_ModyfyRMC, 0, wxALL, 5 );

	m_staticline4 = new wxStaticLine( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer2->Add( m_staticline4, 0, wxALL|wxEXPAND, 5 );

	m_allowautocog = new wxCheckBox( page, wxID_ANY, _("Allow use AUTO-COG function"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer2->Add( m_allowautocog, 0, wxALL, 5 );

	wxFlexGridSizer* fgSizer5111;
	fgSizer5111 = new wxFlexGridSizer( 0, 6, 0, 0 );
	fgSizer5111->SetFlexibleDirection( wxBOTH );
	fgSizer5111->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer5111->Add( 20, 0, 1, wxEXPAND, 5 );

	m_sensebilitytext1 = new wxStaticText( page, wxID_ANY, _("the autopilot controller will get new +1 or -1 keystroke information to hold the Course Over Ground."), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_sensebilitytext1->Wrap( -1 );
	fgSizer5111->Add( m_sensebilitytext1, 0, wxALL, 0 );


	bSizer2->Add( fgSizer5111, 0, wxEXPAND, 0 );

	wxFlexGridSizer* fgSizer511;
	fgSizer511 = new wxFlexGridSizer( 0, 6, 0, 0 );
	fgSizer511->SetFlexibleDirection( wxBOTH );
	fgSizer511->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer511->Add( 20, 0, 1, wxEXPAND, 7 );

	m_sensebilitytext = new wxStaticText( page, wxID_ANY, _("Sensibility "), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_sensebilitytext->Wrap( -1 );
	fgSizer511->Add( m_sensebilitytext, 0, wxALIGN_CENTER_VERTICAL|wxALL, 3 );


	fgSizer511->Add( 30, 0, 1, wxEXPAND, 5 );

	m_slowtext = new wxStaticText( page, wxID_ANY, _("slow"), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_slowtext->Wrap( -1 );
	m_slowtext->SetFont( wxFont( 7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );
	m_slowtext->SetForegroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT ) );

	fgSizer511->Add( m_slowtext, 0, wxALL, 8 );

	m_cogsensibility = new wxSlider( page, wxID_ANY, 15, 1, 30, wxDefaultPosition, FromDIP(wxSize( 220,-1 )), wxSL_BOTH|wxSL_BOTTOM|wxSL_HORIZONTAL|wxSL_INVERSE );
	m_cogsensibility->SetFont( wxFont( 7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );

	fgSizer511->Add( m_cogsensibility, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 2 );

	m_fast = new wxStaticText( page, wxID_ANY, _("fast"), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_fast->Wrap( -1 );
	m_fast->SetFont( wxFont( 7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxEmptyString ) );
	m_fast->SetForegroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_HIGHLIGHT ) );

	fgSizer511->Add( m_fast, 0, wxALL, 8 );


	bSizer2->Add( fgSizer511, 0, wxEXPAND, 6 );

	wxFlexGridSizer* fgSizer52;
	fgSizer52 = new wxFlexGridSizer( 0, 3, 0, 0 );
	fgSizer52->SetFlexibleDirection( wxBOTH );
	fgSizer52->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer52->Add( 18, 0, 0, wxEXPAND, 5 );

	m_maxdegreediff = new wxTextCtrl( page, wxID_ANY, ("45"), wxDefaultPosition, FromDIP(wxSize( 40,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_maxdegreediff->HasFlag( wxTE_MULTILINE ) )
	{
	m_maxdegreediff->SetMaxLength( 3 );
	}
	#else
	m_maxdegreediff->SetMaxLength( 3 );
	#endif
	fgSizer52->Add( m_maxdegreediff, 0, wxALL, 3 );

	m_maxdegtext = new wxStaticText( page, wxID_ANY, _("maximum difference between COG and magnetic heading in degrees"), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_maxdegtext->Wrap( -1 );
	fgSizer52->Add( m_maxdegtext, 0, wxALIGN_CENTER_VERTICAL|wxALL, 3 );


	bSizer2->Add( fgSizer52, 0, wxEXPAND, 0 );

	wxFlexGridSizer* fgSizer521;
	fgSizer521 = new wxFlexGridSizer( 0, 3, 0, 0 );
	fgSizer521->SetFlexibleDirection( wxBOTH );
	fgSizer521->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer521->Add( 18, 0, 0, wxEXPAND, 5 );

	m_minspeedcog = new wxTextCtrl( page, wxID_ANY, ("1.5"), wxDefaultPosition, FromDIP(wxSize( 40,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_minspeedcog->HasFlag( wxTE_MULTILINE ) )
	{
	m_minspeedcog->SetMaxLength( 3 );
	}
	#else
	m_minspeedcog->SetMaxLength( 3 );
	#endif
	fgSizer521->Add( m_minspeedcog, 0, wxALL, 3 );

	m_minspeed = new wxStaticText( page, wxID_ANY, _("minimun speed in nodes (SOG) for using AUTO-COG function"), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_minspeed->Wrap( -1 );
	fgSizer521->Add( m_minspeed, 0, wxALIGN_CENTER_VERTICAL|wxALL, 3 );


	bSizer2->Add( fgSizer521, 0, wxEXPAND, 0 );

	wxFlexGridSizer* fgSizer522;
	fgSizer522 = new wxFlexGridSizer( 0, 3, 0, 0 );
	fgSizer522->SetFlexibleDirection( wxBOTH );
	fgSizer522->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );


	fgSizer522->Add( 18, 0, 0, wxEXPAND, 5 );

	m_maxchangehdg = new wxTextCtrl( page, wxID_ANY, ("20"), wxDefaultPosition, FromDIP(wxSize( 40,20 )), wxTE_CENTER );
	#ifdef __WXGTK__
	if ( !m_maxchangehdg->HasFlag( wxTE_MULTILINE ) )
	{
	m_maxchangehdg->SetMaxLength( 3 );
	}
	#else
	m_maxchangehdg->SetMaxLength( 3 );
	#endif
	fgSizer522->Add( m_maxchangehdg, 0, wxALL, 3 );

	m_maxchangehdgtext = new wxStaticText( page, wxID_ANY, _("maximum change of the \"is set pilot heading\" from last set in degrees"), wxDefaultPosition, FromDIP(wxSize( -1,-1 )), 0 );
	m_maxchangehdgtext->Wrap( -1 );
	fgSizer522->Add( m_maxchangehdgtext, 0, wxALIGN_CENTER_VERTICAL|wxALL, 3 );


	bSizer2->Add( fgSizer522, 1, wxEXPAND, 5 );
	
	m_staticline41 = new wxStaticLine( page, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	bSizer2->Add( m_staticline41, 0, wxEXPAND | wxALL, 6 );

	m_sdbSizer1 = new wxStdDialogButtonSizer();
	m_sdbSizer1OK = new wxButton( this, wxID_OK );
	m_sdbSizer1->AddButton( m_sdbSizer1OK );
	m_sdbSizer1Cancel = new wxButton( this, wxID_CANCEL );
	m_sdbSizer1->AddButton( m_sdbSizer1Cancel );
	m_sdbSizer1->Realize();

#ifdef __OCPN__ANDROID__
	page->SetSizer( bSizer2 );
	wxBoxSizer* outer = new wxBoxSizer( wxVERTICAL );
	outer->Add( page, 1, wxEXPAND, 0 );
	outer->Add( m_sdbSizer1, 0, wxALL | wxALIGN_RIGHT, 5 );
	this->SetSizer( outer );

	// As big as the settings need, but inside OpenCPN's window, never under
	// Android's navigation bar or taskbar: a tap on OK or Cancel there goes
	// to Android, which sends OpenCPN to the background.
	const wxRect area = ApUsableArea();
	const wxSize content = bSizer2->CalcMin();
	const wxSize buttons = m_sdbSizer1->CalcMin();
	const int scrollbar = FromDIP(wxSize(20, 20)).x;
	const int w = wxMin(content.x + scrollbar, area.width * 95 / 100);
	const int h = wxMin(content.y + buttons.y + scrollbar, area.height * 90 / 100);
	page->SetMinSize( wxSize(10, 10) );  // let the page be smaller than its content
	this->SetSize( w, h );
	this->Layout();
	page->FitInside();
	this->Move( area.x + (area.width - w) / 2, area.y + (area.height - h) / 2 );
#else
	bSizer2->Add( m_sdbSizer1, 1, wxALL, 5 );


	this->SetSizer( bSizer2 );
	this->Layout();

	this->Centre( wxBOTH );
#endif

	// Connect Events
	m_AutopilotType->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( m_Parameterdialog::OnChoiceAutoPilot ), NULL, this );
	m_checkParameters->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnParameterChanged ), NULL, this );
	m_SendNewAutoWind->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnAutoWindNew ), NULL, this );
	m_SendNewAutoonStandby->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnNewAuto ), NULL, this );
    m_NewStandbyNoStandbyReceived->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(m_Parameterdialog::OnNewAutoNoStandby), NULL, this);
	m_ResetStandbyCounter->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnStandbyCounterReset ), NULL, this );
    m_ChangeValueToLast->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(m_Parameterdialog::OnChangeValueToLast), NULL, this);
	m_allowautocog->Connect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnAutoCogchange ), NULL, this );
}

m_Parameterdialog::~m_Parameterdialog()
{
	// Disconnect Events
	m_AutopilotType->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( m_Parameterdialog::OnChoiceAutoPilot ), NULL, this );
	m_checkParameters->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnParameterChanged ), NULL, this );
	m_SendNewAutoWind->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnAutoWindNew ), NULL, this );
	m_SendNewAutoonStandby->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnNewAuto ), NULL, this );
    m_NewStandbyNoStandbyReceived->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(m_Parameterdialog::OnNewAutoNoStandby), NULL, this);
	m_ResetStandbyCounter->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnStandbyCounterReset ), NULL, this );
    m_ChangeValueToLast->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler(m_Parameterdialog::OnChangeValueToLast), NULL, this);
	m_allowautocog->Disconnect( wxEVT_COMMAND_CHECKBOX_CLICKED, wxCommandEventHandler( m_Parameterdialog::OnAutoCogchange ), NULL, this );
}
