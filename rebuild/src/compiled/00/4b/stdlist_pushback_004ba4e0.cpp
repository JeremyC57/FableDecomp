// std::list::push_back(const CIntelligentPointer<CThing>& __x) -- (list<CIntelligentPointer<CThing> >) append a copy of the pointer
// Retail: Fable.exe (TLC, VC7.1) @ 0x004BA4E0, 73 bytes, thiscall, `ret 4`.
// Identity (proven): the inline node copy stores vtable 0x01238C6C, RTTI .?AV?$CIntelligentPointer@VCThing@@@@ (the element); callers include CQuestManager::ActivateQuestCard 0x004B4AA0 / ActivateFeatCard 0x004B1590 and CTCVillage::AddTorchToVillage 0x006592E2 / AddThingToVillage 0x0065B854 (Ego_r.pdb list<CIntelligentPointer<CThing> > members such as CTCVillage::VillageTorches).
// Callees: malloc 0x00BFEA0E (the node allocator), CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Shape (family M085, representative 0x004BA4E0): STLport `push_back(x) { insert(end(), x); }` with insert and _M_create_node
//   inline: allocate(1), `_Construct(&__p->_M_data, __x)` (placement null test), then next = end, prev = end->prev,
//   prev->next = tmp, end->prev = tmp; the iterator's user copy constructor (as the landed list push_back 0x004BA420)
//   fixes the sentinel's register, and the intelligent pointer's copy goes through its typed
//   GetPItem/SetPItem wrappers (the landed back_insert_iterator 0x006C1E70 model); speed TU.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004ba4e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?push_back@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

template void std::list<CIntelligentPointer<CThing> >::push_back(const CIntelligentPointer<CThing>&);
