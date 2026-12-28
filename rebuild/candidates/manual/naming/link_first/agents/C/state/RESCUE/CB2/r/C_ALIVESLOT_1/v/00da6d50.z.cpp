// NScript::CQ_MinionClifftopChaseScript::CBalverineFightingGuard::Main() -- the guard fighting the balverines: the script runs while the guard lives; the guard and the nearest
//   MinionAttackingGuard are set on each other; once: after the quest start screen the guard's health bar is shown, and when the hero comes near the guard speaks; when the attacker is
//   dead the hero is rewarded and thanked and the guard follows; then the parent's GuardChatter is started for the guard, who is removed when the mission ends
// Leaf: ?Main@CBalverineFightingGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA6D50, length 1168 bytes, plain `ret`. Slot 1 of the class table 0x012D7490, which Alloc 0x00DA4B80 stores; registered in 0x00DA34B0
//   under "BalverineFightingGuard". FableWin.pdb: q_minionclifftopchase.hpp, lines 644-683.
// Callees: CScriptThing: copy constructor 0x004ABE90, destructor 0x004AA840, constructor 0x006E7B40; CEntityScriptBase::SetPredicate 0x00F35B10 and IsActiveThreadTerminating
//   0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF (`__fastcall`), CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0 / operator+ 0x0099F570, operator new 0x00BFEA1A,
//   CSpawnedFuncBase constructor 0x00CDD450, CScriptBase::AddSpawnedFunction 0x00CB7E50; CQ_MinionClifftopChaseScript::GuardChatter 0x00DA71E0 is given by address.
// Data: class tables of CIsThingAlive 0x012C32F0 and of the spawned function 0x012D771C; pGlobalScriptDef 0x0143E90C (+0xD44 MCC_GuardTalkingDistance, +0xD50
//   MCC_SavedGuardMoralityGain).
// Layout: ParentClass +0x14, PMasterData +0x18, ExplainedAboutSummoning +0x1C, HealthBarID +0x20; of the parent MissionFailed +0x49, MissionSucceeded +0x4A, QuestStartScreened +0x4B.
// Shape: the filter is a CIsThingAlive on Me, built and destroyed in a block of its own. The spawned function takes the thing by value: the copy of Me into the argument is
//   expanded, the copy into its member is a call.
// Inline-budget: inline_depth(0) -- round ~CIsThingAlive: it calls ~CScriptThing, which the class table needs with its body; in engine/CIsThingAlive.h: the copy of Me into the filter is a call (0x00DA6D70 to 0x004ABE90); in engine/CQ_MinionClifftopChaseScript.h: the
//   copy into the spawned function's member (0x00DA710F to 0x004ABE90) and the destructor of its argument (0x00DA7118 to 0x004AA840) are calls, while the copy of Me into that
//   argument is expanded at 0x00DA70A9. Tried first: the plain text, and it with /d2inlT and /d2inlS; none is equal.
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31   // ~CScriptThing() {}: the deleting destructor 0x004AB170 in the class table 0x01238C8C has it expanded
#define FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/fable_script_def_global.h"
#include "engine/CIsThingAlive.h"
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
FABLE_FORCEINLINE NScript::CIsThingAlive::~CIsThingAlive() { }   // calls ~CScriptThing 0x004AA840, as in Fable.exe behind SetPredicate
#ifdef _MSC_VER
#pragma inline_depth()
#endif
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
#include "engine/fable_script_distance.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29   // here, behind engine/CIsThingAlive.h, which has a branch of its own under this switch
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDFIGHTERS
#include "engine/CQ_MinionClifftopChaseScript.h"

void NScript::CQ_MinionClifftopChaseScript::CBalverineFightingGuard::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptThing attacker = Game->GetNearestWithScriptName(Game->GetHero(), "MinionAttackingGuard");
    if (!ExplainedAboutSummoning) {
        if (IsActiveThreadTerminating())
            return;
        Game->GiveThingBestEnemyTarget(Me, attacker);
        Game->GiveThingBestEnemyTarget(attacker, Me);
        while (!ParentClass.QuestStartScreened) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        Game->DisplayQuestInfo(true);
        HealthBarID = Game->AddQuestInfoBarHealth(Me, CRGBColour(0, 255, 0, 255), "HUD_QUEST_ICON_GUARD", 1.0f);
        while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)pGlobalScriptDef->MCC_GuardTalkingDistance)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        long conversation = Game->AddNewConversation(Me, false, false);
        Game->AddLineToConversation(conversation, "TEXT_QST_045_GUARD_SO_POWERFUL", false, Me, CScriptThing());
        ExplainedAboutSummoning = true;
        while (!attacker.IsDead()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->GiveHeroMorality(pGlobalScriptDef->MCC_SavedGuardMoralityGain);
        conversation = Game->AddNewConversation(Me, false, false);
        Game->AddLineToConversation(conversation, "TEXT_QST_045_GUARD_THANKS", false, Me, CScriptThing());
        Game->EntityFollowThing(Me, Game->GetHero(), 3.0f, true);
        Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
    }
    ParentClass.AddSpawnedFunction(new CSpawnedFunc1<CQ_MinionClifftopChaseScript, CScriptThing>(CCharString("ParentClass.") + CCharString("GuardChatter"), 0, &ParentClass, &CQ_MinionClifftopChaseScript::GuardChatter, Me), CCharString(""));
    while (!ParentClass.MissionFailed && !ParentClass.MissionSucceeded) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(Me, false, true);
}
