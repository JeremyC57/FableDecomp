// std::__insertion_sort(SNamedRecord* first, SNamedRecord* last, SNameLess comp) -- STLport insertion sort over 0x38-byte pair<CCharString, C3DDummyObject-sized POD> records: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A71810, 97 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callees: 0x00A70FF0 __linear_insert(first, last, value, comp) (landed as global_linearinsert_00a70ff0; manifest
// "CEnvironmentSpellEffectInterface::SetRadialBlurParams" is propagated), 0x0099EC30 CCharString::CCharString(const
// CCharString&).
// Label: catalogued as `_Insertion_sort1<pair<CCharString,C3DDummyObject>*, CCompareString<C3DDummyObject> >`
// (Dinkumware name); the code is STLport's `__insertion_sort`. Element model shared with the landed callee.
// Shape: STLport's explicit pair copy constructor builds the by-value `*i` in the argument area (`sub esp,38h ; mov
// esi,esp`): the string copy constructor, then the 52-byte POD second as a 13-dword `rep movsd` from a second
// induction pointer (`lea ebp,[ebx+4]`); with ebp taken the comparator is re-read from its slot every pass.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a71810 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__insertion_sort@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@0V?$CCompareString@VC3DDummyObject@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void FABLE_FASTCALL std::__insertion_sort<Entry*,Compare>(Entry*,Entry*,Compare);
