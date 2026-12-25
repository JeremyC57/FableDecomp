// CSoundEventSet::ReturnEvent(CSoundEvent* event) -- give a sound event back to its pool
// Leaf: ?ReturnEvent@CSoundEventSet@@QAEXPAUCSoundEvent@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the names of the pool, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Naming (NE3, 2026-12-22): was AddLearnedExpression(CTCInventoryAbilities*, void*, long), a propagated catalog label; the landed caller 0x00C21620 binds this name.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21F30, 24 bytes (`ret 4`).
// Identity: the pool at set +0x30 holds the events (constructor 0x00C239B0). Its siblings are 0x00C22040 for the playbacks (+0x1F8) and 0x00C222B0 for the groups (+0x318).
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTSET_EVENTPOOL
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#include "libpk/CSoundEventSet.h"

void CSoundEventSet::ReturnEvent(CSoundEvent* event)
{
    CSoundEvent* object = event;
    Events.Free(object);
}
