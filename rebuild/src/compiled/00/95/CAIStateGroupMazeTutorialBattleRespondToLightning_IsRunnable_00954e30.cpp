// CAIStateGroup_MazeTutorialBattleRespondToLightning::IsRunnable() -- not in boss phase 2: when the creature's best enemy is alive and a
//   lightning hit event is pending, stamp FrameOfLastHit, take the enemy as the maze target and run.
// Leaf: ?IsRunnable@CAIStateGroup_MazeTutorialBattleRespondToLightning@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00954E30, 262 bytes, __thiscall (vtable slot 11).
// Port (agent BEH30, 2026-12-06; T3 nf437): the row-local LightningMethods / MazeThing / MazeTable / MazeCombat / MazePointer stand-ins
//   replaced by the shared headers, as the landed siblings 0x00954900 / 0x009547D0.
//   - Self: Ego_r.pdb + FableWin.pdb ?IsRunnable@CAIStateGroup_MazeTutorialBattleRespondToLightning@@UAE_NXZ (was the made-up
//     ?IsRunnable@LightningMethods@@QAE_NXZ); 0x00954C60 is ?FindHitEvent@CAIStateGroup_MazeTutorialBattleRespondToLightning@@IAE_NXZ
//     (Ego_r + FableWin; was the made-up ?HasBeenHitByLightning@LightningMethods@@QAE_NXZ), add-only
//     FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_FINDHITEVENT in the class header.
//   - TCI_BOSS through CThing::GetTC (LowerBound 0x0040F020), TCI_TARGETING through CThing::PeekTC (const LowerBound 0x004365B0), then
//     slot 29 (+0x74) of the targeting component: ?GetPBestEnemyCreatureForAttack@CTCTargetingBase@@UBEPAVCThingCreatureBase@@XZ
//     (CTCTargetingAI's override 0x004DDAE5 at that slot).
//   - `test byte [esi+91h],1` is CThing::IsDead() (the Dead bit); FrameOfLastHit = CWorld::GetFrame() 0x0049D870 after GetWorld 0x008FCFC0
//     (the static called through the reference, as 0x0092D6F0); PTargetThing (CAIStateGroup_MazeBase, CIntelligentPointer<CThing> +0x14,
//     vtable 0x01238C6C) assigned from the creature through the inline operator= (FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN).
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLERESPONDTOLIGHTNING_FINDHITEVENT
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCBoss.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MazeTutorialBattleRespondToLightning.h"

bool CAIStateGroup_MazeTutorialBattleRespondToLightning::IsRunnable()
{
    CTCBoss* boss;
    GetCreature().GetTC(TCI_BOSS, &boss);
    if (boss->GetBossPhase() == 2)
        return false;
    const CTCTargetingBase* targeting;
    GetCreature().PeekTC(TCI_TARGETING, &targeting);
    CThingCreatureBase* target = targeting->GetPBestEnemyCreatureForAttack();
    if (target && !target->IsDead() && FindHitEvent()) {
        FrameOfLastHit = GetWorld().GetFrame();
        PTargetThing = target;
        return true;
    }
    return false;
}
