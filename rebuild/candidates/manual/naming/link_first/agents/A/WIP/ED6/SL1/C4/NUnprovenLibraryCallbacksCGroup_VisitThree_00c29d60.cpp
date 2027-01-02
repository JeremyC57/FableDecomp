// CSoundEventGroup::SetUserPitch(...) -- forwards slot 3 to every event of the group; the next link is read before each call
// Leaf: ?SetUserPitch@CSoundEventGroup@@UAEXPAUCSoundEventManager@@M@Z
// Identity: slot 3 of the group's class table 0x012B40A4 (the constructor 0x00C29F50 stores it, with Index = -1 and First = 0). libpk has no PDB and no RTTI: the
//   name is the one that libpk/CSoundEventGroup.h declares for the slot, as in the landed siblings 0x00C29D30 (SetUserGain) and 0x00C29DD0 (Set3DPosition).
// Shape: the function is called on First, not on the walked event: First is read again for each call.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void CSoundEventGroup::SetUserPitch(CSoundEventManager* manager,float value)
{
    for (CSoundEvent* item=First; item; ) {
        CSoundEvent* next=item->Next;
        First->SetUserPitch(manager, value);
        item=next;
    }
}
