// std::__unguarded_linear_insert(pair<CCharString, CSymbolMap::CSymbolInfo>* last, pair<CCharString, CSymbolMap::CSymbolInfo> val, CCompareString<CSymbolMap::CSymbolInfo> comp) -- insertion-sort inner step of the symbol map: shift the entries whose name sorts after val's up one place and assign val into the gap
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E66F0, 173 bytes, `ret 14h` (/Gr algorithm TU: last in ecx; the 16-byte
//   value and the empty comparator by value on the stack; the callee destroys the value).
// Identity: callers __unguarded_insertion_sort_aux 0x009E6D10 (landed) and the __linear_insert at 0x009E7034 of the
//   CSymbolMap entry sort: element pair<CCharString, CSymbolMap::CSymbolInfo> (Ego_r.pdb CSymbolInfo = GroupName +0,
//   EntryName +4, Val +8), comparator CCompareString<CSymbolMap::CSymbolInfo> (the manifest's _Push_heap /
//   _Adjust_heap labels of the family name it). The catalog label "insertion_sort_16byte" is descriptive.
// Callees: CCharString::operator<(const CCharString&) const @ 0x009E6530 (landed; the comparator inlined down to it),
//   CCharString::operator= @ 0x0099EFB0 (x3 per assignment), ~CCharString @ 0x0099EAE0 (val's three strings).
// Shape: STLport `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; } *last = val;`
//   with the implicit pair / CSymbolInfo assignments inline (three string assignments, then the Val dword); the loop
//   keeps a second pointer at next's Val (`lea edi,[esi+0Ch]`).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   The CVectorMap<CCharString, T> key order: names compared with the cheap CCharString::operator< (empty functor).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009e66f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@U12@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@std@@YIXPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@U10@V?$CCompareString@VCSymbolInfo@CSymbolMap@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"

typedef std::pair<CCharString, CSymbolMap::CSymbolInfo> Entry;
typedef CCompareString<CSymbolMap::CSymbolInfo> Compare;
template void FABLE_FASTCALL std::__unguarded_linear_insert<Entry*,Entry,Compare>(Entry*,Entry,Compare);
