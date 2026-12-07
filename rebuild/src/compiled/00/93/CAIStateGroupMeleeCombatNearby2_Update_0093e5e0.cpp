// CAIStateGroup_MeleeCombatNearby2::Update() -- melee combat loop: update the current action; with a living enemy register as its combatant,
// refresh perception, alert allies, then strafe (straight away when the base says so, else on the first attack when the creature is able to
// strafe); while the enemy lives, the group neither stops nor stops being runnable and the creature stays a combatant: move to the combat
// position (terminate when that fails), signal ready-to-attack, attack and clear the creature's ready-to-attack mark; finally terminate.
// Leaf: ?Update@CAIStateGroup_MeleeCombatNearby2@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093E5E0, length 384 bytes (+ int3 padding), plain `ret` (virtual slot 12).
// Agent BEH35 (2026-12-07): ported onto the shared headers (T3 nf296 line 348, unit 4: binds 0x006621A0
//   ?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ, Ego_r 0x0053D020 + FableWin 0x01D9D1D0, for the made-up ?IsInCombatMode@CThing@@QAE_NXZ of the
//   row-local CThing). The row-local CThing / CThingCreatureBase / CIntelligentPointer use / CTCPerceiveThing / CCombatManager / CWorld /
//   CAIBrain / CAIStateGroupBase / MeleeCombatNearbyBase models are gone for engine/CAIStateGroup_MeleeCombatNearby2.h (new add-only retail
//   opt-in _MELEECOMBATNEARBY2) on engine/CAIStateGroup_MeleeCombatNearbyBase.h (_MOVE), CThingCreatureBase.h (_GROUP_ACTION_FACING),
//   CWorld.h, CCombatManager.h, CAIBrain.h, CTCPerceiveThing.h and ThingAlive.h -- the 0x0093E2D0 (BEH33) define set. Callees bind their PDB
//   selves: 0x0093D140 ?UpdateCurrentAction@CAIStateGroup_MeleeCombatNearbyBase@@IAEXXZ and 0x0093D180
//   ?ShouldGoStraightIntoStrafe@CAIStateGroup_MeleeCombatNearbyBase@@IBE_NXZ (Ego_r + FableWin protected; both respelt in this run),
//   0x0093D7A0 AddStrafeMode, 0x0093DFC0 / 0x0093DDE0 / 0x0093E090 the private members, 0x006EDC50 RegisterCombatant (by reference),
//   0x006EA450 SetAttackerAsReadyToAttack (through the inline private GetCombatManager: GetWorld 0x008FCFC0, world +0x4C), 0x00662410
//   IsInMeleeAsAttacker, 0x008FD010 IsStopping, 0x008FCF40 Terminate, 0x00A01B50 GetPItem, CVectorMap::LowerBound 0x0040F020
//   (GetTC<CTCPerceiveThing>, its slot 9 FrameUpdate); IsStillRunnable (slot 14) and OnReadyToAttack (slot 15) are virtual calls.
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
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER_SETATTACKERREADY
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY2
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
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearby2.h"

void CAIStateGroup_MeleeCombatNearby2::Update()
{
    UpdateCurrentAction();
    if (!IS_THING_ALIVE(PEnemy)) {
        Terminate();
        return;
    }
    CThingCreatureBase& creature = GetCreature();
    GetCombatManager().RegisterCombatant(creature, *PEnemy.Get(), true);
    CTCPerceiveThing* ptc_perceive;
    if (GetCreature().GetTC(TCI_PERCEIVE_THING, &ptc_perceive))
        ptc_perceive->FrameUpdate();
    AlertAlliesInVicinity();
    bool strafe = GetCreature().IsAbleToStrafe();
    if (ShouldGoStraightIntoStrafe()) {
        AddStrafeMode();
        strafe = false;
    }
    while (IS_THING_ALIVE(PEnemy) && !IsStopping() && IsStillRunnable(true) && GetCreature().IsInMeleeAsAttacker()) {
        if (!MoveToEnemyCreatureCombatPosition()) {
            Terminate();
            return;
        }
        OnReadyToAttack();
        if (IsStopping())
            continue;
        if (strafe) {
            AddStrafeMode();
            strafe = false;
        }
        AttackEnemy();
        if (GetCreature().IsInMeleeAsAttacker())
            GetCombatManager().SetAttackerAsReadyToAttack(GetCreature(), false);
    }
    Terminate();
}
