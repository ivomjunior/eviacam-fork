/////////////////////////////////////////////////////////////////////////////
// Name:        macroicon.h
// Purpose:     Crisp 48x48 key-symbol bitmap renderer for Click Bar macros
// Copyright:   (C) 2026 eViacam fork contributors
//
//  This program is free software: you can redistribute it and/or modify
//  it under the terms of the GNU General Public License as published by
//  the Free Software Foundation, either version 3 of the License, or
//  (at your option) any later version.
/////////////////////////////////////////////////////////////////////////////
#ifndef MACROICON_H
#define MACROICON_H

#include <wx/bitmap.h>
#include "macromanager.h"

wxBitmap CreateExpandCollapseBitmap(bool expanded, bool isVertical);
wxBitmap CreateMacroBitmap(const KeyboardCode& key, EMacroMode mode, bool active, bool enabled);

#endif // MACROICON_H
