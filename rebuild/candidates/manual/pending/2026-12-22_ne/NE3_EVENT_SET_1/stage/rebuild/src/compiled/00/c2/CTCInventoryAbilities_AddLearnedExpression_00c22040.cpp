// CSoundEventSet::ReturnPlayback(CCodaPlayback* playback) -- give a physical playback back to its pool
// Leaf: ?ReturnPlayback@CSoundEventSet@@QAEXPAUCCodaPlayback@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22040, 27 bytes (`ret 4`).
// Identity: the pool at set +0x1F8 holds the CCodaPlayback objects (constructor 0x00C23E00); called by 0x00C27A60 on the manager's set (+0x2C) after it has released the playback. The sibling 0x00C21F30 gives an event back to the pool at +0x30.
// Name: descriptive (libpk has no PDB and no RTTI); the pool class is the library header that its messages name, "libpk\PKCFrallocStatic.h".
#define FABLE_RETAIL_LISTENER_SPACE_SOURCE_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_FREE
#include "libpk/CSoundEventSet.h"

void CSoundEventSet::ReturnPlayback(CCodaPlayback* playback)
{
    CCodaPlayback* object = playback;
    Playbacks.Free(object);
}
