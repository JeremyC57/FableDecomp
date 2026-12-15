// CAIStateGroup_StealStealableItem::OnReplace() -- clean up when the group is replaced: release the stealable item's action point; unless the destination was reached, finish the pick-up action, drop the item (leaving the carrying-goods mode) and put the previously carried item back in its active slot (out of its passive slot, re-adding the weapon-stand mode for a weapon); a thief that reached its destination and is set to kill itself and the item there becomes death-persistent and is killed; then reset the bookkeeping
// Leaf: ?OnReplace@CAIStateGroup_StealStealableItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009644F0, 709 bytes (+ int3 padding), plain `ret` (virtual; Ego_r.pdb name above).
// Callees: as its TU sibling 0x00965640 CAIStateGroup_RecoverStealableItem::OnReplace (landed with Q17): IS_THING_ALIVE / CIntelligentPointer
//   (GetPItem 0x00A01B50), CThing::GetTC<T> (expanded; CVectorMap::LowerBound 0x0040F020) for CTCSingleUserActionPoints /
//   CTCCreatureModeManager / CTCCarrying, CTCUserActionPointBase::SetActionPointAsFree 0x007FEF40, CThingCreatureBase::IsPerformingAnyAction
//   0x006622A0, CCreatureActionBase::GetActionID 0x00692620, CThingCreatureBase::FinishCurrentAction 0x00662650, CTCCarrying::IsCarryingThing
//   0x006A1060 / RemoveThing 0x006A19B0 / GetThingInCarrySlot 0x006A11F0 / RemoveThingInCarrySlot 0x006A16A0 / PutThingInCarrySlot
//   0x006A1F80, CTCCreatureModeManager::RemoveMode 0x0073ABA0 / AddMode 0x0073AE10, CDefClassBase::GetSubDef<CCarryableDef> 0x005CC10E;
//   plus CThing::PeekTC<CTCAIScratchpad> (expanded; the const LowerBound 0x004365B0), the inline CThing::SetAsDeathPersistent
//   (FableWin.pdb; `or byte ptr [edi+93h],2`) and CThing::Kill 0x004C9B80; the CIntelligentPointer<CThing>(0) temporary
//   (0x00A01B10 / 0x00A01B90 / 0x00A01C10) assigned to PPreviouslyCarriedItem.
// Layout: engine/CAIStateGroup_StealStealableItem.h (new retail opt-in; Ego_r.pdb members). CTCAIScratchpad
//   KillSelfAndStealableItemAfterReachingDestination +0x6b (engine/CTCAIScratchpad.h).
// Shape: the sibling's spelling verbatim (the port onto the shared headers fixed the prior local model's this / &PStealableItem
//   ebx/ebp swap), with the scratchpad tail; the scratchpad lookup is the unchecked PeekTC out-parameter form (a missing
//   component leaves the pointer's frame word unread-before-write, as retail's `mov eax,[esp+1Ch]` arm).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_FINISHACTION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGCREATUREBASE_ANIMATION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETACTIONID
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTCCARRYING_PUTTHING
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCCARRYING_SLOTACCESS
#define FABLE_RETAIL_CTCCARRYING_CARRYSLOT
#define FABLE_RETAIL_CCARRYABLEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_SETASDEATHPERSISTENT
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/NCreatureMode.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCarryableDef.h"
#define FABLE_RETAIL_CCARRYABLEDEF_OWNER_PASS33   // PLAN3 N2 size-mode opt-in: the GetSubDef<CCarryableDef> pick-any copy takes the home 0x005CC10E's size-mode body (162 B; was the /O2 182 B body)
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/campfire_types.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CAIStateGroup_StealStealableItem.h"


void CAIStateGroup_StealStealableItem::OnReplace()
{
    if (IS_THING_ALIVE(PStealableItem) && GotActionPoint) {
        CTCSingleUserActionPoints* action_points;
        PStealableItem->GetTC(&action_points);
        action_points->SetActionPointAsFree(ActionPointIndex);
        if (!ReachedDestination) {
            if (PickUpActionID != -1 && GetCreature().IsPerformingAnyAction()
                && GetCreature().PeekPCurrentAction()->GetActionID() == PickUpActionID)
                GetCreature().FinishCurrentAction();
            CThingAICreature& creature = GetCreature();
            CTCCreatureModeManager* modes;
            creature.GetTC(&modes);
            CTCCarrying* carrying;
            creature.GetTC(&carrying);
            if (carrying->IsCarryingThing(*PStealableItem)) {
                carrying->RemoveThing(*PStealableItem);
                modes->RemoveMode(NCreatureMode::MODE_CARRYING_GENERIC_BOX);
            }
            if (IS_THING_ALIVE(PPreviouslyCarriedItem)) {
                CDefPointer<const CCarryableDef> carryable_def;
                PPreviouslyCarriedItem->PeekBaseDef().GetSubDef(&carryable_def);
                long active_slot = carryable_def->ActiveCarrySlot;
                long passive_slot = carryable_def->PassiveCarrySlot;
                CThing* slot_thing = carrying->GetThingInCarrySlot(passive_slot);
                if (slot_thing == PPreviouslyCarriedItem.Get())
                    carrying->RemoveThingInCarrySlot(passive_slot, false);
                carrying->PutThingInCarrySlot(*PPreviouslyCarriedItem, active_slot, true);
                if (PPreviouslyCarriedItem->HasTC(TCI_WEAPON))
                    modes->AddMode(NCreatureMode::MODE_CARRYING_WEAPON_STAND);
            }
        }
    }
    CThingAICreature& creature = GetCreature();
    const CTCAIScratchpad* scratchpad;
    creature.PeekTC(&scratchpad);
    if (ReachedDestination && scratchpad->KillSelfAndStealableItemAfterReachingDestination) {
        creature.SetAsDeathPersistent();
        GetCreature().Kill(false);
    }
    ActionPointIndex = -1;
    GotActionPoint = false;
    PickUpActionID = -1;
    PPreviouslyCarriedItem = CIntelligentPointer<CThing>(0);
    NeedsCleanup = false;
}