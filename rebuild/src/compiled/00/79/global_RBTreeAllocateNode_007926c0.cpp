// std::list<CThingObject*, std::allocator<CThingObject*> >::list(const std::allocator<CThingObject*>&) -- STLport list constructor:
// _M_node = 0, then the sentinel from malloc(12) linked to itself.
// Leaf: ??0?$list@PAVCThingObject@@V?$allocator@PAVCThingObject@@@std@@@std@@QAE@ABV?$allocator@PAVCThingObject@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007926C0, 32 bytes, thiscall, `ret 4`, /O2 (`mov dword ptr [esi],0` / `add esp,4`; the /Os
//   form is 0x005931DA's `and [esi],0` / `pop ecx`).
// Name: STLport 4.6 list(const allocator&) spelling (library-descriptive), as the landed 0x005931DA / 0x009C7730 instances;
//   reloc_bindings binds it here (witness 0x0078FD60 CTCDivineWrath::FrameUpdate). Account B's name fix acctB_b12b. Respelt from the
//   made-up free ?RBTree_AllocateNode@@YIPAPAXPAPAXPAX1@Z onto stlport/fable_containers.h.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
class CThingObject;
template std::list<CThingObject*>::list(const std::allocator<CThingObject*>&);
