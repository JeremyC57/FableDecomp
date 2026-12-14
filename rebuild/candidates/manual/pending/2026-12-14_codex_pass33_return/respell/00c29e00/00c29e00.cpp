// Leaf: ?SetPositionParameters@CSoundEventGroup@@UAEXPAUCSoundEventManager@@MM@Z
// Flags: /O2 /Oy /W3
// Descriptive: Table 012B40A4 slot 6 follows the matching member dispatch in CSoundEventGroup.h.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void CSoundEventGroup::SetPositionParameters(CSoundEventManager* manager,float first,float second)
{
    for (CSoundEvent* item=First; item; ) {
        CSoundEvent* next=item->Next;
        item->SetPositionParameters(manager, first, second);
        item=next;
    }
}
