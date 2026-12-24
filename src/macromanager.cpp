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
{
}

CMacroManager::~CMacroManager()
{
	ReleaseAll();
	for (size_t i = 0; i < m_timers.size(); ++i) {
		delete m_timers[i];
	}
	m_timers.clear();
}

void CMacroManager::StopAndDeleteTimer(size_t index)
{
	if (index < m_timers.size() && m_timers[index]) {
		m_timers[index]->Stop();
		delete m_timers[index];
		m_timers[index] = NULL;
	}
}

void CMacroManager::AddMacro(const MacroEntry& entry)
{
	MacroEntry e = entry;
	e.active = false;
	if (e.intervalMs < 10) e.intervalMs = 10;
	if (e.intervalMs > 5000) e.intervalMs = 5000;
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

void CMacroManager::SetMacroKey(size_t index, const KeyboardCode& key)
{
	if (index >= m_macros.size()) return;
	ReleaseMacro(index);
	m_macros[index].key = key;
}

void CMacroManager::SetMacroMode(size_t index, EMacroMode mode)
{
	if (index >= m_macros.size()) return;
	ReleaseMacro(index);
	if (mode < MACRO_TAP || mode > MACRO_REPEAT)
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

void CMacroManager::SetMacroAltTab(size_t index, bool useAltTab)
{
	if (index >= m_macros.size()) return;
	m_macros[index].useAltTab = useAltTab;
}

void CMacroManager::TriggerMacro(size_t index)
{
	if (index >= m_macros.size()) return;
	MacroEntry& entry = m_macros[index];
	if (!entry.key.is_valud()) return;

	switch (entry.mode) {
	case MACRO_TAP:
		if (entry.useAltTab)
			KeyboardCode::SendAltTab();
		entry.key.SendKey();
		entry.active = false;
		break;

	case MACRO_HOLD:
		if (!entry.active) {
			if (entry.useAltTab)
				KeyboardCode::SendAltTab();
			entry.key.SendKeyDown();
			entry.active = true;
		}
		else {
			entry.key.SendKeyUp();
			entry.active = false;
		}
		break;

	case MACRO_REPEAT:
		if (!entry.active) {
			if (entry.useAltTab)
				KeyboardCode::SendAltTab();
			entry.active = true;
			entry.key.SendKeyDown();
			if (!m_timers[index])
				m_timers[index] = new MacroRepeatTimer(this, index);
			m_timers[index]->Start((int)entry.intervalMs);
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
	if (entry.active && entry.mode == MACRO_REPEAT && entry.key.is_valud()) {
		entry.key.SendKeyDown();
	}
}

void CMacroManager::ReleaseMacro(size_t index)
{
	if (index >= m_macros.size()) return;
	MacroEntry& entry = m_macros[index];
	if (index < m_timers.size() && m_timers[index]) {
		m_timers[index]->Stop();
	}
	if (entry.active) {
		entry.key.SendKeyUp();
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
		pConfObj->Write(prefix + _T("key"), (long)m_macros[i].key.get_native());
		pConfObj->Write(prefix + _T("mode"), (long)m_macros[i].mode);
		pConfObj->Write(prefix + _T("intervalMs"), (long)m_macros[i].intervalMs);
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
		long modeVal = (long)MACRO_HOLD;
		long intervalVal = 50;
		bool altTab = false;

		pConfObj->Read(prefix + _T("key"), &keyVal, 0);
		pConfObj->Read(prefix + _T("mode"), &modeVal, (long)MACRO_HOLD);
		pConfObj->Read(prefix + _T("intervalMs"), &intervalVal, 50);
		pConfObj->Read(prefix + _T("altTab"), &altTab, false);

		if (modeVal < (long)MACRO_TAP || modeVal > (long)MACRO_REPEAT)
			modeVal = (long)MACRO_HOLD;
		if (intervalVal < 10) intervalVal = 10;
		if (intervalVal > 5000) intervalVal = 5000;

		AddMacro(MacroEntry(KeyboardCode((int)keyVal), (EMacroMode)modeVal, (unsigned int)intervalVal, altTab));
	}

	pConfObj->SetPath(_T(".."));
}
