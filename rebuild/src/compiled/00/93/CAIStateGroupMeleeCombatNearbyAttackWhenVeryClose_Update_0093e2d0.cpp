// CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose::Update() -- with a living enemy: register as its combatant, refresh perception, strafe
// when able, signal ready-to-attack and mark the creature ready; then while the enemy lives, the group neither stops nor stops being runnable
// and the creature stays a combatant, post a look-at-enemy brain output and yield; finally clear the ready-to-attack mark and terminate.
// Leaf: ?Update@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093E2D0, length 654 bytes (+ int3 padding), plain `ret` (virtual slot 12).
// Agent BEH33 (2026-12-07): ported onto the shared headers (closes T3 nf305 0x00661ED0 with 0x008B0610 / 0x00856B10, landed BEH32 uCM).
//   The row-local CThing / CBaseIntelligentPointer / CIntelligentPointer (with its own ??_7CIntelligentPointer@@6B@) / CCountedPointer /
//   CNavigationInput / CBrainOutput / CTCPerceiveThing / CCombatManager / CWorld / CAIBrain / CAIStateGroupBase models are gone for
//   engine/CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose.h (retail branch, _R1_DECLS: the protected virtual Update) on
//   engine/CAIStateGroup_MeleeCombatNearbyBase.h (_MOVE: PEnemy, AddStrafeMode, IsStillRunnable slot 14, OnReadyToAttack slot 15),
//   engine/campfire_types.h (_CBRAINOUTPUT_ONLY + _INLINE: the inline ctor / SetAsPumpCombatActions / SetAsLookAtThing / dtor, the
//   0x00972CC0 form), CThingCreatureBase.h, CWorld.h, CCombatManager.h, CAIBrain.h and CTCPerceiveThing.h. Callees bind their PDB selves:
//   0x00661ED0 ?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ (Ego_r 0x0053CD20 + FableWin 0x01D8B270; was the made-up
//   ?GetCombatManager@CThing@@QAEPAVCCombatManager@@XZ), 0x006621A0 ?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ (Ego_r 0x0053D020 +
//   FableWin 0x01D9D1D0; was the made-up ?IsInCombatMode@CThing@@QAE_NXZ), 0x00662410 IsInMeleeAsAttacker, 0x006EDC50 RegisterCombatant,
//   0x006EA450 SetAttackerAsReadyToAttack (world +0x4C, the inline CWorld::GetCombatManager), 0x008FCFC0 GetWorld, 0x008FD010 IsStopping,
//   0x008FCF40 Terminate, 0x0088B8F0 CAIBrain::SetOutput, the brain's slot 2 SuspendSuspendableProcess, the CIntelligentPointer set
//   0x00A01B10 / 0x00A01B50 / 0x00A01B90 / 0x00A01C10, CVectorMap::LowerBound 0x0040F020 (GetTC<CTCPerceiveThing>, its slot 9 FrameUpdate),
//   operator delete 0x00BFE9BC (the PAction count block), ~CBrainOutput 0x006D60C0 (out of line on the stopping exit only).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_GROUP_ACTION_FACING
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SETOUTPUT
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYATTACKWHENVERYCLOSE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYATTACKWHENVERYCLOSE_R1_DECLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERREADY
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CBRAINOUTPUT_INLINE
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CCombatManager.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/ThingAlive.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/campfire_types.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose.h"

void CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose::Update()
{
    if (!IS_THING_ALIVE(PEnemy)) {
        Terminate();
        return;
    }
    CThingCreatureBase& creature = GetCreature();
    creature.GetCombatManager().RegisterCombatant(creature, *PEnemy.Get(), true);
    CTCPerceiveThing* ptc_perceive;
    if (GetCreature().GetTC(TCI_PERCEIVE_THING, &ptc_perceive))
        ptc_perceive->FrameUpdate();
    if (GetCreature().IsAbleToStrafe())
        AddStrafeMode();
    OnReadyToAttack();
    if (GetCreature().IsInMeleeAsAttacker())
        GetWorld().GetCombatManager().SetAttackerAsReadyToAttack(GetCreature(), true);
    while (IS_THING_ALIVE(PEnemy) && !IsStopping() && IsStillRunnable(true) && GetCreature().IsInMeleeAsAttacker()) {
        CBrainOutput output;
        output.SetAsPumpCombatActions();
        output.SetAsLookAtThing(*PEnemy.Get(), 0x11);
        PBrain->SetOutput(output);
        PBrain->SuspendSuspendableProcess();
        if (IsStopping()) {
            Terminate();
            return;
        }
    }
    if (GetCreature().IsInMeleeAsAttacker())
        GetWorld().GetCombatManager().SetAttackerAsReadyToAttack(GetCreature(), false);
    Terminate();
}
