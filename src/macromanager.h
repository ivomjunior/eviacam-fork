/////////////////////////////////////////////////////////////////////////////
// Name:        macromanager.h
// Purpose:     Native configurable keyboard macro manager
// Copyright:   (C) 2026 eViacam fork contributors
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
/////////////////////////////////////////////////////////////////////////////
#ifndef MACROMANAGER_H
#define MACROMANAGER_H

#include "configbase.h"
#include "keyboardcode.h"
#include <vector>

class wxTimer;

enum EMacroMode {
	MACRO_TAP = 0,
	MACRO_HOLD,
	MACRO_REPEAT,
	MACRO_BURST
};

static const unsigned int MACRO_BURST_INTERVAL_MS = 50;

class IMacroStateListener {
public:
	virtual ~IMacroStateListener() {}
	virtual void OnMacroStateChanged() = 0;
};

struct MacroEntry {
	static const unsigned int MAX_KEYS = 3;

	KeyboardCode keys[MAX_KEYS];
	unsigned int keyCount;
	EMacroMode mode;
	unsigned int intervalMs;
	unsigned int repeatCount;
	bool useAltTab;
	bool active;
	unsigned int remainingRepeats;

	MacroEntry()
		: keyCount(1)
		, mode(MACRO_HOLD)
		, intervalMs(50)
		, repeatCount(3)
		, useAltTab(false)
		, active(false)
		, remainingRepeats(0)
	{
	}

	MacroEntry(const KeyboardCode& k, EMacroMode m, unsigned int ms = 50, bool altTab = false, unsigned int count = 3)
		: keyCount(1)
		, mode(m)
		, intervalMs(ms)
		, repeatCount(count)
		, useAltTab(altTab)
		, active(false)
		, remainingRepeats(0)
	{
		keys[0] = k;
	}

	bool HasValidKey() const {
		unsigned int n = keyCount;
		if (n > MAX_KEYS) n = MAX_KEYS;
		for (unsigned int i = 0; i < n; ++i) {
			if (keys[i].is_valud()) return true;
		}
		return false;
	}

	wxString GetDisplayName() const {
		wxString result;
		unsigned int n = keyCount;
		if (n < 1) n = 1;
		if (n > MAX_KEYS) n = MAX_KEYS;
		for (unsigned int i = 0; i < n; ++i) {
			if (i > 0) result += _T("+");
			wxString name = keys[i].GetName();
			if (name.IsEmpty()) name = _T("?");
			result += name;
		}
		return result;
	}

	wxString GetShortComboLabel() const {
		wxString result;
		unsigned int n = keyCount;
		if (n < 1) n = 1;
		if (n > MAX_KEYS) n = MAX_KEYS;
		for (unsigned int i = 0; i < n; ++i) {
			if (i > 0) result += _T("+");
			wxString lbl = keys[i].GetShortLabel();
			if (lbl.IsEmpty()) lbl = _T("?");
			result += lbl;
		}
		return result;
	}
};

class CMacroManager : public CConfigBase {
public:
	CMacroManager();
	~CMacroManager();

	void SetStateListener(IMacroStateListener* listener);

	size_t GetCount() const { return m_macros.size(); }
	const MacroEntry& GetMacro(size_t index) const { return m_macros[index]; }
	const std::vector<MacroEntry>& GetMacros() const { return m_macros; }

	void AddMacro(const MacroEntry& entry);
	void RemoveMacro(size_t index);

	void SetMacroKeyCount(size_t index, unsigned int keyCount);
	void SetMacroKey(size_t index, unsigned int slot, const KeyboardCode& key);
	void SetMacroKey(size_t index, const KeyboardCode& key);
	void SetMacroMode(size_t index, EMacroMode mode);
	void SetMacroInterval(size_t index, unsigned int intervalMs);
	void SetMacroRepeatCount(size_t index, unsigned int repeatCount);
	void SetMacroAltTab(size_t index, bool useAltTab);

	bool GetExpanded() const { return m_expanded; }
	void SetExpanded(bool expanded) { m_expanded = expanded; }

	void TriggerMacro(size_t index);
	void ReleaseMacro(size_t index);
	void ReleaseAll();

	// CConfigBase
	virtual void InitDefaults();
	virtual void ReadProfileData(wxConfigBase* pConfObj);
	virtual void WriteProfileData(wxConfigBase* pConfObj);

	// Internal timer callback
	void OnRepeatTimer(size_t index);

private:
	void StopAndDeleteTimer(size_t index);
	void SendComboDown(MacroEntry& entry);
	void SendComboUp(MacroEntry& entry);
	void SendComboTap(MacroEntry& entry);
	void NotifyStateChanged();

	std::vector<MacroEntry> m_macros;
	std::vector<wxTimer*> m_timers;
	bool m_expanded;
	IMacroStateListener* m_pStateListener;
};

#endif // MACROMANAGER_H
