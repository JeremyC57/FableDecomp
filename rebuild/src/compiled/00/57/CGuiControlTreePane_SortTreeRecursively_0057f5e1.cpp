// Leaf: ?clear@?$_List_base@PBVCThingAICreature@@V?$allocator@PBVCThingAICreature@@@std@@@std@@QAEXXZ
// Name fix (PB1, kit PB1_TOKRESP_1): self respelt by token rename from the shared stand-in ?Clear@List@@QAEXXZ to
//   ?clear_0057f5e1@CThingList@@QAEXXZ, the spelling the landed caller 0x0057AE53 already binds here (descriptive, one source: caller
//   binding; no PDB, map or header name). Rename-only: the object is bit-identical apart from the symbol name.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
class CThingAICreature;
#pragma optimize("s", on)
template void std::_List_base<const CThingAICreature*, std::allocator<const CThingAICreature*> >::clear();
