// NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose::Main() -- the Travelling Heroes guild-rose trigger: register an alive filter over Me, wait one frame, make Me persistent and, past gameflow position 200 with the hero within 20 units, hand "CS_TRAVHERO_ROSEQUEST" to the parent script, take the quest card "DUMMY_QUEST_2" from the guild and remove Me
// Leaf: ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE3EE0, 224 bytes. __fastcall, `ret`. Vtable 0x012F42EC slot 1 (entity-script contract).
// Callees: CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90 (the filter's member; its vtable 0x012C32F0 stored
//          first); CEntityScriptBase::SetPredicate 0x00F35B10 (landed also as RegisterFilter; manifest "CWorldMap::
//          AllocateMapThingUID" is propagated); CIsThingAlive::~CIsThingAlive 0x00E241B0;
//          CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30 (landed also as IsDone; manifest label propagated);
//          IsDistanceBetweenThingsUnder(const CScriptThing&, const CScriptThing&, float) 0x00CBE2FF (`__fastcall`);
//          CV_TravellingHeroesScript member 0x00EE2DB0 taking one CCharString by value (manifest "CV_ExposeMayorScript::
//          PlayCutscene" is propagated); CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0; game interface
//          slots 7 NewScriptFrame (+0x1c), 477 SetThingPersistent (+0x774), 70 GetHero (+0x118), 293 RemoveQuestCardFromGuild (+0x494), 108 RemoveThing (+0x1b0). Literals "CS_TRAVHERO_ROSEQUEST"
//          0x012F4688, "DUMMY_QUEST_2" 0x012C59A0.
// Shape: the filter is a scoped frame object; Me's address stays in edi; the 20.0f pushed before the slot-70 virtual call
//        is the third argument of the following `__fastcall` (slot 70 takes nothing and returns the hero's script thing);
//        the by-value CCharString argument is constructed straight in its argument slot (`push ecx ; mov ecx,esp`), the quest
//        name is a named local in its own block, destroyed right after the slot-293 call (at function scope the lane sinks
//        its destructor below the slot-108 call).
// Layout: Ego_r.pdb CTH_Trigger_Guild_Rose (28 bytes): CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}, ParentClass
//         +0x14 (CV_TravellingHeroesScript*), PMasterData +0x18 (CQ_SunnyvaleMasterData*: PostSavePosition +4).
// Naming wave 35: identity reg 00edf081 "TH_Trigger_Guild_Rose" in 00eded10; Alloc 00ee04d0; vtable 012f42e8 slot 1; PDB ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTH_Trigger_Guild_Rose::Main (wave3/labels_alloc.tsv); PDB ?Main@CTH_Trigger_Guild_Rose@CV_TravellingHeroesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTH_Trigger_Guild_Rose@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CV_TravellingHeroesScript moved into NScript); same bytes. Also: callee 0x00EE2DB0 respelled PlayCutscene (PDB ?PlayCutscene@...; catalog label; was OnRoseQuestCutscene_00ee2db0).
// Model: the master data and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTH_TRIGGER_GUILD_ROSE_OVERRIDES
#define FABLE_RETAIL_CV_TRAVELLINGHEROESSCRIPT_THUNDER
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CIsThingAlive.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CV_TravellingHeroesScript.h"
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
using NScript::CIsThingAlive;

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
// Inline-budget: inline_depth(0) at the end of the predicate's block: Fable.exe calls ~CIsThingAlive there (0x00E241B0). In its object the destructor stood compiled since CTraderToEscort::Main 0x00E20600, too large to be expanded; in this small file it does not.
inline void NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingPersistent(Me, true);
    if (PMasterData->PostSavePosition > EGP_WASP_BOSS) {
        if (IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 20.0f)) {
            if (!IsActiveThreadTerminating()) {
                ParentClass.PlayCutscene(CCharString("CS_TRAVHERO_ROSEQUEST", -1));
                {
                    CCharString questName("DUMMY_QUEST_2", -1);
                    Game->RemoveQuestCardFromGuild(questName);
                }
                Game->RemoveThing(Me, false, true);
            }
        }
    }
}

// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes an object, so that the compiler writes the class table and Main.
namespace {
void* MakeEntity(const NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose& other) { return new NScript::CV_TravellingHeroesScript::CTH_Trigger_Guild_Rose(other); }
}
