/////////////////////////////////////////////////////////////////////////////
// Name:        clickwindowtext.h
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

#ifndef _CLICKWINDOWTEXT_H_
#define _CLICKWINDOWTEXT_H_

#include "clickwindow.h"
#include "wx/xrc/xmlres.h"
#include "wx/tglbtn.h"
#include <wx/button.h>
#include <vector>

class wxToggleButton;
class wxBoxSizer;

#define CLICK_WINDOW_TEXT wxT("ID_CCLICKWINDOW_TEXT")
#define CLICK_WINDOW_TEXT_VERTICAL wxT("ID_CLICKWINDOW_TEXT_VERTICAL")

class CClickWindowText: public CClickWindow
{    
public:
    /// Constructors
    CClickWindowText( wxWindow* parent, const wxString& name);

    /// Destructor
    ~CClickWindowText();

private:
    /// Creates the controls and sizers
    void CreateControls(const wxString& name);

	virtual void UpdateButtons (bool noClickStatus, CClickWindowController::EButton selected,
			CClickWindowController::EButton locked);

	virtual void RebuildMacros (const std::vector<MacroEntry>& macros, bool expanded, bool enabled);
	virtual void UpdateMacros (const std::vector<MacroEntry>& macros, bool expanded, bool enabled);
protected:

	virtual void OnMainWindowShow ( wxShowEvent& event );

	virtual wxControl* GetNoClickButton();
    virtual wxControl* GetLeftButton();
    virtual wxControl* GetMiddleButton();
    virtual wxControl* GetRightButton();
    virtual wxControl* GetDragButton();
    virtual wxControl* GetDragRightButton();
    virtual wxControl* GetDblClickButton();
    virtual wxControl* GetScrollUpButton();
    virtual wxControl* GetScrollDownButton();
    virtual wxControl* GetShowFrame();

	void UpdateSelectedButtons ( wxControl* btnSelected );

	void UpdateLockedButtons ( wxControl* btnLocked );

    wxToggleButton* m_noClickButton;
    wxToggleButton* m_leftButton;
    wxToggleButton* m_middleButton;
    wxToggleButton* m_rightButton;
    wxToggleButton* m_dragButton;
    wxToggleButton* m_dragRightButton;
    wxToggleButton* m_dblClickButton;
    wxToggleButton* m_scrollUpButton;
    wxToggleButton* m_scrollDownButton;
    wxButton* m_btnShowFrame;
    wxButton* m_btnToggleMacros;
    wxBoxSizer* m_macroSizer;
    std::vector<wxToggleButton*> m_macroButtons;
    bool m_isVertical;
};

#endif
    // _CLICKWINDOWTEXT_H_
