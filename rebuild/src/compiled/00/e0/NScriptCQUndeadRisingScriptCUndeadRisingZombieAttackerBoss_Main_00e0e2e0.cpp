// CUndeadRisingZombieAttackerBoss::Main() -- Undead Rising boss zombie: conscious filter on Me; once the quest flags the boss cutscene, spawn the quest's LookAfterHealth thread on Me, take scripting control, retreat to the start position whenever health drops below half until it recovers, then attack the hero and idle
// Leaf: ?Main@CUndeadRisingZombieAttackerBoss@CQ_UndeadRisingScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 27 (family main, DECISIONS_W26 D1): Ego_r.pdb / FableWin.pdb nest the entity in its script class and spell
//   Main a private virtual (?Main@CUndeadRisingZombieAttackerBoss@CQ_UndeadRisingScript@NScript@@EAEXXZ); CEntityScriptBase is the one of engine/CEntityScriptBase.h (vtable 0x012C3224).
//   Was: ?Main@CUndeadRisingZombieAttackerBoss@@QAEXXZ over a global CQ_UndeadRisingScript with a row-local Add (0x00CB7E50 is
//   CScriptBase::AddSpawnedFunction) and LookAfterHealth outside NScript.
// Naming wave 26 (family pred): CEntityScriptBase is the global PDB class (Ego_r.pdb / FableWin.pdb) with
//   ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z 0x00F35B10 and the const
//   ?IsActiveThreadTerminating@CEntityScriptBase@@QBE_NXZ 0x00F35B30; the predicate parameter is an NScript::CPredicateBase.
//   Was: SetPredicate on the entity over a global CPredicateBase { IsTrue } stand-in
//   (?SetPredicate@CUndeadRisingZombieAttackerBoss@@QAEXABUCPredicateBase@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0E2E0, length 698 bytes, plain `ret`.
// Callees: CScriptThing(const CScriptThing&) 0x004ABE90 / ~CScriptThing 0x004AA840; the CIsThingConscious filter (vtable
//   0x012C2FE8, inline destructor) and SetPredicate 0x00F35B10; IsActiveThreadTerminating 0x00F35B30; operator new
//   0x00BFEA1A and the inlined CSpawnedFunc1<CQ_UndeadRisingScript, CScriptThing> constructor (CSpawnedFuncBase ctor
//   0x00CDD450, vtable 0x012E0088, callback 0x00E0DBB0); CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   operator+(const CCharString&, const CCharString&) 0x0099F570 (__fastcall); CScriptBase::Add 0x00CB7E50; the scripted-thing
//   handle (CBaseObject ctor 0x0099A380, vtable 0x0127094C, IsValid 0x00CD23B9, Release 0x00CD2770, MoveToPosition
//   0x007E72F0, dtor 0x007E74D0); GameCalls slots 7 NewScriptFrame, 8 StartScriptingEntity, 70 GetHero, 264 GetHealth, 451
//   GiveThingBestEnemyTarget. Strings "LookAfterHealth", "ParentClass.", ""; 0.5f 0x0122F59C.
// Layout: Ego_r.pdb CUndeadRisingZombieAttackerBoss: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14,
//   PMasterData +0x18, StartPos (C3DVector) +0x1c, initial_health +0x28 (descriptive names for the last two). CQ_UndeadRisingScript
//   retail = Ego_r.pdb - 0x14: BossCutscenePlayed +0x51. The spawned function as the landed CAttackingBandit::Init 0x00E1F3E0
//   (0x48 bytes: base 0x34, Func +0x34, PClass +0x38, Par1 +0x3c).
// Shape: generated script code; the spawn is `ParentClass->AddSpawnedFunction(new CSpawnedFunc1(...), "")` (conditional name temporaries
//   with frame flags, the by-value thing parameter destroyed before Add).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#define FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKERBOSS
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CIsThingConscious.h"
#include "engine/CQ_UndeadRisingScript.h"
using NScript::CQ_UndeadRisingScript;
using NScript::CIsThingConscious;
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }

void NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss::Main()
{
    SetPredicate(CIsThingConscious(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase handle;
    while (!ParentClass->BossCutscenePlayed) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    ParentClass->AddSpawnedFunction(new CSpawnedFunc1<CQ_UndeadRisingScript, CScriptThing>(CCharString("ParentClass.") + CCharString("LookAfterHealth"), 0,
                                       ParentClass, &CQ_UndeadRisingScript::LookAfterHealth, Me), CCharString(""));
    if (handle.IsValid())
        handle.Release();
    while (!Game->StartScriptingEntity(Me, handle, SCRIPT_AI_PRIORITY_HIGH)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (Game->GetHealth(Me) < initial_health * 0.5f) {
        if (IsActiveThreadTerminating())
            return;
        handle.MoveToPosition(initial_position, 0.0f, ENTITY_MOVE_WALK, true, true);
        while (Game->GetHealth(Me) < initial_health) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
    }
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    do {
        Game->NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}
