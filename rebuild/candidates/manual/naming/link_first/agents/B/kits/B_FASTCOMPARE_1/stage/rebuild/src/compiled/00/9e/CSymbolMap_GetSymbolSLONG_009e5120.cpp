// CSymbolMap::GetSymbolSLONG(const CCharString& name) const -- find the symbol in the SLONGMap vector map (lower bound, then reject when the key sorts before the found entry) and return its value (CSymbolInfo::Val), or 0 when the name is not mapped
// Leaf: ?GetSymbolSLONG@CSymbolMap@@QBEJABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E5120, length 68 bytes. First landed as CSymbolMap::Lookup.
// Name: Ego_r.pdb runs GetSymbolSLONG (0x00B36AD0, long(const CCharString&) const) / FindSymbol (0x00B36B20, bool(const
// CCharString&, long&) const) / SymbolExists (0x00B36B80, bool(const CCharString&) const); retail runs the same three bodies
// 0x009E5120 (ret 4, value or 0) / 0x009E5170 (ret 8, stores the value through the second argument, al = 1/0) / 0x009E51C0.
// Callees: CVectorMap::LowerBound @ 0x009E6910 (`__fastcall` on the map at +4, the iterator returned in eax),
// CCharString::FastCompare @ 0x009E6530 (`key.FastCompare(entry.first)`, `__fastcall` on the key).
// Shape: the inline map Find reads end() ONCE right after LowerBound (`mov esi,[esi+4]`) and keeps it as the
// default result (`(it == last || key.FastCompare(it->first)) ? last : it`); the caller re-reads end() from the member
// (`cmp esi,[ebx+8]`), then `mov eax,[esi+0Ch]` (pair.second.Val) or the shared `xor eax,eax` tail, `ret 4`.
// Model: PDB CSymbolMap (+4 SLONGMap), CSymbolInfo {GroupName, EntryName, Val}, retail 12-byte vector.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST
#include "fable_string.h"
#include "engine/CSymbolMap.h"
long CSymbolMap::GetSymbolSLONG(const CCharString& name) const
{
    CVectorMap<CCharString, CSymbolInfo, CCompareString<CSymbolInfo> >::const_iterator it = SLONGMap.Find(name);
    if (it != SLONGMap.end())
        return it->second.Val;
    return 0;
}
