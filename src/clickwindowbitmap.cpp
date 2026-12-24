/////////////////////////////////////////////////////////////////////////////
// Name:        cclickwindowbitmap.cpp
// Purpose:     
// Author:      Cesar Mauri Loba
// Modified by: 
// Created:     16/11/2009 15:10:47
// RCS-ID:      
// Copyright:   (C) 2008-15 Cesar Mauri Loba - CREA Software Systems
// 
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program.  If not, see <http://www.gnu.org/licenses/>.
/////////////////////////////////////////////////////////////////////////////

// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif


#include "clickwindowbitmap.h"
#include "macroicon.h"

#include "resources/buttonNoClick.xpm"
#include "resources/buttonLeft.xpm"
#include "resources/buttonLeftDisabled.xpm"
#include "resources/buttonMiddle.xpm"
#include "resources/buttonMiddleDisabled.xpm"
#include "resources/buttonRight.xpm"
#include "resources/buttonRightDisabled.xpm"
#include "resources/buttonDrag.xpm"
#include "resources/buttonDragDisabled.xpm"
#include "resources/buttonDragRight.xpm"
#include "resources/buttonDragRightDisabled.xpm"
#include "resources/buttonDblLeft.xpm"
#include "resources/buttonDblLeftDisabled.xpm"
#include "resources/buttonHideMainWindow.xpm"
#include "resources/buttonDblLeftLocked.xpm"
#include "resources/buttonDblLeftSelectedLocked.xpm"
#include "resources/buttonDblLeftSelected.xpm"
#include "resources/buttonDragLocked.xpm"
#include "resources/buttonDragSelectedLocked.xpm"
#include "resources/buttonDragSelected.xpm"
#include "resources/buttonDragRightLocked.xpm"
#include "resources/buttonDragRightSelectedLocked.xpm"
#include "resources/buttonDragRightSelected.xpm"
#include "resources/buttonLeftLocked.xpm"
#include "resources/buttonLeftSelectedLocked.xpm"
#include "resources/buttonLeftSelected.xpm"
#include "resources/buttonNoClickSelected.xpm"
#include "resources/buttonMiddleLocked.xpm"
#include "resources/buttonMiddleSelectedLocked.xpm"
#include "resources/buttonMiddleSelected.xpm"
#include "resources/buttonRightLocked.xpm"
#include "resources/buttonRightSelectedLocked.xpm"
#include "resources/buttonRightSelected.xpm"
#include "resources/buttonShowMainWindow.xpm"
#include "resources/buttonScrollUp.xpm"
#include "resources/buttonScrollUpDisabled.xpm"
#include "resources/buttonScrollUpLocked.xpm"
#include "resources/buttonScrollUpSelectedLocked.xpm"
#include "resources/buttonScrollUpSelected.xpm"
#include "resources/buttonScrollDown.xpm"
#include "resources/buttonScrollDownDisabled.xpm"
#include "resources/buttonScrollDownLocked.xpm"
#include "resources/buttonScrollDownSelectedLocked.xpm"
#include "resources/buttonScrollDownSelected.xpm"


/*!
 * CClickWindowBitmap constructors
 */

CClickWindowBitmap::CClickWindowBitmap( wxWindow* parent, const wxString& name)
: m_bmpButtonDblLeftLocked(buttonDblLeftLocked)
, m_bmpButtonDblLeftSelectedLocked(buttonDblLeftSelectedLocked)
, m_bmpButtonDblLeftSelected(buttonDblLeftSelected)
, m_bmpButtonDblLeft(buttonDblLeft)
, m_bmpButtonDragLocked(buttonDragLocked)
, m_bmpButtonDragSelectedLocked(buttonDragSelectedLocked)
, m_bmpButtonDragSelected(buttonDragSelected)
, m_bmpButtonDrag(buttonDrag)
, m_bmpButtonDragRightLocked(buttonDragRightLocked)
, m_bmpButtonDragRightSelectedLocked(buttonDragRightSelectedLocked)
, m_bmpButtonDragRightSelected(buttonDragRightSelected)
, m_bmpButtonDragRight(buttonDragRight)
, m_bmpButtonHideMainWindow(buttonHideMainWindow)
, m_bmpButtonLeftLocked(buttonLeftLocked)
, m_bmpButtonLeftSelectedLocked(buttonLeftSelectedLocked)
, m_bmpButtonLeftSelected(buttonLeftSelected)
, m_bmpButtonLeft(buttonLeft)
, m_bmpButtonNoClickSelected(buttonNoClickSelected)
, m_bmpButtonNoClick(buttonNoClick)
, m_bmpButtonMiddleLocked(buttonMiddleLocked)
, m_bmpButtonMiddleSelectedLocked(buttonMiddleSelectedLocked)
, m_bmpButtonMiddleSelected(buttonMiddleSelected)
, m_bmpButtonMiddle(buttonMiddle)
, m_bmpButtonRightLocked(buttonRightLocked)
, m_bmpButtonRightSelectedLocked(buttonRightSelectedLocked)
, m_bmpButtonRightSelected(buttonRightSelected)
, m_bmpButtonRight(buttonRight)
, m_bmpButtonShowMainWindow(buttonShowMainWindow)
, m_bmpButtonScrollUpLocked(buttonScrollUpLocked)
, m_bmpButtonScrollUpSelectedLocked(buttonScrollUpSelectedLocked)
, m_bmpButtonScrollUpSelected(buttonScrollUpSelected)
, m_bmpButtonScrollUp(buttonScrollUp)
, m_bmpButtonScrollDownLocked(buttonScrollDownLocked)
, m_bmpButtonScrollDownSelectedLocked(buttonScrollDownSelectedLocked)
, m_bmpButtonScrollDownSelected(buttonScrollDownSelected)
, m_bmpButtonScrollDown(buttonScrollDown)
{
	m_btnNoClick = NULL;
	m_btnLeft = NULL;
	m_btnMiddle = NULL;
	m_btnRight = NULL;
	m_btnDrag = NULL;
	m_btnDragRight = NULL;
	m_btnDblLeft = NULL;
	m_btnScrollUp = NULL;
	m_btnScrollDown = NULL;
	m_btnShowFrame = NULL;
	m_btnToggleMacros = NULL;
	m_macroSizer = NULL;
	m_isVertical = (name == CLICK_WINDOW_BITMAP_VERTICAL);

    Create(parent, name);
}

/*!
 * CClickWindowBitmap destructor
 */

CClickWindowBitmap::~CClickWindowBitmap()
{
}

/*!
 * Control creation for CClickWindowBitmap
 */

void CClickWindowBitmap::CreateControls(const wxString& name)
{    
    if (!wxXmlResource::Get()->LoadDialog(this, GetParent(), name))
        wxLogError(wxT("Missing wxXmlResource::Get()->Load() in OnInit()?"));
    m_btnNoClick = XRCCTRL(*this, "ID_BITMAPBUTTON_NOCLICK", wxBitmapButton);
    m_btnLeft = XRCCTRL(*this, "ID_BITMAPBUTTON_LEFT", wxBitmapButton);
    m_btnMiddle = XRCCTRL(*this, "ID_BITMAPBUTTON_MIDDLE", wxBitmapButton);
    m_btnRight = XRCCTRL(*this, "ID_BITMAPBUTTON_RIGHT", wxBitmapButton);
    m_btnDrag = XRCCTRL(*this, "ID_BITMAPBUTTON_DRAG", wxBitmapButton);
    m_btnDragRight = XRCCTRL(*this, "ID_BITMAPBUTTON_DRAG_RIGHT", wxBitmapButton);
    m_btnDblLeft = XRCCTRL(*this, "ID_BITMAPBUTTON_DBLCLICK", wxBitmapButton);
    m_btnScrollUp = XRCCTRL(*this, "ID_BITMAPBUTTON_SCROLL_UP", wxBitmapButton);
    m_btnScrollDown = XRCCTRL(*this, "ID_BITMAPBUTTON_SCROLL_DOWN", wxBitmapButton);
    m_btnShowFrame = XRCCTRL(*this, "ID_BITMAPBUTTON", wxBitmapButton);

	wxSizer* mainSizer = GetSizer();
	if (mainSizer) {
		int alignFlag = m_isVertical ? (wxALIGN_CENTER_HORIZONTAL | wxALL) : (wxALIGN_CENTER_VERTICAL | wxALL);
		m_btnToggleMacros = new wxBitmapButton(this, ID_MACRO_TOGGLE_BTN,
			CreateExpandCollapseBitmap(false, m_isVertical),
			wxDefaultPosition, wxSize(48, 48), wxNO_BORDER);
		m_btnToggleMacros->SetToolTip(_("Expand macros"));
		mainSizer->Add(m_btnToggleMacros, 0, alignFlag, 1);

		m_macroSizer = new wxBoxSizer(m_isVertical ? wxVERTICAL : wxHORIZONTAL);
		mainSizer->Add(m_macroSizer, 0, m_isVertical ? wxALIGN_CENTER_HORIZONTAL : wxALIGN_CENTER_VERTICAL, 0);

		ConnectToggleMacrosEvents(m_btnToggleMacros);
	}

	ConnectEvents ();
}

wxControl* CClickWindowBitmap::GetNoClickButton()
{
	return m_btnNoClick;
}

wxControl* CClickWindowBitmap::GetLeftButton()
{
	return m_btnLeft;
}

wxControl* CClickWindowBitmap::GetMiddleButton()
{
	return m_btnMiddle;
}

wxControl* CClickWindowBitmap::GetRightButton()
{
	return m_btnRight;
}

wxControl* CClickWindowBitmap::GetDragButton()
{
	return m_btnDrag;
}

wxControl* CClickWindowBitmap::GetDragRightButton()
{
	return m_btnDragRight;
}

wxControl* CClickWindowBitmap::GetDblClickButton()
{
	return m_btnDblLeft;
}

wxControl* CClickWindowBitmap::GetScrollUpButton()
{
	return m_btnScrollUp;
}

wxControl* CClickWindowBitmap::GetScrollDownButton()
{
	return m_btnScrollDown;
}

wxControl* CClickWindowBitmap::GetShowFrame()
{
	return m_btnShowFrame;
}

void CClickWindowBitmap::UpdateButtons (bool noClickStatus, CClickWindowController::EButton selected,
		CClickWindowController::EButton locked)
{
	// No click button
	
	if (noClickStatus) {
		m_btnNoClick->SetBitmapLabel (m_bmpButtonNoClick);
		m_btnLeft->Enable();
		m_btnMiddle->Enable();
		m_btnRight->Enable();
		m_btnDrag->Enable();
		m_btnDragRight->Enable();
		m_btnDblLeft->Enable();
		m_btnScrollUp->Enable();
		m_btnScrollDown->Enable();
	}
	else {
		m_btnNoClick->SetBitmapLabel (m_bmpButtonNoClickSelected);
		m_btnLeft->Disable();
		m_btnMiddle->Disable();
		m_btnRight->Disable();
		m_btnDrag->Disable();
		m_btnDragRight->Disable();
		m_btnDblLeft->Disable();
		m_btnScrollUp->Disable();
		m_btnScrollDown->Disable();
	}

	/* Update bitmaps */
	if (selected== CClickWindowController::LEFT)
		if (locked== CClickWindowController::LEFT)
			m_btnLeft->SetBitmapLabel (m_bmpButtonLeftSelectedLocked);
		else
			m_btnLeft->SetBitmapLabel (m_bmpButtonLeftSelected);
	else
		if (locked== CClickWindowController::LEFT)
			m_btnLeft->SetBitmapLabel (m_bmpButtonLeftLocked);
		else
			m_btnLeft->SetBitmapLabel (m_bmpButtonLeft);
		
	if (selected== CClickWindowController::MIDDLE)
		if (locked== CClickWindowController::MIDDLE)
			m_btnMiddle->SetBitmapLabel (m_bmpButtonMiddleSelectedLocked);
		else
			m_btnMiddle->SetBitmapLabel (m_bmpButtonMiddleSelected);
	else
		if (locked== CClickWindowController::MIDDLE)
			m_btnMiddle->SetBitmapLabel (m_bmpButtonMiddleLocked);
		else
			m_btnMiddle->SetBitmapLabel (m_bmpButtonMiddle);

	if (selected== CClickWindowController::RIGHT)
		if (locked== CClickWindowController::RIGHT)
			m_btnRight->SetBitmapLabel (m_bmpButtonRightSelectedLocked);
		else
			m_btnRight->SetBitmapLabel (m_bmpButtonRightSelected);
	else
		if (locked== CClickWindowController::RIGHT)
			m_btnRight->SetBitmapLabel (m_bmpButtonRightLocked);
		else
			m_btnRight->SetBitmapLabel (m_bmpButtonRight);

	if (selected== CClickWindowController::DRAG)
		if (locked== CClickWindowController::DRAG)
			m_btnDrag->SetBitmapLabel (m_bmpButtonDragSelectedLocked);
		else
			m_btnDrag->SetBitmapLabel (m_bmpButtonDragSelected);
	else
		if (locked== CClickWindowController::DRAG)
			m_btnDrag->SetBitmapLabel (m_bmpButtonDragLocked);
		else
			m_btnDrag->SetBitmapLabel (m_bmpButtonDrag);

	if (selected== CClickWindowController::DRAG_RIGHT)
		if (locked== CClickWindowController::DRAG_RIGHT)
			m_btnDragRight->SetBitmapLabel (m_bmpButtonDragRightSelectedLocked);
		else
			m_btnDragRight->SetBitmapLabel (m_bmpButtonDragRightSelected);
	else
		if (locked== CClickWindowController::DRAG_RIGHT)
			m_btnDragRight->SetBitmapLabel (m_bmpButtonDragRightLocked);
		else
			m_btnDragRight->SetBitmapLabel (m_bmpButtonDragRight);

	if (selected== CClickWindowController::DBLCLICK)
		if (locked== CClickWindowController::DBLCLICK)
			m_btnDblLeft->SetBitmapLabel (m_bmpButtonDblLeftSelectedLocked);
		else
			m_btnDblLeft->SetBitmapLabel (m_bmpButtonDblLeftSelected);
	else
		if (locked== CClickWindowController::DBLCLICK)
			m_btnDblLeft->SetBitmapLabel (m_bmpButtonDblLeftLocked);
		else
			m_btnDblLeft->SetBitmapLabel (m_bmpButtonDblLeft);

	if (selected== CClickWindowController::SCROLL_UP)
		if (locked== CClickWindowController::SCROLL_UP)
			m_btnScrollUp->SetBitmapLabel (m_bmpButtonScrollUpSelectedLocked);
		else
			m_btnScrollUp->SetBitmapLabel (m_bmpButtonScrollUpSelected);
	else
		if (locked== CClickWindowController::SCROLL_UP)
			m_btnScrollUp->SetBitmapLabel (m_bmpButtonScrollUpLocked);
		else
			m_btnScrollUp->SetBitmapLabel (m_bmpButtonScrollUp);

	if (selected== CClickWindowController::SCROLL_DOWN)
		if (locked== CClickWindowController::SCROLL_DOWN)
			m_btnScrollDown->SetBitmapLabel (m_bmpButtonScrollDownSelectedLocked);
		else
			m_btnScrollDown->SetBitmapLabel (m_bmpButtonScrollDownSelected);
	else
		if (locked== CClickWindowController::SCROLL_DOWN)
			m_btnScrollDown->SetBitmapLabel (m_bmpButtonScrollDownLocked);
		else
			m_btnScrollDown->SetBitmapLabel (m_bmpButtonScrollDown);
}

void CClickWindowBitmap::OnMainWindowShow ( wxShowEvent& event )
{
	if (event.IsShown()) {
		m_btnShowFrame->SetBitmapLabel(m_bmpButtonHideMainWindow);
		m_btnShowFrame->SetToolTip(_("Hide main window"));
	}
	else {
		m_btnShowFrame->SetBitmapLabel(m_bmpButtonShowMainWindow);
		m_btnShowFrame->SetToolTip(_("Show main window"));
	}
	// Set to true to propagate events to the text mode clickwindow
	event.Skip (true);
}

static wxString BuildMacroTooltip(const MacroEntry& entry)
{
	wxString name = entry.GetDisplayName();
	if (name.IsEmpty()) name = _T("?");
	switch (entry.mode) {
	case MACRO_TAP:
		return name + _T(" (") + _("Press and release") + _T(")");
	case MACRO_HOLD:
		return name + _T(" (") + _("Hold (ON/OFF)") + _T(")");
	case MACRO_REPEAT:
		return name + wxString::Format(_T(" (%s, %u ms)"), _("Repeat (ON/OFF)").c_str(), entry.intervalMs);
	case MACRO_BURST:
		return name + wxString::Format(_T(" (%s: %u x 50 ms)"), _("Repeat N times").c_str(), entry.repeatCount);
	default:
		return name;
	}
}

void CClickWindowBitmap::RebuildMacros (const std::vector<MacroEntry>& macros, bool expanded, bool enabled)
{
	if (!m_macroSizer) return;

	m_macroSizer->Clear(false);
	for (size_t i = 0; i < m_macroButtons.size(); ++i) {
		m_macroButtons[i]->Destroy();
	}
	m_macroButtons.clear();

	int alignFlag = m_isVertical ? (wxALIGN_CENTER_HORIZONTAL | wxALL) : (wxALIGN_CENTER_VERTICAL | wxALL);
	for (size_t i = 0; i < macros.size(); ++i) {
		wxBitmap bmp = CreateMacroBitmap(macros[i], enabled);
		wxBitmapButton* btn = new wxBitmapButton(this, ID_MACRO_BTN_BASE + (int)i, bmp,
			wxDefaultPosition, wxSize(48, 48), wxNO_BORDER);
		btn->SetToolTip(BuildMacroTooltip(macros[i]));
		m_macroSizer->Add(btn, 0, alignFlag, 1);
		ConnectMacroButtonEvents(btn);
		m_macroButtons.push_back(btn);
	}

	UpdateMacros(macros, expanded, enabled);
	Layout();
	Fit();
}

void CClickWindowBitmap::UpdateMacros (const std::vector<MacroEntry>& macros, bool expanded, bool enabled)
{
	if (m_btnToggleMacros) {
		m_btnToggleMacros->SetBitmapLabel(CreateExpandCollapseBitmap(expanded, m_isVertical));
		m_btnToggleMacros->SetToolTip(expanded ? _("Collapse macros") : _("Expand macros"));
		m_btnToggleMacros->Refresh();
	}

	size_t count = m_macroButtons.size();
	if (macros.size() < count) count = macros.size();
	for (size_t i = 0; i < count; ++i) {
		wxBitmapButton* btn = m_macroButtons[i];
		btn->SetBitmapLabel(CreateMacroBitmap(macros[i], enabled));
		btn->SetToolTip(BuildMacroTooltip(macros[i]));
		btn->Enable(enabled);
		btn->Show(expanded);
		btn->Refresh();
	}
	Layout();
}

