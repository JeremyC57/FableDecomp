// PKCFrallocStatic<CSoundEvent>::Take() -- takes a sound event off the ring of the pool (the read index comes from 0x00C23C00)
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   member fn @ 0xc23c00 (__fastcall, returns long index)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c23be0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Take@?$PKCFrallocStatic@UCSoundEvent@@@@UAEPAUCSoundEvent@@XZ
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the names of the pool, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Descriptive: libpk event allocator, from the ring in the event array constructor and the PKCFrallocStatic.h diagnostics.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

template<class T> T* PKCFrallocStatic<T>::Take()
{
    if (!AvailableCount)
        return 0;
    T* event = FreeList[GetReadIndex()];
    --AvailableCount;
    return event;
}
template CSoundEvent* PKCFrallocStatic<CSoundEvent>::Take();
