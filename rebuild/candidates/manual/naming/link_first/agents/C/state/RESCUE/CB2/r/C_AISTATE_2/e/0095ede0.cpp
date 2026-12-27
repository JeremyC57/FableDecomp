// CAIStateGroup_OpinionReactionRoot::GetDebugText() const -- the name of the current reaction, for the debug display
// Leaf: ?GetDebugText@CAIStateGroup_OpinionReactionRoot@@UBEPBVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0095EDE0, 14 bytes. Slot 6 of class table 0x0128C984 (RTTI .?AVCAIStateGroup_OpinionReactionRoot@@).
// Name: Ego_r.pdb, FableWin.pdb, Ego_d.pdb. Data: Behaviours 0x013BB748 (79 entries of 40 bytes; Fable.exe reads the member Name, +0x20, at 0x013BB768).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_WIFEUPDATE
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_OPINIONREACTIONROOT_ISRUNNABLE_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_OPINIONREACTIONROOT_VIRTUALS
#include "fable_string.h"
#include "engine/COpinionReactionBehaviour.h"
#include "engine/EOpinionReactionType.h"
#include "engine/CAIStateGroup_OpinionReactionRoot.h"

const CCharString* CAIStateGroup_OpinionReactionRoot::GetDebugText() const
{
    return &Behaviours[CurrentReactionType].Name;
}
