// CAIStateGroup_MeleeCombatNearby::Update() -- melee combat loop: update the current action; unless stopping: alert allies, clear the
// movement-blocking modes of a creature unable to move, register as a living enemy's combatant and look at it (stop when the look ends the
// process), then strafe (straight away when the base says so, else on the first attack when the creature is able to strafe); repeat: move to
// the combat position (terminate when that fails), signal ready-to-attack and attack unless stopping, while the enemy lives, the group neither
// stops nor stops being runnable and the creature stays a combatant; finally terminate.
// Leaf: ?Update@CAIStateGroup_MeleeCombatNearby@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096EE90, length 349 bytes (vtable 0x0128D05C slot 12; both exits are `jmp Terminate` tail calls).
// Agent BEH35 (2026-12-07): ported onto the shared headers (T3 nf296 line 348, unit 4: binds 0x006621A0
//   ?IsAbleToStrafe@CThingCreatureBase@@QBE_NXZ, Ego_r 0x0053D020 + FableWin 0x01D9D1D0, for the made-up ?IsInCombatMode@CThing@@QAE_NXZ of the
//   row-local CThing). The row-local models are gone for engine/CAIStateGroup_MeleeCombatNearby.h (the _MOVE class: Update, the private
//   members, the inline private GetCombatManager) on CAIStateGroup_MeleeCombatNearbyBase.h (_MOVE), CAIStateGroupBase.h (_AIACTIONS:
//   AIAction_LookAtThing 0x0097D6F0 with a CIntelligentPointer<const CThing> by value), CThingCreatureBase.h (_GROUP_ACTION_FACING),
//   NCreatureMode.h (_ISABLETOMOVE, new add-only _REMOVEMOVEMENTBLOCKINGMODES), CWorld.h, CCombatManager.h, CAIBrain.h and ThingAlive.h.
//   Callees bind their PDB selves: 0x0085F3E0 ?IsAbleToMove@NCreatureMode@@YI_NABVCThing@@@Z and 0x0085F600
//   ?RemoveMovementBlockingModes@NCreatureMode@@YIXAAVCThing@@@Z (Ego_r + FableWin; were the made-up global pointer forms), 0x0093D140
//   UpdateCurrentAction (IAE) and 0x0093D180 ShouldGoStraightIntoStrafe (IBE) (Ego_r + FableWin protected; respelt in this run), 0x0093D7A0
//   AddStrafeMode, 0x0096EB40 / 0x0096EA50 / 0x0096EC10 the private members, 0x006EDC50 RegisterCombatant (by reference), 0x00662410
//   IsInMeleeAsAttacker, 0x008FD010 IsStopping, 0x008FCF40 Terminate, 0x008FCFC0 GetWorld, the CIntelligentPointer set 0x00A01B10 /
//   0x00A01B50 / 0x00A01B90; IsStillRunnable (slot 14) and OnReadyToAttack (slot 15) are virtual calls.
// Shape: the strafe flag is a bool in bl reset after each AddStrafeMode; the stopping exit and the done exit are separate Terminate tails.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_GROUP_ACTION_FACING
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_DIAMETER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_CREATURE_REFERENCE
#define FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBY_MOVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NCREATUREMODE_ISABLETOMOVE
#define FABLE_RETAIL_NCREATUREMODE_REMOVEMOVEMENTBLOCKINGMODES
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCombatManager.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/NCreatureMode.h"
#include "engine/CAIStateGroup_MeleeCombatNearbyBase.h"
#include "engine/CAIStateGroup_MeleeCombatNearby.h"

void CAIStateGroup_MeleeCombatNearby::Update()
{
    UpdateCurrentAction();
    if (IsStopping())
        goto stop;
    {
        AlertAlliesInVicinity();
        if (!NCreatureMode::IsAbleToMove(GetCreature()))
            NCreatureMode::RemoveMovementBlockingModes(GetCreature());
        if (IS_THING_ALIVE(PEnemy)) {
            CThingCreatureBase& creature = GetCreature();
            GetCombatManager().RegisterCombatant(creature, *PEnemy.Get(), true);
            if (AIAction_LookAtThing(ACTION_REPEAT_UNTIL_FINISHED, CIntelligentPointer<const CThing>(PEnemy), 0x21, 0.0027777f) == AI_ACTION_TERMINATE_PROCESS)
                goto done;
        }
        bool strafe = GetCreature().IsAbleToStrafe();
        if (ShouldGoStraightIntoStrafe()) {
            AddStrafeMode();
            strafe = false;
        }
        do {
            if (MoveToEnemyCreatureCombatPosition()) {
                OnReadyToAttack();
                if (!IsStopping()) {
                    if (strafe) {
                        AddStrafeMode();
                        strafe = false;
                    }
                    AttackEnemy();
                }
                if (!IS_THING_ALIVE(PEnemy) || IsStopping() || !IsStillRunnable(true))
                    break;
            } else {
                Terminate();
                return;
            }
        } while (GetCreature().IsInMeleeAsAttacker());
    }
    goto done;
stop:
    Terminate();
    return;
done:
    Terminate();
}
