// Leaf: ?QueryAudible@CSoundEventGroup@@UAE_NPAUCSoundEventManager@@@Z
// Flags: /O2 /Oy /W3
// Descriptive: Table 012B40A4 slot 11 follows the matching member dispatch in CSoundEventGroup.h.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

bool CSoundEventGroup::QueryAudible(CSoundEventManager* manager)
{
    bool audible=false;
    for (CSoundEvent* item=First; item && !audible; ) {
        CSoundEvent* next=item->Next;
        audible=item->QueryAudible(manager);
        item=next;
    }
    return audible;
}
