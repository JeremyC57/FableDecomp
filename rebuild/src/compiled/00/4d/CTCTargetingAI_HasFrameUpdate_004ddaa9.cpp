// CTCTargetingAI::HasFrameUpdate() const -- returns true
// Leaf: ?HasFrameUpdate@CTCTargetingAI@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DDAA9, 3 bytes `mov al,1 ; ret`, thiscall; no direct callers.
// Identity: slot 8 of CTCTargetingAI's vtable 0x012411FC (CTCBase slot 8 HasFrameUpdate); FableWin.pdb names the same slot of the class's
// vtable ?HasFrameUpdate@CTCTargetingAI@@UBE_NXZ (neighbours 4/4; Ego_r.pdb's slot holds a folded `mov al,1 ; ret` body), and both PDBs'
// CTCTargetingAI method lists carry it (engine/CTCTargetingAI.h _ATTACK branch). Packed after BulletTimeFrameUpdate 0x004DDAA4 in the
// size-optimised targeting TU.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"
bool CTCTargetingAI::HasFrameUpdate() const
{
    return true;
}
