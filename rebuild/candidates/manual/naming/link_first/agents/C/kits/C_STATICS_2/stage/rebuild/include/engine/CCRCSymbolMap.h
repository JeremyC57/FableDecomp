#pragma once
#ifdef FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
class CCRCSymbolMap {
public:
    bool FindSymbol(const CCharString&, long&) const;
};
#endif

#if defined(FABLE_RETAIL_CRCSYMBOLMAP_ADDSYMBOL_PASS32) && !defined(FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29)
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CVectorMap.h"
#include "stlport/fable_map.h"
class CCharString;
class CCRCSymbolMap : public CBaseClassNonCopyable {
public:
#ifdef FABLE_RETAIL_CCRCSYMBOLMAP_CTOR
    // Opt-in (kit C_STATICS_2, rows 0x0121A630 0x01228DD0): ??0CCRCSymbolMap@@QAE@XZ and ??1CCRCSymbolMap@@UAE@XZ (Ego_r.pdb, FableWin.pdb, Ego_d.pdb), out of line.
    CCRCSymbolMap();                                                       // 0x00A38500
    virtual ~CCRCSymbolMap();                                              // 0x004D1D50
#endif
    void AddSymbolDirty(const CCharString&, long);
protected:
    CVectorMap<unsigned long, long> SLONGMap;
    std::set<unsigned long> NamesUsed;
    bool CheckForDuplicateSymbols;
};
FABLE_STATIC_ASSERT_AT(33, sizeof(CCRCSymbolMap) == 0x24);
#endif
