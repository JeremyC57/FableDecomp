// CAIStateGroup_MinionBehaviourCrowdBase::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&) -- clear the
// crowd flag, run the leaf initialiser, then the base initialisation.
// Leaf: ?Initialise@CAIStateGroup_MinionBehaviourCrowdBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00957BB0, length 48 bytes, `ret 14h`.
// Callees: the pure virtual InitLeaf at slot 17 (+0x44) on `this`, then CAIStateGroupBase::Initialise @ 0x008FCEC0 with the five
//   arguments forwarded.
// NF561 (2026-11-30, NF554-1 slot-named row, slot 1 of vftable 0x0128C494): onto engine/CAIStateGroup_MinionBehaviourCrowdBase.h (declares
//   the public virtual Initialise, slot 1; IsPartOfCrowd +0x38; InitLeaf slot 17) as the landed sibling 0x00957DB0; Ego_r.pdb / FableWin.pdb
//   ?Initialise@CAIStateGroup_MinionBehaviourCrowdBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z.
//   The base call now binds the tabled ?Initialise@CAIStateGroupBase@@UAE..W4EScriptAIPriority.. spelling of 0x008FCEC0 (was the row-local
//   UAE..JJ spelling, still emitted and tabled from 0x00957940). Second check (NF542-2): see evidence/identity (call sequences, slots).
// Shape: the vtable load is hoisted above the `mov byte ptr [esi+38h],0` store (scheduling), then the five argument re-loads/pushes.
//   Was the row-local ?Initialise@CAIStateGroup_MinionBehaviourCrowdBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CAIStateGroup_MinionBehaviourCrowdBase.h"

void CAIStateGroup_MinionBehaviourCrowdBase::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority,
                                                        EScriptAIPriority scriptPriority, const CCharString& name)
{
    IsPartOfCrowd = false;
    InitLeaf();
    CAIStateGroupBase::Initialise(brain, creature, priority, scriptPriority, name);
}
