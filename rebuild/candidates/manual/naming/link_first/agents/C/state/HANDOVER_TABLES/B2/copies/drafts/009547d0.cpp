// CAIStateGroup_MazeShieldedChase::OnActivate() -- remember the boss phase start position (phase 0 only), make the maze target the
//   creature's script target override, and register the creature and the target as combatants when the target is a creature.
// Leaf: ?OnActivate@CAIStateGroup_MazeShieldedChase@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009547D0, 294 bytes, __thiscall (vtable slot 2, engine/CAIStateGroup_MazeShieldedChase.h).
// Port (agent BEH30, 2026-12-06; T3 nf437): the row-local ShieldMethods / MazeThing / MazeTable / MazeCreaturePointer stand-ins replaced
//   by the shared headers, as the landed sibling 0x00954900 Cleanup.
//   - Self: Ego_r.pdb + FableWin.pdb ?OnActivate@CAIStateGroup_MazeShieldedChase@@UAEXXZ (was the made-up ?OnActivate@ShieldMethods@@QAEXXZ).
//   - The component lookups are CThing::GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED; FableWin ??$GetTC@...): TCI_BOSS (0xAD) and
//     TCI_TARGETING (8), each through LowerBound 0x0040F020 with the out pointer left unset on a miss.
//   - The +0x22 store is FableWin's inline ?SetPhaseStartPos@CTCBoss@@QAEXABVC3DVector@@@Z (FABLE_RETAIL_CTCBOSS_SETPHASESTARTPOS).
//   - The interface-8 temporary (ctor 0x00A01B10, vtable 0x0123E7D8, SetPItem 0x00A01B90 on +0x40, dtor 0x00A01C10) is Ego_r.pdb /
//     FableWin.pdb ?SetScriptTargetOverride@CTCTargetingAI@@QAEXPAVCThingCreatureBase@@@Z, expanded in retail as at 0x00974564
//     (FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE): the made-up MazeCreaturePointer(Base) spellings become
//     ??0CBaseIntelligentPointer / ??_7?$CIntelligentPointer@VCThingCreatureBase@@@@6B@ / ??1CBaseIntelligentPointer.
//   - PTargetThing is CAIStateGroup_MazeBase's Ego_r member CIntelligentPointer<CThing> at +0x14 (FABLE_RETAIL_MAZE_TUTORIAL_PASS29).
//   - The `test byte [eax+6Ch],8` is CThing::GetTypeFlags() & 8 (FableWin ?GetTypeFlags@CThing@@QBEKXZ, inline; the creature bit, as
//     the landed 0x00954190 / 0x008329B0); 0x006EDC50 is Ego_r + FableWin ?RegisterCombatant@CCombatManager@@QAEXAAVCThingCreatureBase@@0_N@Z
//     reached through ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ 0x008FCFC0 and the world's combat manager at +0x4C.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_MAZESHIELDEDCHASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_MAZE_TUTORIAL_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCBOSS_SETPHASESTARTPOS
#define FABLE_RETAIL_CTCTARGETINGAI_SETSCRIPTTARGETOVERRIDE
#define FABLE_RETAIL_CCOMBATMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_COMBATMANAGER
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
#include "engine/CTCTargetingAI.h"
#include "engine/CCombatManager.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MazeShieldedChase.h"

void CAIStateGroup_MazeShieldedChase::OnActivate()
{
    CTCBoss* boss;
    GetCreature().GetTC(TCI_BOSS, &boss);
    if (boss->GetBossPhase() == 0)
        boss->SetPhaseStartPos(GetCreature().GetPos());
    CThing* target = PTargetThing.Get();
    CTCTargetingAI* targeting;
    GetCreature().GetTC(TCI_TARGETING, &targeting);
    targeting->SetScriptTargetOverride(static_cast<CThingCreatureBase*>(target));
    if (PTargetThing.Get()->GetTypeFlags() & 8) {
        CThing* opponent = PTargetThing.Get();
        CThingAICreature& creature = GetCreature();
        CWorld& world = GetWorld();
        world.GetCombatManager().RegisterCombatant(creature, *static_cast<CThingCreatureBase*>(opponent), true);
    }
}
