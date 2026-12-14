// std::__unguarded_linear_insert(pair<CCharString,C3DDummyObject>* last, pair<CCharString,C3DDummyObject> val, CCompareString<C3DDummyObject> comp) -- insertion-sort inner step over the dummy-object map entries: shift entries whose name sorts after val's up one slot, then drop val in
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A6F070, 116 bytes (+12 int3), /Gr `__fastcall` (last in ecx; the
//   56-byte value and the 4-byte comparator by value on the stack, `ret 3Ch`).
// Callees: CCharString::operator<(const CCharString&) const 0x009E6530 (the CCompareString "less"),
//   CCharString::operator=(const CCharString&) 0x0099EFB0, CCharString::~CCharString 0x0099EAE0 (the by-value val).
// Identity: the manifest's "std_fill_StringDummyObjectPair_Radial" is descriptive. 56-byte pair<CCharString,
//   C3DDummyObject> entries of CPhysicsMesh::DummyObjects ordered by CCompareString (operator<), as the
//   __copy_backward 0x00A6E840 / __uninitialized_copy 0x00A6EE30 of this TU.
// Shape: STLport `next = last; --next; while (comp(val, *next)) { *last = *next; last = next; --next; } *last = val;`
//   -- the comparator inlined to `val.first.operator<(next->first)`; each assignment is the pair's implicit
//   operator= (string operator=, then C3DDummyObject's 13-dword `rep movsd` from a strength-reduced src+4 pointer in
//   ebp); the callee destroys its by-value val before `ret 3Ch`.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a6f070 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@U12@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@U10@V?$CCompareString@VC3DDummyObject@@@@@Z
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
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void FABLE_FASTCALL std::__unguarded_linear_insert<Entry*,Entry,Compare>(Entry*,Entry,Compare);
