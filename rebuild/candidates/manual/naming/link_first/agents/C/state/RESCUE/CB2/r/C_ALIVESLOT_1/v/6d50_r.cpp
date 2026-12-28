// NScript::CQ_MinionClifftopChaseScript::CBalverineFightingGuard::Main() -- the guard fighting the balverines: register the alive filter, find the nearest MinionAttackingGuard, set the two fighting each other, then (once) wait for the quest start screen, show the guard's health bar, wait for the hero to come close, speak, wait for the attacker to die, reward morality, thank the hero and follow him; finally spawn the parent's GuardChatter on Me, wait for the mission to end and remove Me
// Leaf: ?Main@CBalverineFightingGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: a declaration-only CCountedPointer<T> declared before it (the row keeps its own CCPPointerInfo).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA6D50, length 1168 bytes, plain `ret`.
// Callees: CScriptThing(const CScriptThing&) @ 0x004ABE90 (out of line in the filter and in the spawned functor's member),
//   ~CScriptThing @ 0x004AA840, CScriptThing() @ 0x006E7B40, the filter registration @ 0x00F35B10,
//   IsActiveThreadTerminating @ 0x00F35B30, IsDistanceBetweenThingsUnder @ 0x00CBE2FF (`__fastcall`), CCharString(const
//   char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, operator+(const CCharString&, const CCharString&) @ 0x0099F570
//   (`__fastcall`, hidden result), operator new @ 0x00BFEA1A, CSpawnedFuncBase ctor @ 0x00CDD450 (CSpawnedFunc1 vtable
//   0x012D771C), CScriptBase::AddSpawnedFunction @ 0x00CB7E50, CQ_MinionClifftopChaseScript::GuardChatter @ 0x00DA71E0.
//   CGameScriptInterface slots 7 NewScriptFrame, 70 GetHero, 77 GetNearestWithScriptName, 108 RemoveThing, 156
//   GiveHeroMorality, 229 EntityFollowThing, 321 DisplayQuestInfo, 325 AddQuestInfoBarHealth, 364 AddNewConversation,
//   366 AddLineToConversation, 451 GiveThingBestEnemyTarget, 480 SetEntityAsRegionFollowing; CScriptThing slot 75 IsAlive.
// Literals: "MinionAttackingGuard" 0x012D7274, "HUD_QUEST_ICON_GUARD" 0x012D2B54, "TEXT_QST_045_GUARD_SO_POWERFUL"
//   0x012D7764, "TEXT_QST_045_GUARD_THANKS" 0x012D7748, "ParentClass." 0x012C9934, "GuardChatter" 0x012D7738, ""
//   0x0122D70E. Globals: pGlobalScriptDef 0x0143E90C (+0xd44 the guard talk distance, +0xd50 the rescue morality).
// Layout: Ego_r.pdb CBalverineFightingGuard (36 bytes): entity-script base {vptr, Game +4, Me +8}, ParentClass +0x14,
//   PMasterData +0x18, ExplainedAboutSummoning +0x1c, HealthBarID +0x20. CQ_MinionClifftopChaseScript is retail = PDB -
//   0x14: MissionFailed +0x49, MissionSucceeded +0x4a, QuestStartScreened +0x4b.
// Shape: the landed entity-script filter idiom; the spawned functor (0x48 bytes) takes Me by value: the argument copy
//   is the inline CScriptThing copy, the member copy inside the inlined functor ctor is the out-of-line 0x004ABE90 (inline
//   depth 1 around the statement); the new-expression's name temporaries are conditional (flags 7).
// Naming wave 35: identity reg 00da368c "BalverineFightingGuard" in 00da34b0; Alloc 00da4b80; vtable 012d7490 slot 1; PDB ?Main@CBalverineFightingGuard@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBalverineFightingGuard::Main (wave3/labels_alloc.tsv); PDB ?Main@CBalverineFightingGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBalverineFightingGuard@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_MinionClifftopChaseScript moved into NScript); same bytes.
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
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);
namespace NScript {
class CQ_MinionClifftopChaseScript::CBalverineFightingGuard : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;   // +0x18
private:
    bool ExplainedAboutSummoning;   // +0x1c
    long HealthBarID;   // +0x20
    virtual void Main();
};
}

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
