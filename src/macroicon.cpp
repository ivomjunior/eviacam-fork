/////////////////////////////////////////////////////////////////////////////
// Name:        macroicon.cpp
// Purpose:     Crisp 48x48 key-symbol bitmap renderer for Click Bar macros
// Copyright:   (C) 2026 eViacam fork contributors
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
/////////////////////////////////////////////////////////////////////////////
#include "macroicon.h"
#include <wx/dcmemory.h>
#include <wx/brush.h>
#include <wx/pen.h>
#include <wx/font.h>
#include <wx/colour.h>

static const wxColour kBarBg(0x66, 0x66, 0x66);
static const wxColour kKeyInactiveFill(0x42, 0x42, 0x42);
static const wxColour kKeyInactiveBorder(0x22, 0x22, 0x22);
static const wxColour kKeyActiveFill(0x24, 0xA8, 0x4B);
static const wxColour kKeyActiveBorder(0x14, 0x5E, 0x2A);
static const wxColour kKeyActiveInner(0x7D, 0xF0, 0x9B);
static const wxColour kKeyDisabledFill(0x52, 0x52, 0x52);
static const wxColour kKeyDisabledBorder(0x33, 0x33, 0x33);
static const wxColour kFgEnabled(0xFF, 0xFF, 0xFF);
static const wxColour kFgDisabled(0x88, 0x88, 0x88);

wxBitmap CreateExpandCollapseBitmap(bool expanded, bool isVertical)
{
	wxBitmap bmp(48, 48);
	wxMemoryDC dc(bmp);

	dc.SetBackground(wxBrush(kBarBg));
	dc.Clear();

	dc.SetPen(wxPen(kKeyInactiveBorder, 2));
	dc.SetBrush(wxBrush(kKeyInactiveFill));
	dc.DrawRoundedRectangle(3, 3, 42, 42, 6);

	dc.SetPen(wxPen(kFgEnabled, 1));
	dc.SetBrush(wxBrush(kFgEnabled));

	wxPoint pts[3];
	if (isVertical) {
		if (!expanded) {
			// Chevron pointing down (expand)
			pts[0] = wxPoint(14, 19);
			pts[1] = wxPoint(34, 19);
			pts[2] = wxPoint(24, 31);
		}
		else {
			// Chevron pointing up (collapse)
			pts[0] = wxPoint(14, 29);
			pts[1] = wxPoint(34, 29);
			pts[2] = wxPoint(24, 17);
		}
	}
	else {
		if (!expanded) {
			// Chevron pointing right (expand)
			pts[0] = wxPoint(19, 14);
			pts[1] = wxPoint(19, 34);
			pts[2] = wxPoint(31, 24);
		}
		else {
			// Chevron pointing left (collapse)
			pts[0] = wxPoint(29, 14);
			pts[1] = wxPoint(29, 34);
			pts[2] = wxPoint(17, 24);
		}
	}
	dc.DrawPolygon(3, pts);

	dc.SelectObject(wxNullBitmap);
	return bmp;
}

static wxString GetCompactComboToken(const KeyboardCode& key)
{
	switch (key.GetSymbolType()) {
	case KeyboardCode::SYM_SHIFT:     return _T("SHF");
	case KeyboardCode::SYM_TAB:       return _T("TAB");
	case KeyboardCode::SYM_SPACE:     return _T("SPC");
	case KeyboardCode::SYM_ENTER:     return _T("ENT");
	case KeyboardCode::SYM_BACKSPACE: return _T("BSP");
	case KeyboardCode::SYM_UP:        return _T("UP");
	case KeyboardCode::SYM_DOWN:      return _T("DN");
	case KeyboardCode::SYM_LEFT:      return _T("LT");
	case KeyboardCode::SYM_RIGHT:     return _T("RT");
	default: break;
	}

	wxString lbl = key.GetShortLabel().Upper();
	if (lbl.IsEmpty()) return _T("?");
	if (lbl.Length() > 4)
		lbl = lbl.Left(4);
	return lbl;
}

wxBitmap CreateMacroBitmap(const MacroEntry& entry, bool enabled)
{
	wxBitmap bmp(48, 48);
	wxMemoryDC dc(bmp);

	dc.SetBackground(wxBrush(kBarBg));
	dc.Clear();

	wxColour fill = kKeyInactiveFill;
	wxColour border = kKeyInactiveBorder;
	wxColour fg = kFgEnabled;

	if (!enabled) {
		fill = kKeyDisabledFill;
		border = kKeyDisabledBorder;
		fg = kFgDisabled;
	}
	else if (entry.active) {
		fill = kKeyActiveFill;
		border = kKeyActiveBorder;
		fg = kFgEnabled;
	}

	dc.SetPen(wxPen(border, 2));
	dc.SetBrush(wxBrush(fill));
	dc.DrawRoundedRectangle(3, 3, 42, 42, 6);

	if (entry.active && enabled) {
		dc.SetPen(wxPen(kKeyActiveInner, 1));
		dc.SetBrush(*wxTRANSPARENT_BRUSH);
		dc.DrawRoundedRectangle(5, 5, 38, 38, 5);
	}

	unsigned int keyCount = entry.keyCount;
	if (keyCount < 1) keyCount = 1;
	if (keyCount > MacroEntry::MAX_KEYS) keyCount = MacroEntry::MAX_KEYS;

	if (keyCount == 1) {
		const KeyboardCode& key = entry.keys[0];
		const KeyboardCode::EKeySymbol sym = key.GetSymbolType();
		dc.SetPen(wxPen(fg, 3));
		dc.SetBrush(wxBrush(fg));

		switch (sym) {
		case KeyboardCode::SYM_SHIFT: {
			// Hollow upward Shift arrow (⇧)
			wxPoint pts[7];
			pts[0] = wxPoint(24, 10);
			pts[1] = wxPoint(37, 24);
			pts[2] = wxPoint(29, 24);
			pts[3] = wxPoint(29, 36);
			pts[4] = wxPoint(19, 36);
			pts[5] = wxPoint(19, 24);
			pts[6] = wxPoint(11, 24);
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			dc.SetPen(wxPen(fg, 3));
			dc.DrawPolygon(7, pts);
			break;
		}

		case KeyboardCode::SYM_TAB: {
			// Tab symbol (→|)
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(11, 24, 30, 24);
			wxPoint head[3];
			head[0] = wxPoint(22, 16);
			head[1] = wxPoint(31, 24);
			head[2] = wxPoint(22, 32);
			dc.SetBrush(wxBrush(fg));
			dc.SetPen(wxPen(fg, 1));
			dc.DrawPolygon(3, head);
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(35, 14, 35, 34);
			break;
		}

		case KeyboardCode::SYM_SPACE: {
			// Bold underline / spacebar symbol (␣)
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(12, 23, 12, 30);
			dc.DrawLine(12, 30, 36, 30);
			dc.DrawLine(36, 30, 36, 23);
			break;
		}

		case KeyboardCode::SYM_ENTER: {
			// Return arrow (↵)
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(34, 14, 34, 27);
			dc.DrawLine(34, 27, 15, 27);
			wxPoint head[3];
			head[0] = wxPoint(21, 21);
			head[1] = wxPoint(13, 27);
			head[2] = wxPoint(21, 33);
			dc.SetBrush(wxBrush(fg));
			dc.SetPen(wxPen(fg, 1));
			dc.DrawPolygon(3, head);
			break;
		}

		case KeyboardCode::SYM_BACKSPACE: {
			// Backspace pentagon with X
			wxPoint pts[5];
			pts[0] = wxPoint(11, 24);
			pts[1] = wxPoint(19, 14);
			pts[2] = wxPoint(36, 14);
			pts[3] = wxPoint(36, 34);
			pts[4] = wxPoint(19, 34);
			dc.SetBrush(*wxTRANSPARENT_BRUSH);
			dc.SetPen(wxPen(fg, 2));
			dc.DrawPolygon(5, pts);
			dc.DrawLine(23, 20, 31, 28);
			dc.DrawLine(31, 20, 23, 28);
			break;
		}

		case KeyboardCode::SYM_UP: {
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(24, 35, 24, 16);
			wxPoint head[3];
			head[0] = wxPoint(14, 23);
			head[1] = wxPoint(24, 12);
			head[2] = wxPoint(34, 23);
			dc.SetBrush(wxBrush(fg));
			dc.SetPen(wxPen(fg, 1));
			dc.DrawPolygon(3, head);
			break;
		}

		case KeyboardCode::SYM_DOWN: {
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(24, 13, 24, 32);
			wxPoint head[3];
			head[0] = wxPoint(14, 25);
			head[1] = wxPoint(24, 36);
			head[2] = wxPoint(34, 25);
			dc.SetBrush(wxBrush(fg));
			dc.SetPen(wxPen(fg, 1));
			dc.DrawPolygon(3, head);
			break;
		}

		case KeyboardCode::SYM_LEFT: {
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(35, 24, 16, 24);
			wxPoint head[3];
			head[0] = wxPoint(23, 14);
			head[1] = wxPoint(12, 24);
			head[2] = wxPoint(23, 34);
			dc.SetBrush(wxBrush(fg));
			dc.SetPen(wxPen(fg, 1));
			dc.DrawPolygon(3, head);
			break;
		}

		case KeyboardCode::SYM_RIGHT: {
			dc.SetPen(wxPen(fg, 3));
			dc.DrawLine(13, 24, 32, 24);
			wxPoint head[3];
			head[0] = wxPoint(25, 14);
			head[1] = wxPoint(36, 24);
			head[2] = wxPoint(25, 34);
			dc.SetBrush(wxBrush(fg));
			dc.SetPen(wxPen(fg, 1));
			dc.DrawPolygon(3, head);
			break;
		}

		case KeyboardCode::SYM_TEXT:
		default: {
			wxString label = key.GetShortLabel();
			if (label.IsEmpty()) label = _T("?");
			int px = 11;
			if (label.Length() == 1) px = 22;
			else if (label.Length() == 2) px = 16;
			else if (label.Length() == 3) px = 14;
			else px = 11;

			wxFont font(wxSize(0, px), wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
			dc.SetFont(font);
			dc.SetTextForeground(fg);
			wxSize ext = dc.GetTextExtent(label);
			dc.DrawText(label, (48 - ext.GetWidth()) / 2, (48 - ext.GetHeight()) / 2 - 1);
			break;
		}
		}
	}
	else {
		wxString lines[MacroEntry::MAX_KEYS];
		for (unsigned int i = 0; i < keyCount; ++i) {
			lines[i] = GetCompactComboToken(entry.keys[i]);
			if (i < keyCount - 1)
				lines[i] += _T("+");
		}

		int px = (keyCount == 2) ? 12 : 10;
		int lineHeight = 0;
		while (px >= 8) {
			wxFont font(wxSize(0, px), wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
			dc.SetFont(font);
			bool fits = true;
			for (unsigned int i = 0; i < keyCount; ++i) {
				wxSize ext = dc.GetTextExtent(lines[i]);
				if (ext.GetWidth() > 36) {
					fits = false;
					break;
				}
				if (ext.GetHeight() > lineHeight)
					lineHeight = ext.GetHeight();
			}
			if (fits) break;
			--px;
			lineHeight = 0;
		}
		if (lineHeight <= 0) lineHeight = px;

		wxFont font(wxSize(0, px < 8 ? 8 : px), wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
		dc.SetFont(font);
		dc.SetTextForeground(fg);

		int totalH = (int)keyCount * lineHeight;
		int areaTop = 6;
		int areaBottom = 38;
		int startY = areaTop + ((areaBottom - areaTop) - totalH) / 2;

		for (unsigned int i = 0; i < keyCount; ++i) {
			wxSize ext = dc.GetTextExtent(lines[i]);
			int x = (48 - ext.GetWidth()) / 2;
			int y = startY + (int)i * lineHeight;
			dc.DrawText(lines[i], x, y);
		}
	}

	// Subtle mode indicator in bottom-right corner
	dc.SetPen(wxPen(fg, 1));
	dc.SetBrush(wxBrush(fg));
	if (entry.mode == MACRO_REPEAT) {
		dc.DrawCircle(35, 39, 1);
		dc.DrawCircle(40, 39, 1);
	}
	else if (entry.mode == MACRO_HOLD) {
		dc.DrawRectangle(34, 39, 7, 2);
	}
	else if (entry.mode == MACRO_BURST) {
		if (keyCount == 1) {
			wxString badge = wxString::Format(_T("%ux"), entry.repeatCount);
			wxFont badgeFont(wxSize(0, 9), wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
			dc.SetFont(badgeFont);
			dc.SetTextForeground(fg);
			wxSize ext = dc.GetTextExtent(badge);
			int bx = 43 - ext.GetWidth();
			if (bx < 6) bx = 6;
			int by = 44 - ext.GetHeight();
			dc.DrawText(badge, bx, by);
		}
		else {
			dc.DrawCircle(31, 40, 1);
			dc.DrawCircle(35, 40, 1);
			dc.DrawCircle(39, 40, 1);
		}
	}

	dc.SelectObject(wxNullBitmap);
	return bmp;
}
