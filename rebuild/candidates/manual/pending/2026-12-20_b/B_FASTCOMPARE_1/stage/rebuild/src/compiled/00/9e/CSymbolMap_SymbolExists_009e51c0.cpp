// CSymbolMap::SymbolExists(const CCharString& name) const -- report whether the name is mapped in the SLONGMap vector map (lower bound, then reject when the key sorts before the found entry)
// Leaf: ?SymbolExists@CSymbolMap@@QBE_NABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E51C0, length 61 bytes. First landed as CSymbolMap::FindSymbol returning long.
// Name: Ego_r.pdb runs GetSymbolSLONG (0x00B36AD0) / FindSymbol (0x00B36B20, bool(const CCharString&, long&) const) /
// SymbolExists (0x00B36B80, ?SymbolExists@CSymbolMap@@QBE_NABVCCharString@@@Z); retail runs 0x009E5120 (ret 4, value) /
// 0x009E5170 (ret 8, stores the value through the second argument) / 0x009E51C0 (ret 4, found flag): this is SymbolExists.
// Callees: CVectorMap::LowerBound @ 0x009E6910, CCharString::FastCompare @ 0x009E6530 (`key.FastCompare(entry.first)`).
// Shape: the same inline map Find as Lookup (0x009E5120: end() read once after LowerBound, kept as the default
// result), then the member end() re-read into ecx and `xor eax,eax ; cmp esi,ecx ; setne al`: VC7.1 emits the xor for the
// plain `return a != b;` bool return too (the `?:` and named-local forms drop it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_SYMBOL_MAP_CONST_COMPARE_PASS33
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_COUNT_FIRST
#include "fable_string.h"
#include "engine/CSymbolMap.h"
bool CSymbolMap::SymbolExists(const CCharString& name) const
{
    return SLONGMap.Find(name) != SLONGMap.end();
}
