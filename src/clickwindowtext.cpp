/////////////////////////////////////////////////////////////////////////////
// Name:        clickwindowtext.cpp
// Purpose:  
// Author:      Cesar Mauri Loba (cesar at crea-si dot com)
// Modified by: 
// Created:     
// Copyright:   (C) 2008-09 Cesar Mauri Loba - CREA Software Systems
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

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "clickwindowtext.h"
#include "clickwindowcontroller.h"

/*!
 * CClickWindowText constructors
 */

CClickWindowText::CClickWindowText( wxWindow* parent,  const wxString& name)
{
    m_noClickButton = NULL;
    m_leftButton = NULL;
    m_middleButton = NULL;
    m_rightButton = NULL;
    m_dragButton = NULL;
    m_dragRightButton = NULL;
    m_dblClickButton = NULL;
    m_scrollUpButton = NULL;
    m_scrollDownButton = NULL;
    m_btnShowFrame = NULL;
    m_btnToggleMacros = NULL;
    m_macroSizer = NULL;
    m_isVertical = (name == CLICK_WINDOW_TEXT_VERTICAL);

	Create(parent, name);
}


/*!
 * CClickWindowText destructor
 */

CClickWindowText::~CClickWindowText()
{
}

/*!
 * Control creation for CClickWindow
 */

void CClickWindowText::CreateControls(const wxString& name)
{  
    if (!wxXmlResource::Get()->LoadDialog(this, GetParent(), name))
        wxLogError(wxT("Missing wxXmlResource::Get()->Load() in OnInit()?"));
    m_noClickButton = XRCCTRL(*this, "ID_BUTTON_NOCLICK", wxToggleButton);
    m_leftButton = XRCCTRL(*this, "ID_BTN_LEFT", wxToggleButton);
    m_middleButton = XRCCTRL(*this, "ID_BTN_MIDDLE", wxToggleButton);
    m_rightButton = XRCCTRL(*this, "ID_BTN_RIGHT", wxToggleButton);
    m_dragButton = XRCCTRL(*this, "ID_BTN_DRAG", wxToggleButton);
    m_dragRightButton = XRCCTRL(*this, "ID_BTN_DRAG_RIGHT", wxToggleButton);
    m_dblClickButton = XRCCTRL(*this, "ID_BTN_DBLCLICK", wxToggleButton);
    m_scrollUpButton = XRCCTRL(*this, "ID_BTN_SCROLL_UP", wxToggleButton);
    m_scrollDownButton = XRCCTRL(*this, "ID_BTN_SCROLL_DOWN", wxToggleButton);
    m_btnShowFrame = XRCCTRL(*this, "ID_BUTTON_SHOW_FRAME", wxButton);

	wxSizer* mainSizer = GetSizer();
	if (mainSizer) {
		int flag = m_isVertical ? (wxGROW | wxALL) : (wxALIGN_CENTER_VERTICAL | wxALL);
		m_btnToggleMacros = new wxButton(this, ID_MACRO_TOGGLE_BTN, _T("+"));
		m_btnToggleMacros->SetToolTip(_("Expand macros"));
		mainSizer->Add(m_btnToggleMacros, 0, flag, 3);

		m_macroSizer = new wxBoxSizer(m_isVertical ? wxVERTICAL : wxHORIZONTAL);
		mainSizer->Add(m_macroSizer, 0, m_isVertical ? wxGROW : wxALIGN_CENTER_VERTICAL, 0);

		ConnectToggleMacrosEvents(m_btnToggleMacros);
	}

	ConnectEvents();
}

void CClickWindowText::UpdateButtons (bool noClickStatus, CClickWindowController::EButton selected, CClickWindowController::EButton locked)
{
	// Update no click button
	m_noClickButton->SetValue (!noClickStatus);
	
	// Update selected button (foreground color)
	switch (selected)
	{
	case CClickWindowController::LEFT:
		UpdateSelectedButtons (GetLeftButton());
		break;
	case CClickWindowController::MIDDLE:
		UpdateSelectedButtons (GetMiddleButton());
		break;
	case CClickWindowController::RIGHT:
		UpdateSelectedButtons (GetRightButton());
		break;
	case CClickWindowController::DRAG:
		UpdateSelectedButtons (GetDragButton());
		break;
	case CClickWindowController::DRAG_RIGHT:
		UpdateSelectedButtons (GetDragRightButton());
		break;
	case CClickWindowController::DBLCLICK:
		UpdateSelectedButtons (GetDblClickButton());
		break;
	case CClickWindowController::SCROLL_UP:
		UpdateSelectedButtons (GetScrollUpButton());
		break;
	case CClickWindowController::SCROLL_DOWN:
		UpdateSelectedButtons (GetScrollDownButton());
		break;
	default:
		assert (false);
	}

	// Update locked button (toggled)
	switch (locked)
	{
	case CClickWindowController::LEFT:
		UpdateLockedButtons (GetLeftButton());
		break;
	case CClickWindowController::MIDDLE:
		UpdateLockedButtons (GetMiddleButton());
		break;
	case CClickWindowController::RIGHT:
		UpdateLockedButtons (GetRightButton());
		break;
	case CClickWindowController::DRAG:
		UpdateLockedButtons (GetDragButton());
		break;
	case CClickWindowController::DRAG_RIGHT:
		UpdateLockedButtons (GetDragRightButton());
		break;
	case CClickWindowController::DBLCLICK:
		UpdateLockedButtons (GetDblClickButton());
		break;
	case CClickWindowController::SCROLL_UP:
		UpdateLockedButtons (GetScrollUpButton());
		break;
	case CClickWindowController::SCROLL_DOWN:
		UpdateLockedButtons (GetScrollDownButton());
		break;
	default:
		assert (false);
	}
}

void CClickWindowText::UpdateSelectedButtons (wxControl* btnSelected)
{
	wxControl* buttons[] = {
		GetLeftButton(), GetMiddleButton(), GetRightButton(),
		GetDragButton(), GetDragRightButton(), GetDblClickButton(),
		GetScrollUpButton(), GetScrollDownButton()
	};
	for (unsigned int i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
		wxToggleButton* btn = (wxToggleButton*)buttons[i];
		bool shouldSelect = (buttons[i] == btnSelected);
		if (btn->GetValue() != shouldSelect)
			btn->SetValue(shouldSelect);
	}
}

void CClickWindowText::UpdateLockedButtons (wxControl* btnLocked)
{
	wxControl* buttons[] = {
		GetLeftButton(), GetMiddleButton(), GetRightButton(),
		GetDragButton(), GetDragRightButton(), GetDblClickButton(),
		GetScrollUpButton(), GetScrollDownButton()
	};
	for (unsigned int i = 0; i < sizeof(buttons) / sizeof(buttons[0]); ++i) {
		wxToggleButton* btn = (wxToggleButton*)buttons[i];
		wxString label = btn->GetLabel();
		if (buttons[i] == btnLocked) {
			label.SetChar (0, wxChar('['));
			label.SetChar (label.Length()-1, wxChar(']'));
		}
		else {
			label.SetChar (0, wxChar(' '));
			label.SetChar (label.Length()-1, wxChar(' '));
		}
		btn->SetLabel(label);
	}
}

wxControl* CClickWindowText::GetNoClickButton()
{
	return m_noClickButton;
}

wxControl* CClickWindowText::GetLeftButton()
{
	return m_leftButton;
}

wxControl* CClickWindowText::GetMiddleButton()
{
	return m_middleButton;
}

wxControl* CClickWindowText::GetRightButton()
{
	return m_rightButton;
}

wxControl* CClickWindowText::GetDragButton()
{
	return m_dragButton;
}

wxControl* CClickWindowText::GetDragRightButton()
{
	return m_dragRightButton;
}

wxControl* CClickWindowText::GetDblClickButton()
{
	return m_dblClickButton;
}

wxControl* CClickWindowText::GetScrollUpButton()
{
	return m_scrollUpButton;
}

wxControl* CClickWindowText::GetScrollDownButton()
{
	return m_scrollDownButton;
}

wxControl* CClickWindowText::GetShowFrame()
{
	return m_btnShowFrame;
}
	
void CClickWindowText::OnMainWindowShow ( wxShowEvent& event )
{
	if (event.IsShown())
		m_btnShowFrame->SetLabel(_("Hide main window"));
	else
		m_btnShowFrame->SetLabel(_("Show main window"));		
	event.Skip (false);
}

static wxString BuildTextMacroTooltip(const MacroEntry& entry)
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

void CClickWindowText::RebuildMacros (const std::vector<MacroEntry>& macros, bool expanded, bool enabled)
{
	if (!m_macroSizer) return;

	m_macroSizer->Clear(false);
	for (size_t i = 0; i < m_macroButtons.size(); ++i) {
		m_macroButtons[i]->Destroy();
	}
	m_macroButtons.clear();

	int flag = m_isVertical ? (wxGROW | wxALL) : (wxALIGN_CENTER_VERTICAL | wxALL);
	for (size_t i = 0; i < macros.size(); ++i) {
		wxToggleButton* btn = new wxToggleButton(this, ID_MACRO_BTN_BASE + (int)i, macros[i].GetShortComboLabel());
		btn->SetToolTip(BuildTextMacroTooltip(macros[i]));
		m_macroSizer->Add(btn, 0, flag, 3);
		ConnectMacroButtonEvents(btn);
		m_macroButtons.push_back(btn);
	}

	UpdateMacros(macros, expanded, enabled);
	Layout();
	Fit();
}

void CClickWindowText::UpdateMacros (const std::vector<MacroEntry>& macros, bool expanded, bool enabled)
{
	if (m_btnToggleMacros) {
		m_btnToggleMacros->SetLabel(expanded ? _T("-") : _T("+"));
		m_btnToggleMacros->SetToolTip(expanded ? _("Collapse macros") : _("Expand macros"));
	}

	size_t count = m_macroButtons.size();
	if (macros.size() < count) count = macros.size();
	for (size_t i = 0; i < count; ++i) {
		wxToggleButton* btn = m_macroButtons[i];
		btn->SetLabel(macros[i].GetShortComboLabel());
		btn->SetToolTip(BuildTextMacroTooltip(macros[i]));
		btn->SetValue(macros[i].active && enabled);
		if (macros[i].active && enabled) {
			btn->SetBackgroundColour(wxColour(0x24, 0xA8, 0x4B));
			btn->SetForegroundColour(*wxWHITE);
		}
		else {
			btn->SetBackgroundColour(wxNullColour);
			btn->SetForegroundColour(wxNullColour);
		}
		btn->Enable(enabled);
		btn->Show(expanded);
		btn->Refresh();
	}
	Layout();
}
