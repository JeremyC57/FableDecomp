// CAIStateGroup_CreatureUseCoverBase::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&)
// -- the base state-group initialisation, then the class's own Init hook (virtual slot 14).
// Leaf: ?Initialise@CAIStateGroup_CreatureUseCoverBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009705D0, length 44 bytes (+ int3 padding), `ret 14h`.
// Callees: CAIStateGroupBase::Initialise @ 0x008FCEC0 (five arguments forwarded; the call names CAIStateGroupBase, not the
//   CAIStateGroup_EnemyCreatureBase override 0x0091D820), then the virtual Init at slot 14 (+0x38) on `this`.
// NF559 (2026-11-30, NF554-1 slot-named row, slot 1 of vftable 0x0128D31C): onto engine/CAIStateGroup_CreatureUseCoverBase.h
//   (FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL declares the public virtual Initialise, slot 1) as the landed sibling
//   0x00902F9A; Ego_r.pdb / FableWin.pdb ?Initialise@CAIStateGroup_CreatureUseCoverBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z.
//   Second check (NF542-2): the Ego_r twin 0x009953A0 and the FableWin twin 0x02B84440 call ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@...@Z
//   and then an indirect call through the vtable (`ret 14h`), as retail. Was the row-local
//   ?Initialise@CAIStateGroup_CreatureUseCoverBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z on a local
//   14-slot base model.
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VIRTUAL_MODEL
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"

void CAIStateGroup_CreatureUseCoverBase::Initialise(CAIBrain& brain, CThingAICreature& creature, long priority,
                                                    EScriptAIPriority scriptPriority, const CCharString& name)
{
    CAIStateGroupBase::Initialise(brain, creature, priority, scriptPriority, name);
    Init();
}
