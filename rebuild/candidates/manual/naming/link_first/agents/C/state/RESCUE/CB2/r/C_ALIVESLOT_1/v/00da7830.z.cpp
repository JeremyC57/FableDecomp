// NScript::CQ_MinionClifftopChaseScript::CCorneredGuard::Main() -- the cornered guard: the script runs while the guard lives; the guard and the nearest MinionAttackingGuard are set on
//   each other; once: until the attacker is dead or the hero is within 15 units, whichever of the two is hit is healed; then the guard's health bar is shown and the guard calls for help
//   if the attacker still lives; when it is dead the hero is rewarded and thanked and the guard follows; then the parent's GuardChatter is started for the guard, who is removed when the
//   mission ends
// Leaf: ?Main@CCorneredGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA7830, length 1280 bytes, plain `ret`. Slot 1 of the class table 0x012D7580, which Alloc 0x00DA5C90 stores; registered in 0x00DA34B0
//   under "CorneredGuard". FableWin.pdb: q_minionclifftopchase.hpp, lines 875-932.
// Callees: as 0x00DA6D50, and IsDistanceBetweenThingsOver 0x00CBE3EA (`__fastcall`), CScriptThing::IsAlive 0x004AB130 (called for the attacker before the call for help, elsewhere
//   expanded).
// Data: class tables of CIsThingAlive 0x012C32F0 and of the spawned function 0x012D771C; pGlobalScriptDef 0x0143E90C (+0xD50 MCC_SavedGuardMoralityGain).
// Layout: ParentClass +0x14, PMasterData +0x18, AskedForHerosHelp +0x1C, HealthBarID +0x20; of the parent MissionFailed +0x49, MissionSucceeded +0x4A.
// Shape: the filter is a CIsThingAlive on Me, built and destroyed in a block of its own. The spawned function takes the thing by value: the copy of Me into the argument is
//   expanded, the copy into its member is a call.
// Inline-budget: inline_depth(0) -- round ~CIsThingAlive: it calls ~CScriptThing, which the class table needs with its body; in engine/CIsThingAlive.h: the copy of Me into the filter is a call (0x00DA7850 to 0x004ABE90); in engine/CQ_MinionClifftopChaseScript.h: the
//   copy into the spawned function's member (0x00DA7C5B to 0x004ABE90) and the destructor of its argument (0x00DA7C64 to 0x004AA840) are calls, while the copy of Me into that
//   argument is expanded at 0x00DA7BF9. Tried first: the plain text, and it with /d2inlT and /d2inlS; none is equal.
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
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
inline bool CScriptThing::MsgIsHitBy(const CCharString& name) const { if (PImp.IsNull()) return false; return PImp->MsgIsHitBy(name); }
#include "engine/fable_script_distance.h"
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29   // here, behind engine/CIsThingAlive.h, which has a branch of its own under this switch
#define FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDFIGHTERS
#include "engine/CQ_MinionClifftopChaseScript.h"

void NScript::CQ_MinionClifftopChaseScript::CCorneredGuard::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptThing attacker = Game->GetNearestWithScriptName(Game->GetHero(), "MinionAttackingGuard");
    if (!AskedForHerosHelp) {
        if (IsActiveThreadTerminating())
            return;
        Game->GiveThingBestEnemyTarget(Me, attacker);
        Game->GiveThingBestEnemyTarget(attacker, Me);
        while (attacker.IsAlive() && IsDistanceBetweenThingsOver(Me, Game->GetHero(), 15.0f)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (Me.MsgIsHitBy("")) {
                if (IsActiveThreadTerminating())
                    return;
                Game->ModifyThingHealth(Me, 100.0f, false);
            }
            if (attacker.MsgIsHitBy("CorneredGuard")) {
                if (IsActiveThreadTerminating())
                    return;
                Game->ModifyThingHealth(attacker, 100.0f, false);
            }
        }
        if (IsActiveThreadTerminating())
            return;
        Game->DisplayQuestInfo(true);
        HealthBarID = Game->AddQuestInfoBarHealth(Me, CRGBColour(0, 255, 0, 255), "HUD_QUEST_ICON_GUARD", 1.0f);
        if (attacker.IsAlive()) {
            if (IsActiveThreadTerminating())
                return;
            long conversation = Game->AddNewConversation(Me, false, false);
            Game->AddLineToConversation(conversation, "TEXT_QST_045_GUARD_CALL_FOR_HELP", false, Me, CScriptThing());
        }
        AskedForHerosHelp = true;
        while (!attacker.IsDead()) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        Game->GiveHeroMorality(pGlobalScriptDef->MCC_SavedGuardMoralityGain);
        long conversation = Game->AddNewConversation(Me, false, false);
        Game->AddLineToConversation(conversation, "TEXT_QST_045_CORNERED_GUARD_THANKS", false, Me, CScriptThing());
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
