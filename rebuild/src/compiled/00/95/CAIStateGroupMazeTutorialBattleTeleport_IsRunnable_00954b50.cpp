// CAIStateGroup_MazeTutorialBattleTeleport::IsRunnable() -- when the creature's best enemy is alive and CMazeBattleDef's
//   TutorialTeleportTime (seconds, times the constant frame rate) has passed since FrameOfLastTeleport, take the enemy as the maze target.
// Leaf: ?IsRunnable@CAIStateGroup_MazeTutorialBattleTeleport@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00954B50, 268 bytes, __thiscall (vtable 0x0128C2D8 slot 11).
// Port (agent BEH30, 2026-12-06; T3 nf437): the row-local TeleportMethods / MazeThing / MazeTable / MazeCombat / MazePointer /
//   MazeDefinitionNative stand-ins replaced by the shared headers, in the form of the landed same-class Update 0x00956060.
//   - Self: Ego_r.pdb + FableWin.pdb ?IsRunnable@CAIStateGroup_MazeTutorialBattleTeleport@@UAE_NXZ (was the made-up
//     ?IsRunnable@TeleportMethods@@QAE_NXZ); add-only FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT_ISRUNNABLE declares it.
//   - TCI_TARGETING through CThing::PeekTC (const LowerBound 0x004365B0), slot 29 (+0x74)
//     ?GetPBestEnemyCreatureForAttack@CTCTargetingBase@@UBEPAVCThingCreatureBase@@XZ; `test byte [edi+91h],1` is CThing::IsDead().
//   - 0x008C3510 is ??$GetSubDef@VCMazeBattleDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCMazeBattleDef@@@@@Z (out of line:
//     FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, as 0x00956060), called on the creature's base def (+0x70); HEAD's row-written body under
//     the made-up ?GetSubDef@MazeDefinitionNative@@QAE_NAAUCDefPointer@@@Z is gone: the shared engine/CDefClassBase_GetSubDef.h template supplies
//     the (pick-any COMDAT) body under the PDB spelling, as in 0x00956060.
//   - The frame test is CWorld::GetFrame() 0x0049D870 less FrameOfLastTeleport against ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline,
//     ConstantFPS 0x01375550) times TutorialTeleportTime (+0x5C); PTargetThing (CIntelligentPointer<CThing> +0x14, vtable 0x01238C6C) is
//     assigned through the inline operator=; the CDefPointer dies on both paths.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT
#define FABLE_RETAIL_CAISTATEGROUP_MAZETUTORIALBATTLETELEPORT_ISRUNNABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
#define FABLE_RETAIL_CMAZEBATTLEDEF
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCREATUREACTION_TELEPORT
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CWorld.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TeleportOut.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_MazeTutorialBattleTeleport.h"
#include "engine/_quarantine/CMazeBattleDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CVectorFilter_FurtherFromPointThan.h"
#include "engine/NCreatureHiding.h"
#include "engine/GFRandom.h"
#include "stlport/position_algorithms.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CMainGameComponent.h"

bool CAIStateGroup_MazeTutorialBattleTeleport::IsRunnable()
{
    const CTCTargetingBase* targeting;
    GetCreature().PeekTC(TCI_TARGETING, &targeting);
    CThingCreatureBase* target = targeting->GetPBestEnemyCreatureForAttack();
    if (target && !target->IsDead()) {
        CDefPointer<const CMazeBattleDef> def;
        GetCreature().PeekBaseDef().GetSubDef(&def);
        float frames_since_teleport = (float)(GetWorld().GetFrame() - FrameOfLastTeleport);
        if (frames_since_teleport > CMainGameComponent::GetConstantFPS() * def->TutorialTeleportTime) {
            PTargetThing = target;
            return true;
        }
    }
    return false;
}
