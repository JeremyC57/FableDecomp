// NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner::Main() -- the bound prisoner on the Hanging Tree (good) quest: take scripted control, bind his hands and make him unpushable, wait for the party to be set up, then until the quest state reaches 7: in state 2 follow the bandit leader; in state 5 find the nearest REGION_EXIT_POINT and, when it is a real route, try to escape towards it (the leader shouts for the guards when he gets 12 units away, he dies and fails the mission on reaching the exit, and goes back to following the leader when the hero catches him); in any other state stand still; finally release him
// Leaf: ?Main@CHTG_Prisoner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ
// Inline-budget: `#pragma inline_depth(0)` round the definition of ~CIsThingAlive -- Fable.exe expands the filter's destructor behind SetPredicate (its table
//   store stands at 0x00D71B5E) and calls ~CScriptThing 0x004AA840 in it, at 0x00D71B62. VC7.1 has ~CScriptThing expanded in the destructor (84 bytes) and then calls it: score 78 against a limit of 74, 1,469 bytes for 1,453. The flag was tried first: with 202 values
//   of /d2inlT and /d2inlS the function is equal at T62 and T63 only, and there ??_GCScriptThing 0x004AB170 (87 bytes) gets 30: its ~CScriptThing, to be expanded, has the same score, 63, as
//   the one in ~CIsThingAlive, to be called. No value gives both.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D71B30, 1453 bytes (+ int3 padding), plain `ret`; entity-script vtable slot 1 (Main).
// Callees: CScriptThing copy 0x004ABE90 / dtor 0x004AA840 / operator= 0x008AB980, CBaseClass ctor 0x0099A2D0, RegisterFilter 0x00F35B10,
//   IsActiveThreadTerminating 0x00F35B30, CBaseIntelligentPointer ctor 0x0099A380, scripted-thing handle IsValid 0x00CD23B9 /
//   Release 0x00CD2770 / MoveToPosition 0x007E72F0 / FollowThing 0x007E7320 / ClearCommands 0x007E7360 / IsPerformingScriptTask
//   0x007E7450 / dtor 0x007E74D0, IsDistanceBetweenThingsUnder 0x00CBE2FF / Over 0x00CBE3EA / FadeOutAndKillEntity 0x00CBE716
//   (__fastcall), CCharString 0x0099EBF0 / 0x0099EAE0 / operator!= 0x0099E960 / operator= 0x0099EFE0; GameCalls slots 7, 8, 70,
//   81 GetNearestWithDefName, 364-366 conversations, 376 Pause, 494, 745. Globals: empty string 0x0143E8EC, zero vector 0x0143E8E0.
// Layout: Ego_r.pdb CHTG_Prisoner: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14 (CQ_HangingTreeGoodScript, the usual
//   0x14 quest-script shift: PartySuccessfullySetUp +0x49, MissionFailed +0x4b, BanditsFlee +0x57, PrisonerEscaping +0x58,
//   HTG_State +0x5c, Leader +0x68, ReasonForFailing +0x9c), PMasterData +0x18, ChopBlockMarker +0x1c, ReturningToParty +0x28,
//   GuardsCalledAfterMe +0x29.
// Naming wave 35: identity reg 00d6f592 "HTG_Prisoner" in 00d6f4b0; Alloc 00d71980; vtable 012d28a0 slot 1; PDB ?Main@CHTG_Prisoner@CQ_HangingTreeGoodScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CHTG_Prisoner::Main (wave3/labels_alloc.tsv); PDB ?Main@CHTG_Prisoner@CQ_HangingTreeGoodScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
// Name fix (agentNF26, 2026-11-12, FAM09 follow-up): 0x0143E8EC is CScriptThing::NullString (?NullString@CScriptThing@@1VCCharString@@A, the
//   engine/CScriptThing.h spelling; Ego_r.pdb + FableWin.pdb `dynamic initializer for 'CScriptThing::NullString'', initializer 0x01224C50 landed by agentFAM09); was g_EmptyString.
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
#define FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_PASS32
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33
#define FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
#include "engine/EScriptAIPriority.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/EScriptEntityMoveType.h"
#include "engine/fable_script_fade.h"
#include "engine/CQ_HangingTreeGoodScript.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CIsThingAlive.h"
inline CScriptThing::~CScriptThing() { }
inline CScriptThing::CScriptThing() { }
inline bool CScriptThing::IsAlive() const { return !PImp.IsNull() && PImp->IsAlive(); }
inline const C3DVector& CScriptThing::GetPos() const { if (PImp.IsNull()) return NullCoord; return PImp->GetPos(); }
#include "engine/fable_script_distance.h"

inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
// Fidelity: scaffolding, not retail. In Fable.exe's object other scripts used the handle before this Main; here this helper does.
namespace {
void UseScriptedThingHandle() { CScriptGameResourceObjectScriptedThingBase handle; }
}
// Fidelity: scaffolding, not retail. In Fable.exe's object an earlier script used the predicate before this one; here this helper does.
namespace {
void* MakePredicate(const CScriptThing& thing) { return new NScript::CIsThingAlive(thing); }
}
inline void NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptGameResourceObjectScriptedThingBase prisoner;
    if (prisoner.IsValid())
        prisoner.Release();
    while (!Game->StartScriptingEntity(Me, prisoner, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing exitPoint;
    Game->EntitySetAsHavingBoundHands(Me, true);
    Game->SetIsThingForcePushable(Me, false);
    while (!ParentClass.PartySuccessfullySetUp) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    while (ParentClass.HTG_State != 7) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        if (ParentClass.HTG_State == 2) {
            if (IsActiveThreadTerminating())
                return;
            prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
            while (ParentClass.HTG_State == 2) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        } else if (ParentClass.HTG_State == 5) {
            if (IsActiveThreadTerminating())
                return;
            exitPoint = Game->GetNearestWithDefName(Me, "REGION_EXIT_POINT");
            GuardsCalledAfterMe = false;
            prisoner.ClearCommands();
            if (exitPoint.IsAlive() && exitPoint.GetName() != "NoQuestRoute") {
                if (IsActiveThreadTerminating())
                    return;
                while (ParentClass.HTG_State == 5) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                    if (!GuardsCalledAfterMe && !ReturningToParty
                        && IsDistanceBetweenThingsOver(Me, ParentClass.Leader, 12.0f)) {
                        long conversation = Game->AddNewConversation(ParentClass.Leader, false, false);
                        Game->AddPersonToConversation(conversation, Game->GetHero());
                        Game->AddLineToConversation(conversation, "TEXT_QST_030_GUARD_PRISONER_ESCAPING", false, ParentClass.Leader, Game->GetHero());
                        GuardsCalledAfterMe = true;
                    } else if (!prisoner.IsPerformingScriptTask()) {
                        prisoner.MoveToPosition(exitPoint.GetPos(), 0.0f, ENTITY_MOVE_WALK, false, true);
                        ParentClass.PrisonerEscaping = true;
                        ReturningToParty = false;
                    } else if (IsDistanceBetweenThingsUnder(Me, exitPoint, 1.5f)) {
                        FadeOutAndKillEntity(Me, 0.5f, true, true);
                        ParentClass.BanditsFlee = true;
                        Game->Pause(10.0f);
                        ParentClass.ReasonForFailing = "TEXT_QST_030_FAILURE_PRISONER_ESCAPED";
                        ParentClass.MissionFailed = true;
                    } else {
                        bool closeToHero = IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 3.0f);
                        if (closeToHero && !ReturningToParty) {
                            prisoner.ClearCommands();
                            prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
                            if (GuardsCalledAfterMe) {
                                long conversation = Game->AddNewConversation(Me, false, false);
                                Game->AddLineToConversation(conversation, "TEXT_QST_030_PRISONER_RETURNING", false, Me, Game->GetHero());
                                GuardsCalledAfterMe = false;
                            }
                            ReturningToParty = true;
                            ParentClass.PrisonerEscaping = false;
                        } else if (ReturningToParty && IsDistanceBetweenThingsOver(Me, Game->GetHero(), 4.0f)) {
                            prisoner.ClearCommands();
                            ReturningToParty = false;
                        }
                    }
                }
                if (IsActiveThreadTerminating())
                    return;
                prisoner.ClearCommands();
            }
        } else {
            if (IsActiveThreadTerminating())
                return;
            prisoner.ClearCommands();
            while (ParentClass.HTG_State != 2 && ParentClass.HTG_State != 7) {
                Game->NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return;
            }
            if (IsActiveThreadTerminating())
                return;
        }
    }
    if (IsActiveThreadTerminating())
        return;
    prisoner.ClearCommands();
    if (prisoner.IsValid())
        prisoner.Release();
    for (;;) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
}

void* __cdecl operator new(unsigned int size);

inline NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner::CHTG_Prisoner(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
// Fidelity: scaffolding, not retail. Main is an inline function of its class (FableWin.pdb: a line of a header); this helper makes objects with the real constructor, so that the compiler
//   writes the class table and Main. In this file VC7.1 expands the constructor only in a loop; in Fable.exe Alloc 0x00D71980 expands it. Alloc stays declared:
//   its copy here would call the constructor, for which Fable.exe has no function.
namespace {
void MakeEntities(NScript::CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing* me, long count) { for (long i = 0; i < count; ++i) new NScript::CQ_HangingTreeGoodScript::CHTG_Prisoner(parent, data, me[i]); }
}
