// CSymbolMap::AddSymbolDirty(const CCharString& name, long val) -- record the name (when duplicate checking is on) and append the symbol under the "NULL" group to the unsorted map
// Leaf: ?AddSymbolDirty@CSymbolMap@@QAEXABVCCharString@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009E5420, 182 bytes, `ret 8`.
// Identity: Ego_r.pdb `?AddSymbolDirty@CSymbolMap@@QAEXABVCCharString@@J@Z` (the two-string overload is 0x009E54E0).
// Callees: std::set<CCharString>::insert @ 0x004AC380 (pair<iterator,bool> result dropped), CCharString copy ctor
//   @ 0x0099EC30, std::vector<pair<CCharString,CSymbolInfo> >::push_back @ 0x009E7AB0, ~CCharString @ 0x0099EAE0;
//   global GNullName (was g_CCharString_013caa30) ("NULL", built by the landed dynamic initialiser) is the default group name.
// Layout (Ego_r.pdb CSymbolMap, retail-sized): SLONGMap +0x04 (CVectorMap: 12-byte vector, Compare +0x0c, Dirty +0x0d),
//   NamesUsed +0x14 (12-byte set), CheckForDuplicateSymbols +0x20.
// Shape (the module needs `__forceinline` on Add, the pair ctor and CSymbolInfo's memberwise copy): CVectorMap::Add (landed out of line at 0x009E7C00 for another caller) is inlined: the pair temporary is built from
//   the key and the CSymbolInfo temporary, pushed, destroyed, then Dirty is set before the info temporary dies; the
//   insert result lives in the `if` scope and shares the info temporary's frame slot.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_CVECTORMAP_ADD
#define FABLE_RETAIL_CVECTORMAP_ADD_FORCEINLINE   // Add is expanded here (home 0x009E7C00)
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSYMBOLMAP_NAMESUSED
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_CSYMBOLMAP_SYMBOLINFO_CTOR
#include "engine/CSymbolMap.h"

extern CCharString GNullName;         // 0x013CAA30 ("NULL")

void CSymbolMap::AddSymbolDirty(const CCharString& name, long val)
{
    if (CheckForDuplicateSymbols)
        NamesUsed.insert(name);
    SLONGMap.Add(name, CSymbolInfo(GNullName, name, val));
}