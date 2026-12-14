#ifndef FABLE_ENGINE_CGLOBAL_GIVEHEROITEMSFROMREWARDCHESTSCRIPT_H
#define FABLE_ENGINE_CGLOBAL_GIVEHEROITEMSFROMREWARDCHESTSCRIPT_H
// NEW header (agent DEF63, 2026-12-09, run givechest; PRIORITY beh71 nb1, in the engine/CGlobal_ToggleTimeDisplayScript.h form): NScript::CGlobal_GiveHeroItemsFromRewardChestScript,
// the global "Global_GiveHeroItemsFromRewardChest" script (CScriptInfoManager::RegisterScripts 0x00CD52D0 registers its Alloc 0x00EEC750 under that name).
// PDB scope and base: namespace NScript, class key V, base CLevelScriptNoMasterBase in both Ego_r.pdb and FableWin.pdb (the first LF_BCLASS of the
// class's field list); Ego_r sizeof 88 = the base's (no members of its own): retail CScriptBase is 0x40 (Ego_r 0x54), so Game +0x40 (the base's
// member) and sizeof 0x44. Ego_r field list: the constructor, Alloc, RegisterMain, Init, Main, the compiler-generated destructor.
// Retail methods: the script vtable 0x012F5730 (stored by the Alloc 0x00EEC750 and the constructor copy 0x00EEC3E0, no RTTI): slot 0 the
// scalar deleting destructor 0x00EEC780 (the destructor is implicit), 1 RegisterMain 0x00EEC690, 2 Main 0x00EEC410, 3 Init 0x00EEC400,
// 4 OnPersist = CScriptBase's 0x00CBD4E0.
// The constructor is in the class, as the Alloc inlines it; a row that inlines it needs FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE (the
// base constructor in its class, R57-2). Its out-of-line copy 0x00EEC3E0 is pick-any.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CGlobal_GiveHeroItemsFromRewardChestScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "engine/CLevelScriptNoMasterBase.h"
class CGameScriptInterfaceBase;
class CScriptDataBase;
namespace NScript {
class CGlobal_GiveHeroItemsFromRewardChestScript : public CLevelScriptNoMasterBase {
public:
#if defined(FABLE_RETAIL_REWARD_CHEST_FACTORY_PASS33) || defined(FABLE_TEST_REWARD_CHEST_CTOR)
    // Inferred: FableWin module 23 marks the constructor, Alloc and Main inline.
#ifdef FABLE_TEST_REWARD_CHEST_CTOR
    CGlobal_GiveHeroItemsFromRewardChestScript(CGameScriptInterfaceBase& game);
#else
    CGlobal_GiveHeroItemsFromRewardChestScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}   // out-of-line copy 0x00EEC3E0
#endif
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase& game)
    {
        return new CGlobal_GiveHeroItemsFromRewardChestScript(game);
    }
#else
    CGlobal_GiveHeroItemsFromRewardChestScript(CGameScriptInterfaceBase& game) : CLevelScriptNoMasterBase(game) {}   // out-of-line copy 0x00EEC3E0
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00EEC750
#endif
    virtual void RegisterMain();                                         // 0x00EEC690 (slot 1)
#ifdef FABLE_RETAIL_REWARD_CHEST_FACTORY_PASS33
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        SetPredicate(NScript::CIsThingConscious(Game.GetHero()));
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        Game.SetQuestAsPersistent(Game.GetActiveQuestName(), false);
        bool rewardChest = false;
        CScriptThing target = Game.GetMostRecentValidUsedTarget();
        if (target.IsAlive()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (ScriptTextEquals(target.GetDefName(), "OBJECT_CHEST_REWARD_ON_DEATH")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                rewardChest = true;
            }
            Game.GiveHeroItemsFromContainer(target, false);
            Game.RemoveThing(target, false, true);
        }
        while (!Game.IsHeroControlledByPlayer()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (rewardChest) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (!Game.IsHeroChild()) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (Game.DisplayTutorial((ETutorialCategory)10)) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    while (!Game.MsgIsTutorialClickedPast()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
            }
        }
        Game.DeactivateQuestLater(Game.GetActiveQuestName(), 0);
    }
#else
    virtual void Main();                                                 // 0x00EEC410 (slot 2)
#endif
    virtual void Init();                                                 // 0x00EEC400 (slot 3)
};
}
FABLE_STATIC_ASSERT_AT(30, sizeof(NScript::CGlobal_GiveHeroItemsFromRewardChestScript) == 0x44);

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CGLOBAL_GIVEHEROITEMSFROMREWARDCHESTSCRIPT_H
