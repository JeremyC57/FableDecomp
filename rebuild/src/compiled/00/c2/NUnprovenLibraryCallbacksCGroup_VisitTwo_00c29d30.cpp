// NUnprovenLibraryCallbacks::CGroup::SetUserGain(...) -- Dispatch the callback while preserving the saved next link.
// Identity: descriptive. Own table012b40a4 slots1..4, actual constructor00c29f50 sets index4=-1 and First8=null; Add00c29ec0 stores member.Group48 and Next52. These original libpk names are not covered by PDB; existing catalog CSteeringGroup/CSteeringAgent are descriptive and collide with unrelated proven engine CSteeringAgent. Isolated descriptive namespace avoids claiming that identity. Arguments are opaque native-width ABI words projected as pointers. Retail deliberately reloads First for each callback while traversal advances through saved Next; this behavior is retained, including head changes during callbacks.
// Layout: group vptr0, Index4, First8; member vptr0, unproven44-byte field range4..47, Group48, Next52. No engine header fits this library identity; unused virtual slot0 is only an ABI projection.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00c29d30 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?SetUserGain@CSoundEventGroup@@UAEXPAUCSoundEventManager@@M@Z
// Flags: /O2 /Oy /W3
// Descriptive: Table 012B40A4 slot 2 follows the matching member dispatch in CSoundEventGroup.h.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

void CSoundEventGroup::SetUserGain(CSoundEventManager* manager,float gain)
{
    for (CSoundEvent* item=First; item; ) {
        CSoundEvent* next=item->Next;
        First->SetUserGain(manager, gain);
        item=next;
    }
}
