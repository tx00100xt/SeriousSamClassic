/* Copyright (c) 2002-2012 Croteam Ltd.
This program is free software; you can redistribute it and/or modify
it under the terms of version 2 of the GNU General Public License as published by
the Free Software Foundation. */

// Static symbol table used instead of dlsym() on platforms without a dynamic
// loader (Dreamcast). The table itself is generated at build time by
// tools/dreamcast/gen_static_symbols.py and must stay sorted by name.

#ifndef SE_INCL_STATICSYMBOLS_H
#define SE_INCL_STATICSYMBOLS_H
#ifdef PRAGMA_ONCE
  #pragma once
#endif

struct StaticSymbol {
  const char *ss_strName;
  void *ss_pvAddress;
};

extern const StaticSymbol _aStaticSymbols[];
extern const int _ctStaticSymbols;

#endif
