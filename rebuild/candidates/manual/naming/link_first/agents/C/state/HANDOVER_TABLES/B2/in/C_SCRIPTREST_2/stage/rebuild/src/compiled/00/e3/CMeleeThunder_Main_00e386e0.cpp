// NScript::CV_AssassinAttacksScript::CChestHidingAssassin::Main() (0x00E386E0) -- conscious filter on Me; the first time, take scripted control (priority 4) and play
//   the jump-from-chest combat animation to its end; then take scripted control (priority 3), make Me the hero's enemy,
//   follow the hero and idle until the script is done
// Leaf: ?Main@CChestHidingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Identity (naming wave 11): ?Main@CChestHidingAssassin@CV_AssassinAttacksScript@NScript@@EAEXXZ (Ego_r.pdb / FableWin.pdb name lists); retail vtable 0x012E3704 slot 1 is stored by the factory 0x00E385D0 registered as "ChestHidingAssassin"
// Retail: Fable.exe @ 0x00E386E0, 523 bytes (+ int3 padding), plain `ret`.
// Callees: CIsThingConscious filter (vtable 0x012C2FE8, CScriptThing copy 0x004ABE90, out-of-line ~CScriptThing
//   0x004AA840), SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseObject ctor 0x0099A380, the
//   scripted-thing handle's IsValid 0x00CD23B9 / Release 0x00CD2770 / PlayCombatAnimation 0x007E73E0 /
//   IsPerformingScriptTask 0x007E7450 / FollowThing 0x007E7320 / destructor 0x007E74D0; GameCalls slots 7
//   NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 597 EntitySetThingAsEnemyOfThing. String "SCRIPT_JUMP_FROM_CHEST"
//   0x012E3720.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8} + ParentClass +0x14, PMasterData +0x18, Screamed +0x1c (the PDB's name; set once he has jumped).
// Model: engine/CV_AssassinAttacksScript.h; every class is the shared one.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "engine/EScriptAIPriority.h"
#include "engine/EScriptEntityMoveType.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CV_AssassinAttacksScript.h"
#include "engine/CIsThingConscious.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CV_AssassinAttacksScript::CChestHidingAssassin::Main()
{
    SetPredicate(CIsThingConscious(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase scripted;
    if (!Screamed) {
        if (IsActiveThreadTerminating())
            return;
        Screamed = true;
        if (scripted.IsValid())
            scripted.Release();
        while (!Game->StartScriptingEntity(Me, scripted, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        scripted.PlayCombatAnimation("SCRIPT_JUMP_FROM_CHEST", true, false, false, true, false, false);
        while (scripted.IsPerformingScriptTask()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
    if (scripted.IsValid())
        scripted.Release();
    while (!Game->StartScriptingEntity(Me, scripted, (EScriptAIPriority)3)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->EntitySetThingAsEnemyOfThing(Me, Game->GetHero());
    scripted.FollowThing(Game->GetHero(), 1.0f, true);
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
