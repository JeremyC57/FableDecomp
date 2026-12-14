// Leaf: ?Take@?$PKCFrallocStatic@VCSoundEvent@@@@UAEPAVCSoundEvent@@XZ
// Descriptive: libpk event allocator, from the ring in the event array constructor and the PKCFrallocStatic.h diagnostics.
// Flags: /O2 /Oy /W3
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
