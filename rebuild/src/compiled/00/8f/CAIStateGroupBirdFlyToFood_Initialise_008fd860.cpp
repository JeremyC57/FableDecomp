#pragma optimize("s",on)
// CAIStateGroup_BirdFlyToFood::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&)
// Leaf: ?Initialise@CAIStateGroup_BirdFlyToFood@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FD860, oracle length 13 bytes.
// Retail bytes:  push ebp ; mov ebp,esp ; and dword ptr [ecx+30h],0 ; pop ebp ; jmp CAIStateGroupBase::Initialise
// Resets FrameLastFoundFood (+0x30) and tail-calls the base Initialise @ 0x008FCEC0 with all five arguments left in place. The frame pointer around a
// one-instruction body is the /Os build of this function (as HEAD).
// Respell (agent BEH60, 2026-12-07): was ?Initialise@CAIStateGroup_BirdFlyToFood_Retail@@QAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z (made-up
//   stand-in class over a padded CAIStateGroupBase_Retail, long priority) calling ?Initialise@CAIStateGroupBase_Retail@@QAE...JJ...@Z; the PDB spelling (Ego_r +
//   FableWin) at retail vftable 0x0128961C slot 1. The class has no engine header: it is declared here as the landed siblings 0x00913F30 / 0x00913F00 declare
//   it (CAIStateGroup_FlyingThingBase, engine header, over the polymorphic CAIStateGroupBase with _MEMBERS; Ego_r.pdb members FoodPos +0x24,
//   FrameLastFoundFood +0x30, sizeof 0x34). The base call binds the landed self of 0x008FCEC0.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
#include "engine/C3DVector.h"
class CAIStateGroup_BirdFlyToFood : public CAIStateGroup_FlyingThingBase {
public:
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority,
                            const CCharString& name);   // slot 1 0x008FD860 (Ego_r.pdb + FableWin.pdb, public virtual)
    C3DVector     FoodPos;                              // +0x24 (Ego_r.pdb)
    unsigned long FrameLastFoundFood;                   // +0x30 (Ego_r.pdb)
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_BirdFlyToFood) == 0x34);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_BirdFlyToFood, FrameLastFoundFood) == 0x30);
void CAIStateGroup_BirdFlyToFood::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority, const CCharString& name)
{
    FrameLastFoundFood = 0;
    CAIStateGroupBase::Initialise(brain, creature, priority, scriptPriority, name);
}
