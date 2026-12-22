// CSoundEventSet::AllocateGroup() -- the next free event group of the pool, 0 when none is free
// Leaf: ?AllocateGroup@CSoundEventSet@@QAEPAVCSoundEventGroup@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21F20, 11 bytes.
// Identity: the pool at set +0x318, its slot 1 (Take); called by CSoundEventManager::PlaySoundList 0x00C131C0 on the manager's set (+0x2C).
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#include "libpk/CSoundEventSet.h"

CSoundEventGroup* CSoundEventSet::AllocateGroup()
{
    return Groups.Take();
}
