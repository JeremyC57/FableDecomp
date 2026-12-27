// CTCTargetingPlayer::GetTargetedPos(C3DVector& pos, float time) const -- in first-person targeting the targeted position and its 3D offset, each between the last
//   frame and this one; otherwise the targeting position on a living target. False without one
// Leaf: ?GetTargetedPos@CTCTargetingPlayer@@UBE_NAAVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00802420, 368 bytes, `ret 8`; slot 37 of the class table 0x0124280C. Name: Ego_r.pdb and FableWin.pdb.
// Calls: the virtual GetPTargetedThing (slot 33), CThing::PeekPlayer 0x004C7A10, CPlayer::IsFirstPersonTargeting 0x004874D0, CTCBase::PeekWorld 0x00686A80,
//   NTargeting::GetTargetingPositionOnThing 0x007EA2F0.
// Shape: (current - old) * time + old through the operators of C3DVector; the offset is added with +=.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKPLAYER
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CTCTARGETINGPLAYER_GETTARGETEDPOS
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PLAYER
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CPlayer.h"
#include "engine/NTargeting.h"

bool CTCTargetingPlayer::GetTargetedPos(C3DVector& pos, float time) const
{
    const CThing* target = GetPTargetedThing();
    if (GetParentThing().PeekPlayer().IsFirstPersonTargeting()) {
        pos = (TargetedPos - OldTargetedPos) * time + OldTargetedPos;
        pos += (TargetedPosOffset3D - OldTargetedPosOffset3D) * time + OldTargetedPosOffset3D;
        return true;
    }
    if (target && !target->IsDead()) {
        pos = NTargeting::GetTargetingPositionOnThing(PeekWorld(), *target, time);
        return true;
    }
    return false;
}
