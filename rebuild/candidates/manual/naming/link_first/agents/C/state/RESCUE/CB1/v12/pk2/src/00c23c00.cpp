// PKCFrallocStatic<CSoundEvent>::GetReadIndex() const -- the place in the ring of the next free sound event
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c23c00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetReadIndex@?$PKCFrallocStatic@UCSoundEvent@@@@QBEJXZ
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the names of the pool, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

// Descriptive: the oldest ring entry is the write index minus the outstanding free count.
template<class T> long PKCFrallocStatic<T>::GetReadIndex() const
{
    long index = static_cast<long>(WriteIndex - AvailableCount);
    if (index < 0)
        index += m_count;
    return index;
}
template long PKCFrallocStatic<CSoundEvent>::GetReadIndex() const;
