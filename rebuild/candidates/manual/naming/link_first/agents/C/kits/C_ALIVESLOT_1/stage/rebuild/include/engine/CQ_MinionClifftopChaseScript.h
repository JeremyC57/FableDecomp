#ifndef FABLE_ENGINE_CQ_MINIONCLIFFTOPCHASESCRIPT_H
#define FABLE_ENGINE_CQ_MINIONCLIFFTOPCHASESCRIPT_H
// Retail opt-in (chunk 787): NScript::CQ_MinionClifftopChaseScript, new header (no includer before chunk 787).
// Chunk 797: opt-in FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MAPKEEPER adds the CMapKeeper class (after the main class).
// Layout: Ego_r.pdb CQ_MinionClifftopChaseScript (struct_layouts_egor.tsv, 128 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48): bools +0x48..+0x4e, KilledGuardingMinions +0x50, RockTrollAppeared +0x54, MCC4Taken +0x55,
// MakeUniqueComment +0x58, MissionTimer +0x5c, MissionTimerID +0x60, ReasonForFailure +0x64, MinionCount +0x68 -- the offsets the
// landed Init 0x00DA3100 writes. Retail methods: Init 0x00DA3100, Main 0x00DA34B0 (slot 2), WatchForTermination 0x00DA3F40,
// ProcessMission 0x00DA8510 (both spawned by Main under their thread-name literals; Ego_r.pdb ?<Name>@CQ_MinionClifftopChaseScript@NScript@@QAEXXZ).
// Nested entity scripts: the twenty classes Main binds (Ego_r.pdb ?Alloc@<Class>@CQ_MinionClifftopChaseScript@NScript@@SI...; the
// binding-name literal is the class name less its `C`), forward-declared only.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, the one CLevelScriptBase instance in the Ego_r.pdb name set.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_MinionClifftopChaseScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_MinionClifftopChaseScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    virtual void RegisterMain();
    virtual void Main();                                                 // 0x00DA34B0
    virtual void Init();                                                 // 0x00DA3100
    void WatchForTermination();                                          // 0x00DA3F40
    void ProcessMission();                                               // 0x00DA8510
#ifdef FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDCOMMENT
    // NF186 opt-in (q6265, row 0x00DA8510 ProcessMission): Ego_r.pdb / FableWin.pdb
    //   ?GuardComment@CQ_MinionClifftopChaseScript@NScript@@QAEXVCCharString@@@Z (the landed self row 0x00DA8970 defines that leaf;
    //   ProcessMission passes the comment by value). Declaration only, no layout change.
    void GuardComment(CCharString comment);                              // 0x00DA8970
#endif
#ifdef FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29
    // Row 0x00DA71E0: Ego_r.pdb / FableWin.pdb ?GuardChatter@CQ_MinionClifftopChaseScript@NScript@@QAEXVCScriptThing@@@Z
    // (spawned per guard by value). Declaration only, no layout change.
    void GuardChatter(CScriptThing Guard);                               // 0x00DA71E0
#endif
    bool MapKeeperSaidDialog;                                            // +0x48
    bool MissionFailed;                                                  // +0x49
    bool MissionSucceeded;                                               // +0x4a
    bool QuestStartScreened;                                             // +0x4b
    bool KilledMinionFieldGenerator;                                     // +0x4c
    bool IsIntroCSFinished;                                              // +0x4d
    bool PointedToPrisonPath;                                            // +0x4e
    long KilledGuardingMinions;                                          // +0x50
    bool RockTrollAppeared;                                              // +0x54
    bool MCC4Taken;                                                      // +0x55
    CTimer MakeUniqueComment;                                            // +0x58
    CTimer MissionTimer;                                                 // +0x5c
    long MissionTimerID;                                                 // +0x60
    long ReasonForFailure;                                               // +0x64
    long MinionCount;                                                    // +0x68
    class CMapKeeper;                                                    // Alloc 0x00DA4250
    class CMinionEscort;                                                 // Alloc 0x00DA4490
    class CMinionEscortEnd;                                              // Alloc 0x00DA4690
    class CMinionWarningGuard;                                           // Alloc 0x00DA4920
    class CBalverineFightingGuard;                                       // Alloc 0x00DA4B80
    class CMagicBarrier;                                                 // Alloc 0x00DA4D40
    class CMagicBarrierGraveyard;                                        // Alloc 0x00DA53A0
    class CMinionSpawner;                                                // Alloc 0x00DA58B0
    class CMinionAttackingGuard;                                         // Alloc 0x00DA4A30
    class CMinionFieldGenerator;                                         // Alloc 0x00DA5B40
    class CCorneredGuard;                                                // Alloc 0x00DA5C90
    class CMinionTrollSummoner;                                          // Alloc 0x00DA5DA0
    class CRockTroll;                                                    // Alloc 0x00DA5E70
#ifdef FABLE_RETAIL_MINION_SPAWN_ADV_PASS32
    class CMinionSpawnAdv : public CEntityScriptBase {
    public:
        // Both original PDBs identify the factory, virtuals and member types.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        CQ_MinionClifftopChaseScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Main();
    };
#else
    class CMinionSpawnAdv;                                               // Alloc 0x00DA60A0
#endif
    class CM_Minion;                                                     // Alloc 0x00DA6170
    class CM_Guard;                                                      // Alloc 0x00DA6320
    class CGuardToLeadTheWay;                                            // Alloc 0x00DA6560
    class CM_NotThisWay;                                                 // Alloc 0x00DA6670
    class CGuardNotThisWay;                                              // Alloc 0x00DA6810
    class CInvisibleCage;                                                // Alloc 0x00DA57A0
};
}
FABLE_STATIC_ASSERT_AT(69, sizeof(NScript::CQ_MinionClifftopChaseScript) == 0x6c);
#if (defined(FABLE_RETAIL_MINION_LEAD_GUARD_PASS33) && defined(FABLE_RETAIL_MINION_LEAD_MAIN_PASS33)) || defined(FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDFIGHTERS)
// Inline-budget: the constructor emits the stored copy and argument cleanup as calls.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CQ_MinionClifftopChaseScript, CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CQ_MinionClifftopChaseScript* pclass,
    void (NScript::CQ_MinionClifftopChaseScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) { }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
#endif
#ifdef FABLE_RETAIL_MINION_LEAD_GUARD_PASS33
// Ego_r CGuardToLeadTheWay has ParentClass +14, PMasterData +18 and HealthBarID +1C.
namespace NScript {
class CQ_MinionClifftopChaseScript::CGuardToLeadTheWay : public CEntityScriptBase {
public:
#if defined(FABLE_RETAIL_MINION_LEAD_MAIN_PASS33) || defined(FABLE_RETAIL_MINION_LEAD_ALLOC_PASS33)
    // Inferred: FableWin module 23 marks Alloc 020722B0 and the ctor 02072370 inline.
    CGuardToLeadTheWay(CQ_MinionClifftopChaseScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent)
    {
        PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
    }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new CGuardToLeadTheWay(parent, data, me));
    }
#else
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript&, CScriptDataBase*, const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_MINION_LEAD_PARENT_PASS33
    // Inferred: FableWin module 23 at 020723C0 marks GetParentScript inline.
    virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
    virtual CScriptBase* GetParentScript() const;
#endif
protected:
    CQ_MinionClifftopChaseScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    long HealthBarID;
#ifdef FABLE_RETAIL_MINION_LEAD_INIT_PASS33
    // Inferred: FableWin module 23 at 020723E0 marks Init inline.
    virtual void Init()
    {
        Game.MiniMapAddMarker(Me, "HUD_ORB_GREEN_SMALL");
    }
#else
    virtual void Init();
#endif
#ifdef FABLE_RETAIL_MINION_LEAD_MAIN_PASS33
    // Inferred: FableWin register_scripts.obj at 02072470 marks Main inline.
    virtual void Main()
    {
        {
            CIsThingAlive alive(Me);
            SetPredicate(alive);
        }
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return;
        CScriptGameResourceObjectScriptedThingBase guard;
        Game.EntityAttachToScript(Me, Game.GetActiveQuestName());
        CScriptThing attacker = Game.GetNearestWithScriptName(Game.GetHero(), "MinionAttackingGuard");
        while (attacker.IsDead()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
            attacker = Game.GetNearestWithScriptName(Game.GetHero(), "MinionAttackingGuard");
            Game.Pause(0.5f);
        }
        if (IsActiveThreadTerminating()) return;
        if (attacker.IsAlive()) {
            if (IsActiveThreadTerminating()) return;
            Game.GiveThingBestEnemyTarget(Me, attacker);
            Game.GiveThingBestEnemyTarget(attacker, Me);
            while (attacker.IsAlive()) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return;
                if (Me.MsgIsHitBy("")) {
                    if (IsActiveThreadTerminating()) return;
                    Game.ModifyThingHealth(Me, 100.0f, false);
                }
            }
            if (IsActiveThreadTerminating()) return;
        }
        if (guard.IsValid()) guard.Release();
        while (!Game.StartScriptingEntity(Me, guard, SCRIPT_AI_PRIORITY_HIGH)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        if (!ParentClass.PointedToPrisonPath) {
            if (IsActiveThreadTerminating()) return;
            long conversation = Game.AddNewConversation(Me, false, false);
            Game.AddPersonToConversation(conversation, Game.GetHero());
    // Inline-budget: keep the temporary construction and release at 006E7B40 and 004AA840.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            Game.AddLineToConversation(conversation, "TEXT_QST_045_" + Me.GetDataString() + "_HINT_10",
                                       false, Me, CScriptThing());
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            ParentClass.PointedToPrisonPath = true;
        }
        guard.Release();
        Game.EntityFollowThing(Me, Game.GetHero(), 3.0f, true);
        Game.SetEntityAsRegionFollowing(Game.GetHero(), Me, true);
        Game.DisplayQuestInfo(true);
        HealthBarID = Game.AddQuestInfoBarHealth(Me, CRGBColour(0,255,0,255), "HUD_QUEST_ICON_GUARD", 1.0f);
        ParentClass.AddSpawnedFunction(
            new CSpawnedFunc1<CQ_MinionClifftopChaseScript, CScriptThing>(
                CCharString("ParentClass.") + CCharString("GuardChatter"),
                0, &ParentClass, &CQ_MinionClifftopChaseScript::GuardChatter, Me), CCharString(""));
        while (!ParentClass.MissionFailed && !ParentClass.MissionSucceeded) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return;
        }
        if (IsActiveThreadTerminating()) return;
        Game.RemoveThing(Me, false, true);
    }
#else
    virtual void Main();
#endif
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_MinionClifftopChaseScript::CGuardToLeadTheWay)==0x20);
#endif
#ifdef FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_GUARDFIGHTERS
// Opt-in (rows 0x00DA6D50 and 0x00DA7830): the two guards that fight a MinionAttackingGuard, from the class records of Ego_r.pdb and FableWin.pdb
// (0x24 bytes each; a reference as in the sibling entities). Class tables 0x012D7490 and 0x012D7580, slot 1 Main, slot 2 Init.
namespace NScript {
class CQ_MinionClifftopChaseScript::CBalverineFightingGuard : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript&, CScriptDataBase*, const CScriptThing&);   // 0x00DA4B80
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;                           // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    bool ExplainedAboutSummoning;                                        // +0x1c
    long HealthBarID;                                                    // +0x20
    virtual void Main();                                                 // 0x00DA6D50
    virtual void Init();
    virtual void OnInterrupted();
};
class CQ_MinionClifftopChaseScript::CCorneredGuard : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript&, CScriptDataBase*, const CScriptThing&);   // 0x00DA5C90
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;                           // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    bool AskedForHerosHelp;                                              // +0x1c
    long HealthBarID;                                                    // +0x20
    virtual void Main();                                                 // 0x00DA7830
    virtual void Init();
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_MinionClifftopChaseScript::CBalverineFightingGuard) == 0x24);
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_MinionClifftopChaseScript::CCorneredGuard) == 0x24);
#endif
#ifdef FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MAPKEEPER
// Opt-in (chunk 797): the CMapKeeper entity script (Ego_r.pdb CMapKeeper, 44 bytes: ParentClass +0x14, PMasterData +0x18,
// DoneIntro +0x1c, ImprisonedFX +0x20; the offsets the landed Init 0x00DA4350 / OnPredicateFail 0x00DA4300 use). Entity vtable
// 0x012D73E0 (stored by the landed Alloc 0x00DA4250): slot 1 Main 0x00DA91A0, slot 2 Init 0x00DA4350, slot 5 OnPredicateFail.
namespace NScript {
class CQ_MinionClifftopChaseScript::CMapKeeper : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript&, CScriptDataBase*, const CScriptThing&); // 0x00DA4250
    virtual CScriptBase* GetParentScript() const;                        // 0x00DA42F0
private:
    virtual void Main();                                                 // 0x00DA91A0
    virtual void Init();                                                 // 0x00DA4350
    virtual void OnPredicateFail();                                      // 0x00DA4300
protected:
    CQ_MinionClifftopChaseScript& ParentClass;                           // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    bool DoneIntro;                                                      // +0x1c
    CScriptThing ImprisonedFX;                                           // +0x20
};
}
FABLE_STATIC_ASSERT_AT(90, sizeof(NScript::CQ_MinionClifftopChaseScript::CMapKeeper) == 0x2c);
#endif

#ifdef FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CMinionFieldGenerator, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@; Ego_r.pdb layout, sizeof 0x20: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18, DoneIntro +0x1c). Main / Init / OnPredicateFail are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_MinionClifftopChaseScript::CMinionFieldGenerator : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR_CTOR
    // Opt-in (row 0x00DA5B40): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CMinionFieldGenerator@CQ_MinionClifftopChaseScript@NScript@@.
public:
    CMinionFieldGenerator(CQ_MinionClifftopChaseScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionClifftopChaseScript&, CScriptDataBase*, const CScriptThing&);   // 0x00DA5B40
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionClifftopChaseScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    bool DoneIntro;
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
};
}
FABLE_STATIC_ASSERT_AT(269, sizeof(NScript::CQ_MinionClifftopChaseScript::CMinionFieldGenerator) == 0x20);
#endif // FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_CMINIONFIELDGENERATOR
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_MINIONCLIFFTOPCHASESCRIPT_H
