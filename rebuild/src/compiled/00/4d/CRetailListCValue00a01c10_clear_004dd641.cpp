// std::_List_base<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::clear() -- destroy every element, free its node, link the sentinel to itself
// Leaf: ?clear@?$_List_base@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD641, 49 bytes, thiscall; size TU
// Identity: called only by ~_List_base 0x004DFB47; the element destructor is ~CBaseIntelligentPointer 0x00A01C10 on the first member of the pair.
// Shape: the STLport _List_base::clear of the shared header, visible but kept out of line, explicitly instantiated in a size TU.
// B_SH_SORT_SKELMORPH (2026-12-22): was a made-up CRetailList class. Bytes unchanged.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
class CThing;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template void std::_List_base<std::pair<CIntelligentPointer<CThing>, long>, std::allocator<std::pair<CIntelligentPointer<CThing>, long> > >::clear();
