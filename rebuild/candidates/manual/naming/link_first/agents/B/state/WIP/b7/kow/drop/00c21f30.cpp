// CSoundEventSet::ReturnEvent(CSoundEvent* event) -- give an event back to the fixed event pool at +0x30
// Leaf: ?ReturnEvent@CSoundEventSet@@QAEXPAVCSoundEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21F30, 24 bytes, thiscall `ret 4`. Descriptive (libpk, no PDB): the landed callers' name.
// Callee: PKCFrallocStatic<CSoundEvent>::ReturnAndClear 0x00C22820 (Return through slot 0, then the caller's pointer cleared).
// Shape: the pointer is copied to a local that takes the dead argument slot, and the local's address is passed.
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_RETURNANDCLEAR
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_LIBPK_ACQUIRE_EVENT_PASS33
#define FABLE_RETAIL_STATE_OWNER_PASS33
#include "libpk/CSoundEventSet.h"

void CSoundEventSet::ReturnEvent(CSoundEvent* event)
{
    CSoundEvent* item = event;
    Events.ReturnAndClear(item);
}
