/* Copyright (c) 2002-2012 Croteam Ltd.
This program is free software; you can redistribute it and/or modify
it under the terms of version 2 of the GNU General Public License as published by
the Free Software Foundation. */

// Dreamcast replacement for UnixDynamicLoader.cpp.
//
// Everything (engine, entities, game, shaders) is linked into one executable.
// GetInstance(NULL) means "the executable itself" - symbols are resolved from
// the generated _aStaticSymbols table. Any request for a real external library
// (libvorbisfile, amp11lib, IFeel...) fails cleanly, and the engine already
// treats those as optional features.

#include <string.h>

#include <Engine/Engine.h>
#include <Engine/Base/DynamicLoader.h>
#include <Engine/Base/Dreamcast/StaticSymbols.h>

class CDCDynamicLoader : public CDynamicLoader
{
public:
  CDCDynamicLoader(const char *libname);
  virtual ~CDCDynamicLoader(void);
  virtual void *FindSymbol(const char *sym);
  virtual const char *GetError(void);

protected:
  void SetError(const char *strFormat, const char *strArg);
  BOOL dl_bSelf;
  CTString *dl_pstrError;
};


CDynamicLoader *CDynamicLoader::GetInstance(const char *libname)
{
  return new CDCDynamicLoader(libname);
}


CTFileName CDynamicLoader::ConvertLibNameToPlatform(const char *libname)
{
  // nothing is loaded from disk, keep the name as-is for log messages
  return CTFileName(CTString(libname));
}


CDCDynamicLoader::CDCDynamicLoader(const char *libname)
  : dl_bSelf(libname == NULL), dl_pstrError(NULL)
{
  if (!dl_bSelf) {
    SetError("Dynamic libraries are not supported on Dreamcast (%s)", libname);
  }
}


CDCDynamicLoader::~CDCDynamicLoader(void)
{
  delete dl_pstrError;
}


void CDCDynamicLoader::SetError(const char *strFormat, const char *strArg)
{
  delete dl_pstrError;
  dl_pstrError = new CTString(0, strFormat, strArg);
  CPrintF("CDCDynamicLoader: %s\n", (const char *) *dl_pstrError);
}


void *CDCDynamicLoader::FindSymbol(const char *sym)
{
  if (!dl_bSelf || sym == NULL) {
    return NULL;
  }

  // binary search - the generator emits the table sorted by name
  INDEX iLo = 0;
  INDEX iHi = _ctStaticSymbols - 1;
  while (iLo <= iHi) {
    const INDEX iMid = (iLo + iHi) / 2;
    const int iCmp = strcmp(sym, _aStaticSymbols[iMid].ss_strName);
    if (iCmp == 0) {
      delete dl_pstrError;
      dl_pstrError = NULL;
      return _aStaticSymbols[iMid].ss_pvAddress;
    }
    if (iCmp < 0) {
      iHi = iMid - 1;
    } else {
      iLo = iMid + 1;
    }
  }

  SetError("Symbol not found in static table: %s", sym);
  return NULL;
}


const char *CDCDynamicLoader::GetError(void)
{
  return (dl_pstrError != NULL) ? (const char *) *dl_pstrError : NULL;
}
