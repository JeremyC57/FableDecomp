// CAIStateGroup_MinionFollowThing::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&)
// -- base initialisation, then the follow defaults.
// Leaf: ?Initialise@CAIStateGroup_MinionFollowThing@@MAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00921270, length 66 bytes (+ int3 padding), `ret 14h`.
// Callee: CAIStateGroupBase::Initialise @ 0x008FCEC0 (same five arguments forwarded).
// NF559 (2026-11-30, NF554-1 slot-named row, slot 1 of vftable 0x0128CC24): onto engine/CAIStateGroup_MinionFollowThing.h
//   (FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING, the protected virtual Initialise) over engine/CAIStateGroupBase.h (_MEMBERS: slot 1
//   0x008FCEC0), as the landed siblings 0x009014B0 / 0x00921440. Second check (NF542-2): the Ego_r twin 0x00944100 and the FableWin twin
//   0x02C355A0 call ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z first (`ret 14h`).
//   Was the row-local public non-virtual ?Initialise@CAIStateGroup_MinionFollowThing@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z.
// Members (PDB): FollowDistance +0x1c (1.0f), AvoidDynamicObstacles +0x20 (true), PreviousPushableByHero +0x21, ExpressionUsed +0x22,
// FollowerAdded +0x23 (false, one shared `xor al,al`), CurrentMovementType +0x24 (3).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFOLLOWTHING
#include "engine/CAIStateGroup_MinionFollowThing.h"

void CAIStateGroup_MinionFollowThing::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority,
                                                 const CCharString& name)
{
    CAIStateGroupBase::Initialise(brain, creature, priority, scriptPriority, name);
    FollowDistance = 1.0f;
    AvoidDynamicObstacles = true;
    PreviousPushableByHero = false;
    ExpressionUsed = false;
    FollowerAdded = false;
    CurrentMovementType = (EMovementType)3;
}
