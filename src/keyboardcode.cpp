/////////////////////////////////////////////////////////////////////////////
// Name:        keyboardcode.cpp
// Purpose:  
// Author:      Cesar Mauri Loba (cesar at crea-si dot com)
// Modified by: 
// Created:     28/09/2010
// Copyright:   (C) 2008 Cesar Mauri Loba - CREA Software Systems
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
#include "keyboardcode.h"

#include <wx/utils.h>
#include <wx/stdpaths.h>
#include <wx/defs.h>

#if defined(WIN32)
	#define _WIN32_WINNT 0x0500
	#include <windows.h>
#else
	#include <X11/Xlib.h>
	#include <X11/extensions/XTest.h>
	#define XK_MISCELLANY
	#define XK_LATIN1
	#define XK_XKB_KEYS
	#include <X11/keysymdef.h>
	#include <X11/XKBlib.h>
#endif

#include "simplelog.h"


#if defined(WIN32)
static bool IsExtendedVirtualKey(int vk) {
	switch (vk) {
	case VK_UP:
	case VK_DOWN:
	case VK_LEFT:
	case VK_RIGHT:
	case VK_INSERT:
	case VK_DELETE:
	case VK_HOME:
	case VK_END:
	case VK_PRIOR:
	case VK_NEXT:
	case VK_RCONTROL:
	case VK_RMENU:
	case VK_DIVIDE:
		return true;
	default:
		return false;
	}
}
#endif

wxString KeyboardCode::GetName() const {
	#if defined(__WXGTK__)
		const char* s = XKeysymToString((KeySym) m_nativeKeyCode);
		return s ? wxString(s, wxConvLocal) : wxString();
	#else
		if (m_nativeKeyCode == 0) return wxString();
		UINT scanCode = ::MapVirtualKeyW(m_nativeKeyCode, MAPVK_VK_TO_VSC);
		LONG lParam = (LONG)(scanCode << 16);
		if (IsExtendedVirtualKey(m_nativeKeyCode))
			lParam |= (1L << 24);
		char buffer[100] = { 0 };
		::GetKeyNameTextA (lParam, buffer, sizeof(buffer));
		buffer[sizeof(buffer)-1]= 0;
		wxString name(buffer, wxConvLocal);
		if (name.IsEmpty()) {
			switch (m_nativeKeyCode) {
			case VK_SHIFT: case VK_LSHIFT: case VK_RSHIFT: return _T("Shift");
			case VK_CONTROL: case VK_LCONTROL: case VK_RCONTROL: return _T("Ctrl");
			case VK_MENU: case VK_LMENU: case VK_RMENU: return _T("Alt");
			case VK_SPACE: return _T("Space");
			case VK_TAB: return _T("Tab");
			case VK_RETURN: return _T("Enter");
			case VK_BACK: return _T("Backspace");
			case VK_ESCAPE: return _T("Esc");
			case VK_DELETE: return _T("Delete");
			case VK_UP: return _T("Up");
			case VK_DOWN: return _T("Down");
			case VK_LEFT: return _T("Left");
			case VK_RIGHT: return _T("Right");
			default: return wxString::Format(_T("VK_%d"), m_nativeKeyCode);
			}
		}
		return name;
	#endif
}

KeyboardCode::EKeySymbol KeyboardCode::GetSymbolType() const {
	#if defined(__WXGTK__)
		switch (m_nativeKeyCode) {
		case XK_Shift_L:
		case XK_Shift_R:
			return SYM_SHIFT;
		case XK_Tab:
		case XK_ISO_Left_Tab:
		case XK_KP_Tab:
			return SYM_TAB;
		case XK_space:
		case XK_KP_Space:
			return SYM_SPACE;
		case XK_Return:
		case XK_KP_Enter:
			return SYM_ENTER;
		case XK_BackSpace:
			return SYM_BACKSPACE;
		case XK_Up:
		case XK_KP_Up:
			return SYM_UP;
		case XK_Down:
		case XK_KP_Down:
			return SYM_DOWN;
		case XK_Left:
		case XK_KP_Left:
			return SYM_LEFT;
		case XK_Right:
		case XK_KP_Right:
			return SYM_RIGHT;
		default:
			return SYM_TEXT;
		}
	#else
		switch (m_nativeKeyCode) {
		case VK_SHIFT:
		case VK_LSHIFT:
		case VK_RSHIFT:
			return SYM_SHIFT;
		case VK_TAB:
			return SYM_TAB;
		case VK_SPACE:
			return SYM_SPACE;
		case VK_RETURN:
			return SYM_ENTER;
		case VK_BACK:
			return SYM_BACKSPACE;
		case VK_UP:
			return SYM_UP;
		case VK_DOWN:
			return SYM_DOWN;
		case VK_LEFT:
			return SYM_LEFT;
		case VK_RIGHT:
			return SYM_RIGHT;
		default:
			return SYM_TEXT;
		}
	#endif
}

wxString KeyboardCode::GetShortLabel() const {
	#if defined(__WXGTK__)
		switch (m_nativeKeyCode) {
		case XK_Shift_L: case XK_Shift_R: return _T("SHIFT");
		case XK_Control_L: case XK_Control_R: return _T("CTRL");
		case XK_Alt_L: case XK_Alt_R: return _T("ALT");
		case XK_Tab: case XK_ISO_Left_Tab: case XK_KP_Tab: return _T("TAB");
		case XK_space: case XK_KP_Space: return _T("_");
		case XK_Escape: return _T("ESC");
		case XK_Delete: case XK_KP_Delete: return _T("DEL");
		case XK_Return: case XK_KP_Enter: return _T("ENT");
		case XK_BackSpace: return _T("BSP");
		default: break;
		}
	#else
		switch (m_nativeKeyCode) {
		case VK_SHIFT: case VK_LSHIFT: case VK_RSHIFT: return _T("SHIFT");
		case VK_CONTROL: case VK_LCONTROL: case VK_RCONTROL: return _T("CTRL");
		case VK_MENU: case VK_LMENU: case VK_RMENU: return _T("ALT");
		case VK_TAB: return _T("TAB");
		case VK_SPACE: return _T("_");
		case VK_ESCAPE: return _T("ESC");
		case VK_DELETE: return _T("DEL");
		case VK_RETURN: return _T("ENT");
		case VK_BACK: return _T("BSP");
		default: break;
		}
	#endif
	wxString name = GetName().Upper();
	if (name.Length() > 5)
		name = name.Left(5);
	return name;
}

void KeyboardCode::SendKeyDown() {
	if (m_nativeKeyCode == 0) return;
	#if defined(__WXGTK__)
		Display* d = (Display*) wxGetDisplay();
		if (!d) return;
		KeyCode k = XKeysymToKeycode(d, (KeySym) m_nativeKeyCode);
		if (k != 0) {
			XTestFakeKeyEvent(d, k, true, 0);
			XFlush(d);
		}
	#else
		UINT scanCode = ::MapVirtualKey(m_nativeKeyCode, MAPVK_VK_TO_VSC);
		INPUT ip;
		memset(&ip, 0, sizeof(ip));
		ip.type = INPUT_KEYBOARD;
		ip.ki.wVk = (WORD) m_nativeKeyCode;
		ip.ki.wScan = (WORD) scanCode;
		if (IsExtendedVirtualKey(m_nativeKeyCode))
			ip.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
		SendInput(1, &ip, sizeof(ip));
	#endif
}

void KeyboardCode::SendKeyUp() {
	if (m_nativeKeyCode == 0) return;
	#if defined(__WXGTK__)
		Display* d = (Display*) wxGetDisplay();
		if (!d) return;
		KeyCode k = XKeysymToKeycode(d, (KeySym) m_nativeKeyCode);
		if (k != 0) {
			XTestFakeKeyEvent(d, k, false, 0);
			XFlush(d);
		}
	#else
		UINT scanCode = ::MapVirtualKey(m_nativeKeyCode, MAPVK_VK_TO_VSC);
		INPUT ip;
		memset(&ip, 0, sizeof(ip));
		ip.type = INPUT_KEYBOARD;
		ip.ki.wVk = (WORD) m_nativeKeyCode;
		ip.ki.wScan = (WORD) scanCode;
		ip.ki.dwFlags = KEYEVENTF_KEYUP;
		if (IsExtendedVirtualKey(m_nativeKeyCode))
			ip.ki.dwFlags |= KEYEVENTF_EXTENDEDKEY;
		SendInput(1, &ip, sizeof(ip));
	#endif
}

void KeyboardCode::SendKey() {
	SendKeyDown();
	SendKeyUp();
}

void KeyboardCode::SendAltTab() {
	#if defined(__WXGTK__)
		KeyboardCode altKey(XK_Alt_L);
		KeyboardCode tabKey(XK_Tab);
	#else
		KeyboardCode altKey(VK_MENU);
		KeyboardCode tabKey(VK_TAB);
	#endif
	altKey.SendKeyDown();
	tabKey.SendKeyDown();
	tabKey.SendKeyUp();
	altKey.SendKeyUp();
}

KeyboardCode KeyboardCode::ReadKeyCode() {
	#if defined(__WXGTK__)
		char keys_return[32];

		XQueryKeymap(((Display *) wxGetDisplay()), keys_return);
	
		// Given the keyboard state bitmap, return the scan code
		// of the key is pressed down
		// BUG: when multiple keys are pressed simultaneously
		// the scan code is undefined
		unsigned int kc = 0;
		for(int i=0; i<32; i++) {
			unsigned char keys = (unsigned char) keys_return[i];
			if (keys > 0) {
				switch (keys) {
					case 1:   kc = 0; break;
					case 2:   kc = 1; break;
					case 4:   kc = 2; break;
					case 8:   kc = 3; break;
					case 16:  kc = 4; break;
					case 32:  kc = 5; break;
					case 64:  kc = 6; break;
					case 128: kc = 7; break;
				}
				kc += 8 * i;
			}
		}
		return FromScanCode (kc);
	#else
		// NOT implemented for Windows. This method is used to poll
		// the keyboard to implement hotkeys. On Windows RegisterHotKey is used
		assert(0);
		return KeyboardCode();
	#endif
}

KeyboardCode KeyboardCode::FromChar (char c) {
#if defined(__WXGTK__)
		// Try to translate the one char string to a valid KeySym. If no
		// suitable conversion is available, XStringToKeysym returns
		// NoSymbol which equals to 0.
		char str[2]= { c, '\0'};
		KeySym ks = XStringToKeysym(str);
		return KeyboardCode (static_cast<int>(ks));
#else
		// VkKeyScan translates a character to the corresponding virtual-key
		// code and shift state for the current keyboard. If the function
		// succeeds, the low-order byte of the return value contains the
		// virtual-key code and the high-order byte contains the shift state
		short vkey = VkKeyScanA(c);

		// Clean shift state
		return KeyboardCode(vkey & 0xFF);
#endif
}


// Given an scan code returns the corresponding CKeyboardCode object
KeyboardCode KeyboardCode::FromScanCode (int scanCode) {
	#if defined(__WXGTK__)
		KeySym ks= XkbKeycodeToKeysym(
				static_cast<Display *>(wxGetDisplay()),
				static_cast<KeyCode>(scanCode), 0, 0);
		return KeyboardCode(static_cast<int>(ks));
	#else
		UINT vKCode= ::MapVirtualKey(scanCode, MAPVK_VSC_TO_VK_EX);
		assert (vKCode< 0xFFFF);
		return KeyboardCode(vKCode);
	#endif
}

// Given an wxKeyCode code returns the corresponding CKeyboardCode object
KeyboardCode KeyboardCode::FromWXK (wxKeyCode kc) {

	// Handle special keys whose wxKeyCode values fall inside 0..255 before FromChar()
	#if defined(__WXGTK__)
		switch (kc) {
			case WXK_BACK: return KeyboardCode(XK_BackSpace);
			case WXK_TAB: return KeyboardCode(XK_Tab);
			case WXK_RETURN: return KeyboardCode(XK_Return);
			case WXK_ESCAPE: return KeyboardCode(XK_Escape);
			case WXK_SPACE: return KeyboardCode(XK_space);
			case WXK_DELETE: return KeyboardCode(XK_Delete);
			default: break;
		}
	#else
		switch (kc) {
			case WXK_BACK: return KeyboardCode(VK_BACK);
			case WXK_TAB: return KeyboardCode(VK_TAB);
			case WXK_RETURN: return KeyboardCode(VK_RETURN);
			case WXK_ESCAPE: return KeyboardCode(VK_ESCAPE);
			case WXK_SPACE: return KeyboardCode(VK_SPACE);
			case WXK_DELETE: return KeyboardCode(VK_DELETE);
			default: break;
		}
	#endif

	// If the value is between 0..255 corresponds to the characters of the
	// current locale, in particular the 32..127 subrange is for the ASCII
	// symbols. Therefore, try to translate as such.
	if (kc>= 0 && kc <= 255) {
		return FromChar(static_cast<char>(kc));
	}

	// Otherwise the translation is platform dependent
	#if defined(__WXGTK__)
		switch (kc) {
			case WXK_BACK: return KeyboardCode(XK_BackSpace);
			case WXK_TAB: return KeyboardCode(XK_Tab);
			case WXK_RETURN: return KeyboardCode(XK_Return);
			case WXK_ESCAPE: return KeyboardCode(XK_Escape);
			case WXK_DELETE: return KeyboardCode(XK_Delete);
			case WXK_CLEAR: return KeyboardCode(XK_Clear);
			case WXK_SHIFT: return KeyboardCode(XK_Shift_L);
			case WXK_ALT: return KeyboardCode(XK_Alt_L);
			case WXK_CONTROL: return KeyboardCode(XK_Control_L);
			case WXK_MENU: return KeyboardCode(XK_Menu);
			case WXK_PAUSE: return KeyboardCode(XK_Pause);
			case WXK_END: return KeyboardCode(XK_End);
			case WXK_HOME: return KeyboardCode(XK_Home);
			case WXK_LEFT: return KeyboardCode(XK_Left);
			case WXK_UP: return KeyboardCode(XK_Up);
			case WXK_RIGHT: return KeyboardCode(XK_Right);
			case WXK_DOWN: return KeyboardCode(XK_Down);
			case WXK_SELECT: return KeyboardCode(XK_Select);
			case WXK_PRINT: return KeyboardCode(XK_Print);
			case WXK_EXECUTE: return KeyboardCode(XK_Execute);
			case WXK_SNAPSHOT: return KeyboardCode(XK_Print);
			case WXK_INSERT: return KeyboardCode(XK_Insert);
			case WXK_HELP: return KeyboardCode(XK_Help);
			case WXK_NUMPAD0: return KeyboardCode(XK_KP_0);
			case WXK_NUMPAD1: return KeyboardCode(XK_KP_1);
			case WXK_NUMPAD2: return KeyboardCode(XK_KP_2);
			case WXK_NUMPAD3: return KeyboardCode(XK_KP_3);
			case WXK_NUMPAD4: return KeyboardCode(XK_KP_4);
			case WXK_NUMPAD5: return KeyboardCode(XK_KP_5);
			case WXK_NUMPAD6: return KeyboardCode(XK_KP_6);
			case WXK_NUMPAD7: return KeyboardCode(XK_KP_7);
			case WXK_NUMPAD8: return KeyboardCode(XK_KP_8);
			case WXK_NUMPAD9: return KeyboardCode(XK_KP_9);
			case WXK_MULTIPLY: return KeyboardCode(XK_KP_Multiply);
			case WXK_ADD: return KeyboardCode(XK_KP_Add);
			case WXK_SEPARATOR: return KeyboardCode(XK_KP_Separator);
			case WXK_SUBTRACT: return KeyboardCode(XK_KP_Subtract);
			case WXK_DECIMAL: return KeyboardCode(XK_KP_Decimal);
			case WXK_DIVIDE: return KeyboardCode(XK_KP_Divide);
			case WXK_F1: return KeyboardCode(XK_F1);
			case WXK_F2: return KeyboardCode(XK_F2);
			case WXK_F3: return KeyboardCode(XK_F3);
			case WXK_F4: return KeyboardCode(XK_F4);
			case WXK_F5: return KeyboardCode(XK_F5);
			case WXK_F6: return KeyboardCode(XK_F6);
			case WXK_F7: return KeyboardCode(XK_F7);
			case WXK_F8: return KeyboardCode(XK_F8);
			case WXK_F9: return KeyboardCode(XK_F9);
			case WXK_F10: return KeyboardCode(XK_F10);
			case WXK_F11: return KeyboardCode(XK_F11);
			case WXK_F12: return KeyboardCode(XK_F12);
			case WXK_F13: return KeyboardCode(XK_F13);
			case WXK_F14: return KeyboardCode(XK_F14);
			case WXK_F15: return KeyboardCode(XK_F15);
			case WXK_F16: return KeyboardCode(XK_F16);
			case WXK_F17: return KeyboardCode(XK_F17);
			case WXK_F18: return KeyboardCode(XK_F18);
			case WXK_F19: return KeyboardCode(XK_F19);
			case WXK_F20: return KeyboardCode(XK_F20);
			case WXK_F21: return KeyboardCode(XK_F21);
			case WXK_F22: return KeyboardCode(XK_F22);
			case WXK_F23: return KeyboardCode(XK_F23);
			case WXK_F24: return KeyboardCode(XK_F24);
			case WXK_NUMLOCK: return KeyboardCode(XK_Num_Lock);
			case WXK_SCROLL: return KeyboardCode(XK_Scroll_Lock);
			case WXK_PAGEUP: return KeyboardCode(XK_Page_Up);
			case WXK_PAGEDOWN: return KeyboardCode(XK_Page_Down);
			case WXK_NUMPAD_SPACE: return KeyboardCode(XK_KP_Space);
			case WXK_NUMPAD_TAB: return KeyboardCode(XK_KP_Tab);
			case WXK_NUMPAD_ENTER: return KeyboardCode(XK_KP_Enter);
			case WXK_NUMPAD_F1: return KeyboardCode(XK_KP_F1);
			case WXK_NUMPAD_F2: return KeyboardCode(XK_KP_F2);
			case WXK_NUMPAD_F3: return KeyboardCode(XK_KP_F3);
			case WXK_NUMPAD_F4: return KeyboardCode(XK_KP_F4);
			case WXK_NUMPAD_HOME: return KeyboardCode(XK_KP_Home);
			case WXK_NUMPAD_LEFT: return KeyboardCode(XK_KP_Left);
			case WXK_NUMPAD_UP: return KeyboardCode(XK_KP_Up);
			case WXK_NUMPAD_RIGHT: return KeyboardCode(XK_KP_Right);
			case WXK_NUMPAD_DOWN: return KeyboardCode(XK_KP_Down);
			case WXK_NUMPAD_PAGEUP: return KeyboardCode(XK_KP_Page_Up);
			case WXK_NUMPAD_PAGEDOWN: return KeyboardCode(XK_KP_Page_Down);
			case WXK_NUMPAD_END: return KeyboardCode(XK_KP_End);
			case WXK_NUMPAD_BEGIN: return KeyboardCode(XK_KP_Begin);
			case WXK_NUMPAD_INSERT: return KeyboardCode(XK_KP_Insert);
			case WXK_NUMPAD_DELETE: return KeyboardCode(XK_KP_Delete);
			case WXK_NUMPAD_EQUAL: return KeyboardCode(XK_KP_Equal);
			case WXK_NUMPAD_MULTIPLY: return KeyboardCode(XK_KP_Multiply);
			case WXK_NUMPAD_ADD: return KeyboardCode(XK_KP_Add);
			case WXK_NUMPAD_SEPARATOR: return KeyboardCode(XK_KP_Separator);
			case WXK_NUMPAD_SUBTRACT: return KeyboardCode(XK_KP_Subtract);
			case WXK_NUMPAD_DECIMAL: return KeyboardCode(XK_KP_Decimal);
			case WXK_NUMPAD_DIVIDE: return KeyboardCode(XK_KP_Divide);
			// the following key codes are only generated under Windows currently
			case WXK_WINDOWS_LEFT: return KeyboardCode(XK_Super_L);
			case WXK_WINDOWS_RIGHT: return KeyboardCode(XK_Super_R);
			case WXK_WINDOWS_MENU: return KeyboardCode(XK_Menu);

			default:
				return KeyboardCode(0);
		}

	#else
		switch (kc) {
			case WXK_BACK: return KeyboardCode(VK_BACK);
			case WXK_TAB: return KeyboardCode(VK_TAB);
			case WXK_RETURN: return KeyboardCode(VK_RETURN);
			case WXK_ESCAPE: return KeyboardCode(VK_ESCAPE);
			case WXK_DELETE: return KeyboardCode(VK_DELETE);
			case WXK_CLEAR: return KeyboardCode(VK_CLEAR);
			case WXK_SHIFT: return KeyboardCode(VK_SHIFT);
			case WXK_ALT: return KeyboardCode(VK_MENU);
			case WXK_CONTROL: return KeyboardCode(VK_CONTROL);
			case WXK_MENU: return KeyboardCode(VK_MENU);
			case WXK_PAUSE: return KeyboardCode(VK_PAUSE);
			case WXK_END: return KeyboardCode(VK_END);
			case WXK_HOME: return KeyboardCode(VK_HOME);
			case WXK_LEFT: return KeyboardCode(VK_LEFT);
			case WXK_UP: return KeyboardCode(VK_UP);
			case WXK_RIGHT: return KeyboardCode(VK_RIGHT);
			case WXK_DOWN: return KeyboardCode(VK_DOWN);
			case WXK_SELECT: return KeyboardCode(VK_SELECT);
			case WXK_PRINT: return KeyboardCode(VK_PRINT);
			case WXK_EXECUTE: return KeyboardCode(VK_EXECUTE);
			case WXK_SNAPSHOT: return KeyboardCode(VK_SNAPSHOT);
			case WXK_INSERT: return KeyboardCode(VK_INSERT);
			case WXK_HELP: return KeyboardCode(VK_HELP);
			case WXK_NUMPAD0: return KeyboardCode(VK_NUMPAD0);
			case WXK_NUMPAD1: return KeyboardCode(VK_NUMPAD1);
			case WXK_NUMPAD2: return KeyboardCode(VK_NUMPAD2);
			case WXK_NUMPAD3: return KeyboardCode(VK_NUMPAD3);
			case WXK_NUMPAD4: return KeyboardCode(VK_NUMPAD4);
			case WXK_NUMPAD5: return KeyboardCode(VK_NUMPAD5);
			case WXK_NUMPAD6: return KeyboardCode(VK_NUMPAD6);
			case WXK_NUMPAD7: return KeyboardCode(VK_NUMPAD7);
			case WXK_NUMPAD8: return KeyboardCode(VK_NUMPAD8);
			case WXK_NUMPAD9: return KeyboardCode(VK_NUMPAD9);
			case WXK_MULTIPLY: return KeyboardCode(VK_MULTIPLY);
			case WXK_ADD: return KeyboardCode(VK_ADD);
			case WXK_SEPARATOR: return KeyboardCode(VK_SEPARATOR);
			case WXK_SUBTRACT: return KeyboardCode(VK_SUBTRACT);
			case WXK_DECIMAL: return KeyboardCode(VK_DECIMAL);
			case WXK_DIVIDE: return KeyboardCode(VK_DIVIDE);
			case WXK_F1: return KeyboardCode(VK_F1);
			case WXK_F2: return KeyboardCode(VK_F2);
			case WXK_F3: return KeyboardCode(VK_F3);
			case WXK_F4: return KeyboardCode(VK_F4);
			case WXK_F5: return KeyboardCode(VK_F5);
			case WXK_F6: return KeyboardCode(VK_F6);
			case WXK_F7: return KeyboardCode(VK_F7);
			case WXK_F8: return KeyboardCode(VK_F8);
			case WXK_F9: return KeyboardCode(VK_F9);
			case WXK_F10: return KeyboardCode(VK_F10);
			case WXK_F11: return KeyboardCode(VK_F11);
			case WXK_F12: return KeyboardCode(VK_F12);
			case WXK_F13: return KeyboardCode(VK_F13);
			case WXK_F14: return KeyboardCode(VK_F14);
			case WXK_F15: return KeyboardCode(VK_F15);
			case WXK_F16: return KeyboardCode(VK_F16);
			case WXK_F17: return KeyboardCode(VK_F17);
			case WXK_F18: return KeyboardCode(VK_F18);
			case WXK_F19: return KeyboardCode(VK_F19);
			case WXK_F20: return KeyboardCode(VK_F20);
			case WXK_F21: return KeyboardCode(VK_F21);
			case WXK_F22: return KeyboardCode(VK_F22);
			case WXK_F23: return KeyboardCode(VK_F23);
			case WXK_F24: return KeyboardCode(VK_F24);
			case WXK_NUMLOCK: return KeyboardCode(VK_NUMLOCK);
			case WXK_SCROLL: return KeyboardCode(VK_SCROLL);
			case WXK_PAGEUP: return KeyboardCode(VK_PRIOR);
			case WXK_PAGEDOWN: return KeyboardCode(VK_NEXT);
			case WXK_NUMPAD_SPACE: return KeyboardCode(VK_SPACE);
			case WXK_NUMPAD_TAB: return KeyboardCode(VK_TAB);
			case WXK_NUMPAD_ENTER: return KeyboardCode(VK_RETURN);
			case WXK_NUMPAD_F1: return KeyboardCode(VK_F1);
			case WXK_NUMPAD_F2: return KeyboardCode(VK_F2);
			case WXK_NUMPAD_F3: return KeyboardCode(VK_F3);
			case WXK_NUMPAD_F4: return KeyboardCode(VK_F4);
			case WXK_NUMPAD_HOME: return KeyboardCode(VK_HOME);
			case WXK_NUMPAD_LEFT: return KeyboardCode(VK_LEFT);
			case WXK_NUMPAD_UP: return KeyboardCode(VK_UP);
			case WXK_NUMPAD_RIGHT: return KeyboardCode(VK_RIGHT);
			case WXK_NUMPAD_DOWN: return KeyboardCode(VK_DOWN);
			case WXK_NUMPAD_PAGEUP: return KeyboardCode(VK_PRIOR);
			case WXK_NUMPAD_PAGEDOWN: return KeyboardCode(VK_NEXT);
			case WXK_NUMPAD_END: return KeyboardCode(VK_END);
			case WXK_NUMPAD_BEGIN: return KeyboardCode(VK_NUMPAD5);
			case WXK_NUMPAD_INSERT: return KeyboardCode(VK_INSERT);
			case WXK_NUMPAD_DELETE: return KeyboardCode(VK_DELETE);
			case WXK_NUMPAD_MULTIPLY: return KeyboardCode(VK_MULTIPLY);
			case WXK_NUMPAD_ADD: return KeyboardCode(VK_ADD);
			case WXK_NUMPAD_SEPARATOR: return KeyboardCode(VK_SEPARATOR);
			case WXK_NUMPAD_SUBTRACT: return KeyboardCode(VK_SUBTRACT);
			case WXK_NUMPAD_DECIMAL: return KeyboardCode(VK_DECIMAL);
			case WXK_NUMPAD_DIVIDE: return KeyboardCode(VK_DIVIDE);

			// the following key codes are only generated under Windows currently
			case WXK_WINDOWS_LEFT: return KeyboardCode(VK_LWIN);
			case WXK_WINDOWS_RIGHT: return KeyboardCode(VK_RWIN);
			case WXK_WINDOWS_MENU: return KeyboardCode(VK_APPS);
			case WXK_SPACE: return KeyboardCode(VK_SPACE);
			case WXK_CANCEL: return KeyboardCode(VK_CANCEL);
			case WXK_CAPITAL: return KeyboardCode(VK_CAPITAL);

			default:
				return KeyboardCode(0);
		}
	#endif
}

#if defined(DEBUG)
void KeyboardCode::Dump() const {
	#if !defined(WIN32)
		slog_write (SLOG_PRIO_DEBUG,
			"KeySym: %d, KeyCode: %u Name: %s\n",
			m_nativeKeyCode, XKeysymToKeycode((Display *) wxGetDisplay(),
				m_nativeKeyCode),
			static_cast<const char*>(GetName().mb_str()));
	#endif
}
#endif

