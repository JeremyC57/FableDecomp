// std::_Push_heap(std::pair<long,CIntelligentPointer<CThing> >* first, int hole, int top, std::pair<long,CIntelligentPointer<CThing> > val, CKeyPairCompareLess<long,CIntelligentPointer<CThing> > pred) -- percolate a keyed intelligent thing pointer up a max-heap, then destroy the by-value pointer
// Retail: Fable.exe @ 0x006A2E20, 144 bytes incl. int3 padding (/O2). Called from the landed
// _Adjust_heap @ 0x006A3300 (same instantiation, same model). Callees: CBaseIntelligentPointer::
// GetPItem 0x00A01B50, SetPItem 0x00A01B90, ~CBaseIntelligentPointer 0x00A01C10.
// Shape: STLport `__push_heap` (catalog `_Push_heap`) (`hole > top` test, rotated loop) over a 12-byte element:
// long key +0, CIntelligentPointer<CThing> +4 (vptr +4, item +8). The implicit pair operator= is the
// key move then CIntelligentPointer::operator= = `SetPItem(other.GetPItem())`; the key test is
// SIGNED (`jge`). The pointer's compiler-generated destructor stores no vtable and just calls the
// base destructor on `val.second` at the end. /Gr: first=ecx, hole=edx; `ret 14h` = top + 12-byte
// pair + the empty comparator.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006a2e20 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__push_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::__push_heap(Entry*, int, int, Entry, Compare);
