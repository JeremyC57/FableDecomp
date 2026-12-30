// CInputProcessZTarget::ProcessInput(const CInputEvent& event, CProcessedInput& processed) -- Z-target button: on press (game action 0x4a) lock onto the live hero creature's current targeting target, arm the hold timer (15) and mark the input handled; while held, if the creature still targets the locked thing and the timer is armed, disarm it and deactivate the Z-target
// Leaf: ?ProcessInput@CInputProcessZTarget@@UAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00688EB0, length 406 bytes (`ret 8`). Vtable 0x01238028 slot 4.
// Callees: the player-interface gate @ 0x00445B80 (manifest "CTCShotDefinitionBase::CanBeHitByMeleeStrike" is propagated);
//   CInputProcessGameBase::IsEventButtonPressed @ 0x00687A90 / IsEventButtonReleased @ 0x00687BD0 / IsEventGameAction @ 0x00687CF0;
//   CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10; the interface map's
//   LowerBound @ 0x004365B0; the target-pointer inequality @ 0x00689270 (`__fastcall`, `GetPItem() != thing`);
//   CProcessedInput::SetAsPerformedEvent @ 0x00A0D390; DeactivateZTarget @ 0x00688BA0; the targeting interface's slot 33 (+0x84).
// Layout: Ego_r.pdb CInputProcessZTarget (0x40): PCreature +0x28, PHeroCombatDef +0x30, DeactivateHoldTimer +0x34, PTarget +0x38.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETINGAI
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_TOGGLE_ZTARGET
#define FABLE_RETAIL_CINPUTPROCESSZTARGET_DEACTIVATEZTARGET_ONE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/EGameAction.h"
#include "engine/EPlayerMode.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CProcessedInput.h"
#include "engine/CGamePlayerInterface.h"
#include "engine/CInputProcessZTarget.h"

void CInputProcessZTarget::ProcessInput(const CInputEvent& event, CProcessedInput& processed_input)
{
    if (!GetGamePlayerInterface().IsToggleZTarget())
        return;
    if (IsEventButtonPressed(event) && IsEventGameAction(GAME_ACTION_TOGGLE_DEACTIVATE_LOCK_TARGET, event)) {
        const CThing* target = 0;
        const CTCTargetingBase* targeting;
        if (IS_THING_ALIVE(PCreature) && PCreature->PeekTC(&targeting))
            target = targeting->GetPTargetedThing();
        PTarget = target;
        DeactivateHoldTimer = 15;
        processed_input.SetAsPerformedEvent();
    }
    if (IsEventButtonReleased(event) && IsEventGameAction(GAME_ACTION_TOGGLE_DEACTIVATE_LOCK_TARGET, event)) {
        const CTCTargetingBase* targeting;
        if (IS_THING_ALIVE(PCreature) && PCreature->PeekTC(&targeting)) {
            if (!(PTarget != targeting->GetPTargetedThing()) && DeactivateHoldTimer != -1) {
                DeactivateHoldTimer = -1;
                DeactivateZTarget(processed_input);
            }
        }
    }
}
