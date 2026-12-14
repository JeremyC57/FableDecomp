// std::__linear_insert(SNamedRecord* first, SNamedRecord* last, SNamedRecord value, SNameLess comp) -- SGI insertion-sort step over string-keyed 0x38-byte records: if `value` sorts before the first element, shift [first, last) up one slot and put it first, otherwise sink it from `last` with __unguarded_linear_insert
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A70FF0, 140 bytes (`ret 3Ch`: the 0x38-byte value and the comparator on the stack;
//   first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's "CEnvironmentSpellEffectInterface::SetRadialBlurParams" is propagated and wrong.
// Callees: CCharString::operator< @ 0x009E6530 (manifest "FastCompare"), __copy_backward(first, last, result,
//   random_access_iterator_tag, Distance*) @ 0x00A6E840 (manifest "_Copy_backward<C3DGeneratorObject*>" is propagated; its
//   0x92492493 / sar 5 divide is the 56-byte stride), CCharString::operator= @ 0x0099EFB0, CCharString::CCharString(const
//   CCharString&) @ 0x0099EC30, __unguarded_linear_insert(last, value, comp) @ 0x00A6F070 (manifest
//   "std_fill_StringDummyObjectPair_Radial"), CCharString::~CCharString @ 0x0099EAE0 (the by-value parameter, destroyed by
//   the callee on both paths).
// Element: STLport pair<CCharString, SRecordData> (0x38 bytes, the 52-byte second a POD copied with `rep movsd`); the
//   comparator is an empty functor ordering the names.
// Shape: the landed 0x0081BDA0 template with a class key: the copy_backward front end is inlined (its empty iterator tag a
//   const-ref temporary homed in the dead comparator slot, a null Distance*); the record's implicit assignment is the
//   string operator= plus a block copy; on the other branch the comparator is pushed and STLport's explicit pair copy
//   constructor rebuilds the record in the argument area.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a70ff0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__linear_insert@PAU?$pair@VCCharString@@VC3DDummyObject@@@std@@U12@V?$CCompareString@VC3DDummyObject@@@@@std@@YIXPAU?$pair@VCCharString@@VC3DDummyObject@@@0@0U10@V?$CCompareString@VC3DDummyObject@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_LAYERED_NAVIGATION_LINES_PASS32
#define FABLE_RETAIL_STRING_PAIR_ORDER_PASS33
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "fable_string.h"
#include "engine/CSymbolMap.h"
#include "engine/C3DDummyObject.h"

typedef std::pair<CCharString, C3DDummyObject> Entry;
typedef CCompareString<C3DDummyObject> Compare;
template void FABLE_FASTCALL std::__linear_insert<Entry*,Entry,Compare>(Entry*,Entry*,Entry,Compare);
