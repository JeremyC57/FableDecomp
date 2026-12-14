// std::sort_heap(SThingPointerPair* first, SThingPointerPair* last, CKeyPairCompareLess comp) -- SGI sort_heap over a (long, CIntelligentPointer<CThing>) vector map: pop the root to the back until one element remains
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A38C0, length 140 bytes (+ int3 padding), `ret 4`.
// Identity: the catalog label `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,...>` is propagated over the
// byte-identical skeleton. The callee 0x006A34A0 is the SGI `__pop_heap` of a 12-byte pair (`ret 18h`: result,
// the 12-byte value, the comparator, the Distance*); it forwards to the manifest's
// `_Adjust_heap<pair<long,CIntelligentPointer<CThing>>*,...>` @ 0x006A3300 and destroys its value through
// ~CBaseIntelligentPointer, so the element is pair<long, CIntelligentPointer<CThing>> (stride 12).
// Callees: __pop_heap @ 0x006A34A0; CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::GetPItem
// @ 0x00A01B50, ::SetPItem @ 0x00A01B90. Vtable: CIntelligentPointer 0x01238C6C (rtti-vtables.tsv).
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline; the value copy is built in the argument area by the pair's implicit copy constructor:
// the key dword, then CIntelligentPointer's user copy constructor (base ctor, derived vtable store,
// `SetPItem(other.GetPItem())`). Pointer model as in the landed CThingSoundEmitter sources.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a38c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$sort_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@0V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::sort_heap(Entry*, Entry*, Compare);
