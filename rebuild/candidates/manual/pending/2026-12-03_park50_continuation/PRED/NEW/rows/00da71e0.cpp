// NScript::CQ_MinionClifftopChaseScript::GuardChatter(CScriptThing Guard) -- the spawned per-guard chatter loop: predicate "Guard is
// alive", then once per frame compares the guard's AI state group with the previous frame's and speaks a following / attack line on a
// change (10-frame cooldown), a hurt line under 18 health (12-frame cooldown, +2 on the quest's unique-comment timer) or a chatter /
// taunt line when the 25-frame unique-comment timer runs out.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DA71E0, 1549 bytes, thiscall, `ret 0Ch` (the by-value CScriptThing).
// Identity: Ego_r.pdb + FableWin.pdb ?GuardChatter@CQ_MinionClifftopChaseScript@NScript@@QAEXVCScriptThing@@@Z (agree_pdb; bound by
//   0x00DA6D50's spawn and called through CSpawnedFunc1<CQ_MinionClifftopChaseScript,CScriptThing>::SuspendableProcess 0x00DA77F0).
// Source: account B park50 (pass29 GuardChatter); P50PRED moved the CTimer / CScriptThing / CIsThingAlive member bodies out of the row
//   into add-only engine-header opt-ins under FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 (R-WM4SPELL-2), and the GuardChatter
//   declaration and the EAIStateGroupType enumerators into engine headers (no private overlay).
// Pick-any: the object emits ??_GCIsThingAlive@NScript@@UAEPAXI@Z (46 bytes) where retail 0x00CDF160 is 45 bytes (compiler-generated
//   scalar deleting destructor; landed owner 0x00CDF160 is pick-any; R-LINKORDER-1 debt, see DEBT.tsv). Every leaf-referenced copy and
//   ~CIsThingAlive (84 bytes, 0x00E241B0) read EQ.
// Leaf: ?GuardChatter@CQ_MinionClifftopChaseScript@NScript@@QAEXVCScriptThing@@@Z
// Flags: /O2 /Oy /d2inlS64
// Inline-budget: the loop exit expands the Guard destructor, while the nested dialogue exits call it.
#define FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CISTHINGALIVE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CTIMER_ORIGINAL_ACCESS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/TRetVoid.h"
#include "engine/CQ_MinionClifftopChaseScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CIsThingAlive.h"
void NScript::CQ_MinionClifftopChaseScript::GuardChatter(CScriptThing Guard)
{
    TRetVoid _Fail_Val;
#ifdef _MSC_VER
#pragma inline_depth(1)
#endif
    SetPredicate(CIsThingAlive(Guard));
#ifdef _MSC_VER
#pragma inline_depth()
#endif
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    {
    CTimer RegulateFollowStateComment;
    RegulateFollowStateComment = 0;
    long PreviousAIState = AI_STATE_NONE;
    long CurrentAIState = Guard.GetCurrentStateGroupType();
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            break;
        if (CurrentAIState != PreviousAIState) {
            if (IsActiveThreadTerminating())
                goto terminated;
            MakeUniqueComment = 25;
            if (RegulateFollowStateComment == 0) {
                if (IsActiveThreadTerminating())
                    goto terminated;
                if (CurrentAIState == AI_STATE_FOLLOWING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_SCR_MCC_GUARD_FOLLOWING", false, Guard, Game.GetHero());
                    RegulateFollowStateComment = 10;
                } else if (CurrentAIState == AI_STATE_FIGHTING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_SCR_MCC_GUARD_ATTACK", false, Guard, Game.GetHero());
                    RegulateFollowStateComment = 10;
                }
            }
        } else {
            if (IsActiveThreadTerminating())
                goto terminated;
            if (RegulateFollowStateComment == 0 && Game.GetHealth(Guard) < 18.0f) {
                if (IsActiveThreadTerminating())
                    goto terminated;
                long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_045_" + Guard.GetDataString() + "_HURT", false, Guard, Game.GetHero());
                RegulateFollowStateComment = 12;
                MakeUniqueComment = MakeUniqueComment.GetTime() + 2;
            } else if (MakeUniqueComment == 0) {
                if (IsActiveThreadTerminating())
                    goto terminated;
                if (CurrentAIState == AI_STATE_FOLLOWING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_045_" + Guard.GetDataString() + "_CHATTER", false, Guard, Game.GetHero());
                } else if (CurrentAIState == AI_STATE_FIGHTING) {
                    if (IsActiveThreadTerminating())
                    {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                        return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                    }
                    long HLStyleConversationIndex = Game.AddNewConversation(Guard, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_045_" + Guard.GetDataString() + "_TAUNT", false, Guard, Game.GetHero());
                }
                MakeUniqueComment = 25;
            }
        }
        PreviousAIState = CurrentAIState;
        CurrentAIState = Guard.GetCurrentStateGroupType();
    }
    return _Fail_Val.Return();
    }
terminated:
    
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif

}
