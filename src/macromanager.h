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
	MACRO_REPEAT
};

struct MacroEntry {
	KeyboardCode key;
	EMacroMode mode;
	unsigned int intervalMs;
	bool useAltTab;
	bool active;

	MacroEntry()
		: mode(MACRO_HOLD)
		, intervalMs(50)
		, useAltTab(false)
		, active(false)
	{
	}

	MacroEntry(const KeyboardCode& k, EMacroMode m, unsigned int ms = 50, bool altTab = false)
		: key(k)
		, mode(m)
		, intervalMs(ms)
		, useAltTab(altTab)
		, active(false)
	{
	}
};

class CMacroManager : public CConfigBase {
public:
	CMacroManager();
	~CMacroManager();

	size_t GetCount() const { return m_macros.size(); }
	const MacroEntry& GetMacro(size_t index) const { return m_macros[index]; }
	const std::vector<MacroEntry>& GetMacros() const { return m_macros; }

	void AddMacro(const MacroEntry& entry);
	void RemoveMacro(size_t index);

	void SetMacroKey(size_t index, const KeyboardCode& key);
	void SetMacroMode(size_t index, EMacroMode mode);
	void SetMacroInterval(size_t index, unsigned int intervalMs);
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

	std::vector<MacroEntry> m_macros;
	std::vector<wxTimer*> m_timers;
	bool m_expanded;
};

#endif // MACROMANAGER_H
