/////////////////////////////////////////////////////////////////////////////
// Name:        macromanager.cpp
// Purpose:     Native configurable keyboard macro manager
// Copyright:   (C) 2026 eViacam fork contributors
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
/////////////////////////////////////////////////////////////////////////////
#include "macromanager.h"
#include <wx/timer.h>

class MacroRepeatTimer : public wxTimer {
public:
	MacroRepeatTimer(CMacroManager* manager, size_t index)
		: m_manager(manager)
		, m_index(index)
	{
	}

	void SetIndex(size_t index) { m_index = index; }

	virtual void Notify() {
		if (m_manager)
			m_manager->OnRepeatTimer(m_index);
	}

private:
	CMacroManager* m_manager;
	size_t m_index;
};

CMacroManager::CMacroManager()
	: m_expanded(false)
	, m_pStateListener(NULL)
{
}

CMacroManager::~CMacroManager()
{
	m_pStateListener = NULL;
	ReleaseAll();
	for (size_t i = 0; i < m_timers.size(); ++i) {
		delete m_timers[i];
	}
	m_timers.clear();
}

void CMacroManager::SetStateListener(IMacroStateListener* listener)
{
	m_pStateListener = listener;
}

void CMacroManager::NotifyStateChanged()
{
	if (m_pStateListener) {
		m_pStateListener->OnMacroStateChanged();
	}
}

void CMacroManager::StopAndDeleteTimer(size_t index)
{
	if (index < m_timers.size() && m_timers[index]) {
		m_timers[index]->Stop();
		delete m_timers[index];
		m_timers[index] = NULL;
	}
}

void CMacroManager::SendComboDown(MacroEntry& entry)
{
	unsigned int n = entry.keyCount;
	if (n > MacroEntry::MAX_KEYS) n = MacroEntry::MAX_KEYS;
	for (unsigned int i = 0; i < n; ++i) {
		if (entry.keys[i].is_valud()) {
			entry.keys[i].SendKeyDown();
		}
	}
}

void CMacroManager::SendComboUp(MacroEntry& entry)
{
	unsigned int n = entry.keyCount;
	if (n > MacroEntry::MAX_KEYS) n = MacroEntry::MAX_KEYS;
	for (int i = (int)n - 1; i >= 0; --i) {
		if (entry.keys[i].is_valud()) {
			entry.keys[i].SendKeyUp();
		}
	}
}

void CMacroManager::SendComboTap(MacroEntry& entry)
{
	SendComboDown(entry);
	SendComboUp(entry);
}

void CMacroManager::AddMacro(const MacroEntry& entry)
{
	MacroEntry e = entry;
	e.active = false;
	e.remainingRepeats = 0;
	if (e.keyCount < 1) e.keyCount = 1;
	if (e.keyCount > MacroEntry::MAX_KEYS) e.keyCount = MacroEntry::MAX_KEYS;
	if (e.intervalMs < 10) e.intervalMs = 10;
	if (e.intervalMs > 5000) e.intervalMs = 5000;
	if (e.repeatCount < 1) e.repeatCount = 1;
	if (e.repeatCount > 999) e.repeatCount = 999;
	m_macros.push_back(e);
	m_timers.push_back(NULL);
}

void CMacroManager::RemoveMacro(size_t index)
{
	if (index >= m_macros.size()) return;
	ReleaseMacro(index);
	StopAndDeleteTimer(index);
	m_macros.erase(m_macros.begin() + index);
	m_timers.erase(m_timers.begin() + index);
	for (size_t i = index; i < m_timers.size(); ++i) {
		if (m_timers[i]) {
			static_cast<MacroRepeatTimer*>(m_timers[i])->SetIndex(i);
		}
	}
}

void CMacroManager::SetMacroKeyCount(size_t index, unsigned int keyCount)
{
	if (index >= m_macros.size()) return;
	ReleaseMacro(index);
	if (keyCount < 1) keyCount = 1;
	if (keyCount > MacroEntry::MAX_KEYS) keyCount = MacroEntry::MAX_KEYS;
	MacroEntry& entry = m_macros[index];
	entry.keyCount = keyCount;
	if (keyCount >= 2 && !entry.keys[1].is_valud()) {
		entry.keys[1] = KeyboardCode::FromWXK(WXK_ALT);
	}
	if (keyCount >= 3 && !entry.keys[2].is_valud()) {
		entry.keys[2] = KeyboardCode::FromWXK(WXK_DELETE);
	}
}

void CMacroManager::SetMacroKey(size_t index, unsigned int slot, const KeyboardCode& key)
{
	if (index >= m_macros.size() || slot >= MacroEntry::MAX_KEYS) return;
	ReleaseMacro(index);
	m_macros[index].keys[slot] = key;
}

void CMacroManager::SetMacroKey(size_t index, const KeyboardCode& key)
{
	SetMacroKey(index, 0, key);
}

void CMacroManager::SetMacroMode(size_t index, EMacroMode mode)
{
	if (index >= m_macros.size()) return;
	ReleaseMacro(index);
	if (mode < MACRO_TAP || mode > MACRO_BURST)
		mode = MACRO_HOLD;
	m_macros[index].mode = mode;
}

void CMacroManager::SetMacroInterval(size_t index, unsigned int intervalMs)
{
	if (index >= m_macros.size()) return;
	if (intervalMs < 10) intervalMs = 10;
	if (intervalMs > 5000) intervalMs = 5000;
	m_macros[index].intervalMs = intervalMs;
	if (m_macros[index].active && m_macros[index].mode == MACRO_REPEAT && m_timers[index]) {
		m_timers[index]->Stop();
		m_timers[index]->Start((int)intervalMs);
	}
}

void CMacroManager::SetMacroRepeatCount(size_t index, unsigned int repeatCount)
{
	if (index >= m_macros.size()) return;
	if (repeatCount < 1) repeatCount = 1;
	if (repeatCount > 999) repeatCount = 999;
	m_macros[index].repeatCount = repeatCount;
}

void CMacroManager::SetMacroAltTab(size_t index, bool useAltTab)
{
	if (index >= m_macros.size()) return;
	m_macros[index].useAltTab = useAltTab;
}

void CMacroManager::TriggerMacro(size_t index)
{
	if (index >= m_macros.size()) return;
	MacroEntry& entry = m_macros[index];
	if (!entry.HasValidKey()) return;

	unsigned int n = entry.keyCount;
	if (n < 1) n = 1;
	if (n > MacroEntry::MAX_KEYS) n = MacroEntry::MAX_KEYS;

	switch (entry.mode) {
	case MACRO_TAP:
		if (entry.useAltTab)
			KeyboardCode::SendAltTab();
		SendComboTap(entry);
		entry.active = false;
		break;

	case MACRO_HOLD:
		if (!entry.active) {
			if (entry.useAltTab)
				KeyboardCode::SendAltTab();
			SendComboDown(entry);
			entry.active = true;
		}
		else {
			SendComboUp(entry);
			entry.active = false;
		}
		break;

	case MACRO_REPEAT:
		if (!entry.active) {
			if (entry.useAltTab)
				KeyboardCode::SendAltTab();
			entry.active = true;
			if (n == 1) {
				entry.keys[0].SendKeyDown();
			}
			else {
				for (unsigned int i = 0; i < n - 1; ++i) {
					if (entry.keys[i].is_valud())
						entry.keys[i].SendKeyDown();
				}
				if (entry.keys[n - 1].is_valud())
					entry.keys[n - 1].SendKey();
			}
			if (!m_timers[index])
				m_timers[index] = new MacroRepeatTimer(this, index);
			m_timers[index]->Start((int)entry.intervalMs);
		}
		else {
			ReleaseMacro(index);
		}
		break;

	case MACRO_BURST:
		if (!entry.active) {
			if (entry.useAltTab)
				KeyboardCode::SendAltTab();
			SendComboTap(entry);
			if (entry.repeatCount <= 1) {
				entry.active = false;
				entry.remainingRepeats = 0;
			}
			else {
				entry.active = true;
				entry.remainingRepeats = entry.repeatCount - 1;
				if (!m_timers[index])
					m_timers[index] = new MacroRepeatTimer(this, index);
				m_timers[index]->Start((int)MACRO_BURST_INTERVAL_MS);
			}
		}
		else {
			ReleaseMacro(index);
		}
		break;
	}
}

void CMacroManager::OnRepeatTimer(size_t index)
{
	if (index >= m_macros.size()) return;
	MacroEntry& entry = m_macros[index];
	if (!entry.active || !entry.HasValidKey()) return;

	unsigned int n = entry.keyCount;
	if (n < 1) n = 1;
	if (n > MacroEntry::MAX_KEYS) n = MacroEntry::MAX_KEYS;

	if (entry.mode == MACRO_REPEAT) {
		if (n == 1) {
			entry.keys[0].SendKeyDown();
		}
		else if (entry.keys[n - 1].is_valud()) {
			entry.keys[n - 1].SendKey();
		}
	}
	else if (entry.mode == MACRO_BURST) {
		if (entry.remainingRepeats > 0) {
			SendComboTap(entry);
			--entry.remainingRepeats;
		}
		if (entry.remainingRepeats == 0) {
			if (index < m_timers.size() && m_timers[index]) {
				m_timers[index]->Stop();
			}
			entry.active = false;
			NotifyStateChanged();
		}
	}
}

void CMacroManager::ReleaseMacro(size_t index)
{
	if (index >= m_macros.size()) return;
	MacroEntry& entry = m_macros[index];
	if (index < m_timers.size() && m_timers[index]) {
		m_timers[index]->Stop();
	}
	entry.remainingRepeats = 0;
	if (entry.active) {
		unsigned int n = entry.keyCount;
		if (n < 1) n = 1;
		if (n > MacroEntry::MAX_KEYS) n = MacroEntry::MAX_KEYS;

		if (entry.mode == MACRO_HOLD) {
			SendComboUp(entry);
		}
		else if (entry.mode == MACRO_REPEAT) {
			if (n == 1) {
				entry.keys[0].SendKeyUp();
			}
			else {
				for (int i = (int)n - 2; i >= 0; --i) {
					if (entry.keys[i].is_valud())
						entry.keys[i].SendKeyUp();
				}
			}
		}
		entry.active = false;
	}
}

void CMacroManager::ReleaseAll()
{
	for (size_t i = 0; i < m_macros.size(); ++i) {
		ReleaseMacro(i);
	}
}

void CMacroManager::InitDefaults()
{
	ReleaseAll();
	for (size_t i = 0; i < m_timers.size(); ++i) {
		delete m_timers[i];
	}
	m_timers.clear();
	m_macros.clear();
	m_expanded = false;

	// Pre-populate with the user's 6 AutoHotkey macros
	AddMacro(MacroEntry(KeyboardCode::FromWXK(WXK_SHIFT),   MACRO_HOLD,   50, false));
	AddMacro(MacroEntry(KeyboardCode::FromWXK(WXK_CONTROL), MACRO_HOLD,   50, false));
	AddMacro(MacroEntry(KeyboardCode::FromWXK(WXK_ALT),     MACRO_HOLD,   50, false));
	AddMacro(MacroEntry(KeyboardCode::FromWXK(WXK_SPACE),   MACRO_REPEAT, 50, false));
	AddMacro(MacroEntry(KeyboardCode::FromChar('F'),        MACRO_REPEAT, 50, false));
	AddMacro(MacroEntry(KeyboardCode::FromWXK(WXK_TAB),     MACRO_REPEAT, 50, false));
}

void CMacroManager::WriteProfileData(wxConfigBase* pConfObj)
{
	pConfObj->DeleteGroup(_T("macros"));
	pConfObj->SetPath(_T("macros"));

	pConfObj->Write(_T("expanded"), m_expanded);
	pConfObj->Write(_T("count"), (long)m_macros.size());

	for (size_t i = 0; i < m_macros.size(); ++i) {
		wxString prefix = wxString::Format(_T("item%lu_"), (unsigned long)i);
		pConfObj->Write(prefix + _T("key"), (long)m_macros[i].keys[0].get_native());
		pConfObj->Write(prefix + _T("keyCount"), (long)m_macros[i].keyCount);
		pConfObj->Write(prefix + _T("key2"), (long)m_macros[i].keys[1].get_native());
		pConfObj->Write(prefix + _T("key3"), (long)m_macros[i].keys[2].get_native());
		pConfObj->Write(prefix + _T("mode"), (long)m_macros[i].mode);
		pConfObj->Write(prefix + _T("intervalMs"), (long)m_macros[i].intervalMs);
		pConfObj->Write(prefix + _T("repeatCount"), (long)m_macros[i].repeatCount);
		pConfObj->Write(prefix + _T("altTab"), m_macros[i].useAltTab);
	}

	pConfObj->SetPath(_T(".."));
}

void CMacroManager::ReadProfileData(wxConfigBase* pConfObj)
{
	if (!pConfObj->HasGroup(_T("macros")))
		return;

	pConfObj->SetPath(_T("macros"));

	long count = -1;
	if (!pConfObj->Read(_T("count"), &count) || count < 0) {
		pConfObj->SetPath(_T(".."));
		return;
	}

	ReleaseAll();
	for (size_t i = 0; i < m_timers.size(); ++i) {
		delete m_timers[i];
	}
	m_timers.clear();
	m_macros.clear();

	pConfObj->Read(_T("expanded"), &m_expanded, false);

	for (long i = 0; i < count; ++i) {
		wxString prefix = wxString::Format(_T("item%ld_"), i);
		long keyVal = 0;
		long keyCountVal = 1;
		long key2Val = 0;
		long key3Val = 0;
		long modeVal = (long)MACRO_HOLD;
		long intervalVal = 50;
		long repeatCountVal = 3;
		bool altTab = false;

		pConfObj->Read(prefix + _T("key"), &keyVal, 0);
		pConfObj->Read(prefix + _T("keyCount"), &keyCountVal, 1);
		pConfObj->Read(prefix + _T("key2"), &key2Val, 0);
		pConfObj->Read(prefix + _T("key3"), &key3Val, 0);
		pConfObj->Read(prefix + _T("mode"), &modeVal, (long)MACRO_HOLD);
		pConfObj->Read(prefix + _T("intervalMs"), &intervalVal, 50);
		pConfObj->Read(prefix + _T("repeatCount"), &repeatCountVal, 3);
		pConfObj->Read(prefix + _T("altTab"), &altTab, false);

		if (keyCountVal < 1) keyCountVal = 1;
		if (keyCountVal > (long)MacroEntry::MAX_KEYS) keyCountVal = (long)MacroEntry::MAX_KEYS;
		if (modeVal < (long)MACRO_TAP || modeVal > (long)MACRO_BURST)
			modeVal = (long)MACRO_HOLD;
		if (intervalVal < 10) intervalVal = 10;
		if (intervalVal > 5000) intervalVal = 5000;
		if (repeatCountVal < 1) repeatCountVal = 1;
		if (repeatCountVal > 999) repeatCountVal = 999;

		MacroEntry entry;
		entry.keys[0] = KeyboardCode((int)keyVal);
		entry.keys[1] = KeyboardCode((int)key2Val);
		entry.keys[2] = KeyboardCode((int)key3Val);
		entry.keyCount = (unsigned int)keyCountVal;
		entry.mode = (EMacroMode)modeVal;
		entry.intervalMs = (unsigned int)intervalVal;
		entry.repeatCount = (unsigned int)repeatCountVal;
		entry.useAltTab = altTab;
		AddMacro(entry);
	}

	pConfObj->SetPath(_T(".."));
}
