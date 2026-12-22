// CSoundEventSet::ReturnGroup(CSoundEventGroup* group) -- give an event group back to its pool
// Leaf: ?ReturnGroup@CSoundEventSet@@QAEXPAVCSoundEventGroup@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C222B0, 27 bytes (`ret 4`).
// Identity: the pool at set +0x318 holds the groups; 0x00C21F20 takes one from it; called by 0x00C29EE0 on the manager's set (+0x2C) when the last event has left the group.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#include "libpk/CSoundEventSet.h"

void CSoundEventSet::ReturnGroup(CSoundEventGroup* group)
{
    CSoundEventGroup* object = group;
    Groups.Free(object);
}
