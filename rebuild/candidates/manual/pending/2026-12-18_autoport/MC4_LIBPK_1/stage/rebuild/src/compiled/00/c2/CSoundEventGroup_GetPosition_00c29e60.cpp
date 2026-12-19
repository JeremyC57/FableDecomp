// CSoundEventGroup::GetPosition(...) -- the group's playback position is its first member's (tail call through First, member slot 9)
// Leaf: ?GetPosition@CSoundEventGroup@@UAEMPAUCSoundEventManager@@PAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C29E60, 8 bytes, thiscall; slot 9 of the CSoundEventGroup table 0x012B40A4 (cell 0x012B40C8).
// Identity (descriptive; libpk has no PDB or RTTI): the group table mirrors the CSoundEvent member table slot for slot (libpk/CSoundEventGroup.h,
//   whose slot names and the group's Index +4 / First +8 and the member's Next +0x34 are the landed spellings); the body calls member slot 9
//   (+0x24). Landed siblings: EventStop 0x00C29D00, SetUserGain 0x00C29D30, SetUserPitch 0x00C29D60, EventRelease 0x00C29D90, GetPositionFlag 0x00C29DC0.
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

float CSoundEventGroup::GetPosition(CSoundEventManager* manager, long* remaining)
{
    return First->GetPosition(manager, remaining);
}
