// NScript::CQ_MinionClifftopChaseScript::CMinionWarningGuard::Main() -- the minion-chase warning guard: alive filter on Me, take scripted control of Me (priority 4),
// Leaf: ?Main@CMinionWarningGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members References->RefCount are the header CCPPointerInfo's (same offsets).
//   wait for BowerstoneJail to load; the first time play the "CS_MINIONCHASE_INTRO" cut-scene with the hero and Me cast; set
//   the quest card objective, kick off the quest start screen once, release Me, have Me follow the hero (region following
//   too), show Me's health bar, spawn the parent's GuardChatter on Me, wait for the mission to end and remove Me
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: a declaration-only CCountedPointer<T> declared before it (the row keeps its own CCPPointerInfo).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DA9C70, 1509 bytes, plain `ret`, no EH frame.
// Callees: CIsThingAlive out-of-line dtor 0x00E241B0, CScriptThing copy 0x004ABE90 / dtor 0x004AA840, RegisterFilter
//   0x00F35B10, IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, scripted-thing handle
//   out-of-line ctor 0x007E72A0 / IsValid 0x00CD23B9 / Release 0x00CD2770 / dtor 0x007E74D0 / operator= 0x008ABD10, cast map
//   0x00CDBF70 / 0x00CDBFB0 / operator[] 0x00CD3D2E, movie 0x006E7B60 / 0x006E7B80, RunCutsceneMacro 0x00CBFB7D, CCharString
//   0x0099EBF0 / 0x0099EAE0 / operator+ 0x0099F570, operator new 0x00BFEA1A, CSpawnedFuncBase 0x00CDD450, AddSpawnedFunction
//   0x00CB7E50; GameCalls slots 7, 8, 12 IsRegionLoaded, 70, 108, 229, 296 SetQuestCardObjective, 309 KickOffQuestStartScreen,
//   321, 325, 370, 371, 379, 480, 655 GetActiveQuestName.
// Data: "BowerstoneJail" 0x012C7788, "HERO" 0x01255174, "GUARD" 0x012CB384, "" 0x0122D70E, "CS_MINIONCHASE_INTRO" 0x012D79A0,
//   "BowerstoneSlums" 0x012CB55C, "DesertedFarm" 0x012C7778, "TEXT_QUEST_MINION_CLIFFTOP_CHASE_OBJECTIVE_02" 0x012D7970,
//   "HUD_QUEST_ICON_GUARD" 0x012D2B54, "ParentClass." 0x012C9934, "GuardChatter" 0x012D7738.
// Layout: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_MinionClifftopChaseScript, retail = PDB - 0x14),
//   PMasterData +0x18, HealthBarID +0x1c.
// Shape: the landed CCorneredGuard::Main 0x00DA7830 model (same TU and parent) plus the CDF_ShineLight handle classes; unlike
//   CCorneredGuard the spawn argument Me goes through the out-of-line const copy 0x004ABE90 (no non-const inline copy ctor),
//   and the hero handle's ctor stays out of line by VC7.1's per-site frequency rule (docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Naming wave 35: identity reg 00da3628 "MinionWarningGuard" in 00da34b0; Alloc 00da4920; vtable 012d7458 slot 1; PDB ?Main@CMinionWarningGuard@CQ_MinionClifftopChaseScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CMinionWarningGuard::Main (wave3/labels_alloc.tsv); PDB ?Main@CMinionWarningGuard@CQ_MinionClifftopChaseScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CMinionWarningGuard@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CQ_MinionClifftopChaseScript moved into NScript); same bytes.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_FORCEINLINE_CTOR
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_ASSIGN
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_CTOR
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_OUTOFLINE_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CRGBColour.h"
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc1.h"
#include "engine/CWideScreenMagicPauseEntities.h"
#include "engine/CScriptGameResourceObjectMovieBase.h"
#include "engine/fable_script_cutscene.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#include "engine/CQ_MinionClifftopChaseScript.h"
#undef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
namespace NScript {
class CQ_MinionClifftopChaseScript::CMinionWarningGuard : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;   // +0x14
    CQ_SunnyvaleMasterData* PMasterData;   // +0x18
private:
    long HealthBarID;   // +0x1c
    virtual void Init();
    virtual void Main();
};
}

void NScript::CQ_MinionClifftopChaseScript::CMinionWarningGuard::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase guard;
    if (guard.IsValid())
        guard.Release();
    while (!Game->StartScriptingEntity(Me, guard, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (!Game->IsRegionLoaded("BowerstoneJail")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (!ParentClass.IsIntroCSFinished) {
        if (IsActiveThreadTerminating())
            return;
        CScriptGameResourceObjectScriptedThingBase hero;
        if (hero.IsValid())
            hero.Release();
        while (!Game->StartScriptingEntity(Game->GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
        cast["HERO"] = hero;
        cast["GUARD"] = guard;
        CScriptGameResourceObjectMovieBase movie;
        Game->StartMovieSequence("", movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
        Game->FixMovieSequenceCamera(true);
        RunCutsceneMacro("CS_MINIONCHASE_INTRO", cast, 0, 0, false, true);
        Game->FixMovieSequenceCamera(false);
        ParentClass.IsIntroCSFinished = true;
    }
    Game->SetQuestCardObjective(Game->GetActiveQuestName(), "TEXT_QUEST_MINION_CLIFFTOP_CHASE_OBJECTIVE_02", "DesertedFarm", "BowerstoneSlums");
    if (!ParentClass.QuestStartScreened) {
        if (IsActiveThreadTerminating())
            return;
        Game->KickOffQuestStartScreen(Game->GetActiveQuestName(), true, false);
        ParentClass.QuestStartScreened = true;
    }
    guard.Release();
    Game->EntityFollowThing(Me, Game->GetHero(), 1.0f, true);
    Game->SetEntityAsRegionFollowing(Game->GetHero(), Me, true);
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->DisplayQuestInfo(true);
    HealthBarID = Game->AddQuestInfoBarHealth(Me, CRGBColour(0, 255, 0, 255), "HUD_QUEST_ICON_GUARD", 1.0f);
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
