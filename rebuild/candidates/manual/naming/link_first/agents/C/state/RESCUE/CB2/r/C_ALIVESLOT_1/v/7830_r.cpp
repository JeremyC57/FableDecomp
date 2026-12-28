// NScript::CQ_MinionClifftopChaseScript::CCorneredGuard::Main() -- the cornered guard: register the alive filter, find the nearest MinionAttackingGuard, set the two fighting each other, then (once) heal whichever of the two is hit while the attacker lives and the hero is still over 15 units away, show the guard's health bar, call for help if the attacker still lives, wait for it to die, reward morality, thank the hero and follow him; finally spawn the parent's GuardChatter on Me, wait for the mission to end and remove Me
// Leaf: ?Main@CCorneredGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: a declaration-only CCountedPointer<T> declared before it (the row keeps its own CCPPointerInfo).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA7830, length 1280 bytes, plain `ret`. Sibling of
//   CBalverineFightingGuard::Main 0x00DA6D50 (same TU family, same model).
// Callees: as 0x00DA6D50, plus IsDistanceBetweenThingsOver @ 0x00CBE3EA (`__fastcall`), CScriptThing::IsAlive @ 0x004AB130
//   (inlined in the first wait, a direct call at the call-for-help test, virtual in the last wait), CScriptThing slot 21
//   MsgIsHitBy (inlined on the local attacker, virtual on Me) and CGameScriptInterface slot 265 ModifyThingHealth.
// Literals: "MinionAttackingGuard" 0x012D7274, "" 0x0122D70E, "CorneredGuard" 0x012D724C, "HUD_QUEST_ICON_GUARD"
//   0x012D2B54, "TEXT_QST_045_GUARD_CALL_FOR_HELP" 0x012D7814, "TEXT_QST_045_CORNERED_GUARD_THANKS" 0x012D77F0,
//   "ParentClass." 0x012C9934, "GuardChatter" 0x012D7738. pGlobalScriptDef 0x0143E90C (+0xd50 the rescue morality).
// Layout: Ego_r.pdb CCorneredGuard (36 bytes): entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData
//   +0x18, AskedForHerosHelp +0x1c, HealthBarID +0x20; CQ_MinionClifftopChaseScript retail = PDB - 0x14.
// Shape: the 0x00DA6D50 model (inline copy of a non-const thing for the by-value spawn argument, out-of-line const copy
//   for the filter and the functor member; the last wait calls IsAlive through a reference so it stays virtual).
// Naming wave 35: identity reg 00da38f8 "CorneredGuard" in 00da34b0; Alloc 00da5c90; vtable 012d7580 slot 1; PDB ?Main@CCorneredGuard@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CCorneredGuard::Main (wave3/labels_alloc.tsv); PDB ?Main@CCorneredGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CCorneredGuard@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_MinionClifftopChaseScript moved into NScript); same bytes.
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
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline bool CScriptThing::IsDead() const { return !IsAlive(); }
inline bool CScriptThing::MsgIsHitBy(const CCharString& name) const { if (PImp.IsNull()) return false; return PImp->MsgIsHitBy(name); }
#pragma inline_depth(0)
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing)
    :
#pragma inline_depth()
    CPredicateBase(),
#pragma inline_depth(0)
    Thing(thing)
{ }
#pragma inline_depth()
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CQ_MinionClifftopChaseScript.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#pragma inline_depth(0)
template<> inline CSpawnedFunc1<NScript::CQ_MinionClifftopChaseScript, CScriptThing>::CSpawnedFunc1(const CCharString& name, unsigned long id,
    NScript::CQ_MinionClifftopChaseScript* pclass, void (NScript::CQ_MinionClifftopChaseScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name, id), Func(func), PClass(pclass), Par1(par1) { }
#pragma inline_depth()
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
bool FABLE_FASTCALL IsDistanceBetweenThingsOver(const CScriptThing& a, const CScriptThing& b, float distance);
namespace NScript {
class CQ_MinionClifftopChaseScript::CCorneredGuard : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;   // +0x18
private:
    bool AskedForHerosHelp;   // +0x1c
    long HealthBarID;   // +0x20
    virtual void Main();
};
}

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
