#ifndef FABLE_ENGINE_CQ_HANGINGTREEEVILSCRIPT_H
#define FABLE_ENGINE_CQ_HANGINGTREEEVILSCRIPT_H
// NScript::CQ_HangingTreeEvilScript (chunk 744): Ego_r.pdb field order and names (struct_layouts_egor.tsv, 0xF0 bytes), retail
// offsets = PDB - 0x14 (retail CLevelScriptBase is 0x48) with 12-byte STLport vectors: retail size 0xD0 (factory 0x00D6ED10
// `push 0D0h`; ctor 0x00D68F00 builds ReasonForFailing +0x5c, the four CScriptThing members, MissionTimer +0xa4, CurrentLevel
// +0xa8 and the three vectors +0xac/+0xb8/+0xc4). Vtable 0x012D1F98: ~ 0x00D6ED40, RegisterMain 0x00D69390, Main 0x00D69480,
// Init 0x00D68FF0, OnPersist 0x00D69450. Retail fields read by the landed rows: MissionSucceeded +0x4c, MissionFailed +0x4d
// (Main 0x00D69480), HTE_State +0x60, MissionTimer +0xa4 (DoMission 0x00D6BFA0).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> as the sibling CQ_HangingTreeGoodScript (Game +0x40, MasterScriptData +0x44,
// stored by the ctor); the master-data type is the Good script's (CQ_SunnyvaleMasterData carries HangingTreeBanditKilled /
// HangingTreeGuardKilled) -- the argument type does not reach any mangled name used here.
// Nested entity scripts: the eight bound by Main (FableWin/Ego_r ?Alloc@CHTE_*@CQ_HangingTreeEvilScript@NScript@@SI...), with
// their retail Alloc addresses (the binding's ClassAllocFunc stores in Main 0x00D69480).
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
#include "fable_string.h"
#include "engine/CScriptThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HangingTreeEvilScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HangingTreeEvilScript(CScriptDataBase*, CGameScriptInterfaceBase&);   // 0x00D68F00
#if defined(FABLE_RETAIL_CQ_HANGINGTREEEVIL_DTOR_DECL) || defined(FABLE_RETAIL_CQ_HANGINGTREEEVIL_EMIT_VFTABLE)
    virtual ~CQ_HangingTreeEvilScript();                                 // 0x00D6ED60. Opt-in (rows 0x00D68F00 0x00D6ED40, default off): declared only, so that the row holds no copy of its own.
#endif
#ifdef FABLE_RETAIL_CQ_HANGINGTREEEVIL_EMIT_VFTABLE
    // Opt-in (row 0x00D6ED40, the deleting destructor; default off), as in engine/CQ_HeroSoulsBriarScript.h. Fidelity: scaffolding, not retail -- a constructor without a
    // retail counterpart, so that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CQ_HangingTreeEvilScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
#endif
    virtual void RegisterMain();                                         // slot 1 0x00D69390
    virtual void Main();                                                 // slot 2 0x00D69480
    virtual void Init();                                                 // slot 3 0x00D68FF0
    virtual void OnPersist(CPersistContext&);                            // slot 4 0x00D69450
    void BanditYells();                                                  // 0x00D69CD0
    void CleanUp();                                                      // 0x00D6B720
    void DoMission();                                                    // 0x00D6BFA0
#ifdef FABLE_RETAIL_CQ_HANGINGTREEEVIL_WATCHFORMISSIONEND
    // Agent T1B1 (tier 1b): Ego_r.pdb + FableWin.pdb ?WatchForMissionEnd@CQ_HangingTreeEvilScript@NScript@@QAEXXZ. Declaration only.
    void WatchForMissionEnd();                                            // 0x00D6C3A0
#endif
#ifdef FABLE_RETAIL_CQ_HANGINGTREEEVIL_CHECKBANDITFOLLOWSTATUS
    // Row 0x00D6C830 (hand3c2; Ego_r.pdb + FableWin.pdb ?CheckBanditFollowStatus@CQ_HangingTreeEvilScript@NScript@@QAEXXZ). Declaration only.
    void CheckBanditFollowStatus();                                      // 0x00D6C830
#endif
#ifdef FABLE_RETAIL_CQ_HANGINGTREEEVIL_CONCLUSION
    // Row 0x00D6D670 (Ego_r.pdb + FableWin.pdb ?Conclusion@CQ_HangingTreeEvilScript@NScript@@QAEXXZ).
    void Conclusion();                                                   // 0x00D6D670
#endif
#ifdef FABLE_RETAIL_CQ_HANGINGTREEEVIL_INTRODUCTION
    // Row 0x00D6D080 (B12A; Ego_r.pdb + FableWin.pdb ?Introduction@CQ_HangingTreeEvilScript@NScript@@QAEXXZ; only caller DoMission 0x00D6C1F8). Declaration only.
    void Introduction();                                                 // 0x00D6D080
#endif
    bool IntroCutscenePlayed;                                            // +0x48
    bool BanditsStarted;                                                 // +0x49
    bool BanditKilled;                                                   // +0x4a
    bool PartySuccessfullySetUp;                                         // +0x4b
    bool MissionSucceeded;                                               // +0x4c
    bool MissionFailed;                                                  // +0x4d
    bool BanditsLeftRegion;                                              // +0x4e
    bool SpawnHere;                                                      // +0x4f
    bool AtWayPoint;                                                     // +0x50
    bool SwitchingRegions;                                               // +0x51
    bool RemoveBandits;                                                  // +0x52
    bool AllEnemiesDead;                                                 // +0x53
    bool QuestStartScreenShown;                                          // +0x54
    bool BanditYelledRecently;                                           // +0x55
    bool ExecutionerInterrupted;                                         // +0x56
    bool AudienceLeggit;                                                 // +0x57
    bool ShouldFollowHero;                                               // +0x58
    CCharString ReasonForFailing;                                        // +0x5c
    long HTE_State;                                                      // +0x60
    long CurrentBandits;                                                 // +0x64
    long BanditsAtNextRegion;                                            // +0x68
    long TimerGUIIndex;                                                  // +0x6c
    long CarryOverGuards;                                                // +0x70
    CScriptThing Executioner;                                            // +0x74
    CScriptThing Prisoner;                                               // +0x80
    CScriptThing PartySpawnPoint;                                        // +0x8c
    CScriptThing BanditExitPoint;                                        // +0x98
    CTimer MissionTimer;                                                 // +0xa4
    CCharString CurrentLevel;                                            // +0xa8
    std::vector<CScriptThing,std::allocator<CScriptThing> > CurrentEnemyVector;    // +0xac
    std::vector<CScriptThing,std::allocator<CScriptThing> > CurrentBanditVector;   // +0xb8
    std::vector<CCharString,std::allocator<CCharString> > AreasSpawnedIn;          // +0xc4
#ifdef FABLE_RETAIL_HANGING_TREE_EVIL_AMBUSH_POINT
    void SpawnEnemies(const C3DVector&, CCharString, long);
    class CHTE_AmbushPoint : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_AMBUSH_WAIT_PASS33
        CHTE_AmbushPoint(CQ_HangingTreeEvilScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
        }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
            CQ_HangingTreeEvilScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CHTE_AmbushPoint(parent, data, me));
        }
        virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&, CScriptDataBase*, const CScriptThing&);
#ifdef FABLE_RETAIL_AMBUSH_POINT_VIRTUALS_PASS33
        // FableWin 0377DEF0 and 0377DF40, retail factory 00D69D50.
        CHTE_AmbushPoint(CQ_HangingTreeEvilScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
#endif
#endif
    protected:
        CQ_HangingTreeEvilScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
#ifdef FABLE_RETAIL_AMBUSH_WAIT_PASS33
        virtual void Init() {}
        // Inferred: the PDBs mark Main inline in this script header at lines 849-857.
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 35.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) {
#if defined(_MSC_VER) && !defined(_DEBUG) && !defined(FABLE_PORTABLE)
                // Inferred: dead conditional temporary -- the unused flag survives at entry.
                return true ? _Fail_Val.Return() : void(Me.GetDataString());
#else
                return _Fail_Val.Return();
#endif
            }
            ParentClass.SpawnEnemies(Me.GetPos(), Me.GetDataString(), 2);
            ParentClass.SpawnEnemies(Me.GetPos(), "CREATURE_BS_GUARD_CROSSBOW", 1);
            Game.RemoveThing(Me, false, true);
        }
#else
#ifdef FABLE_RETAIL_AMBUSH_POINT_VIRTUALS_PASS33
        virtual void Init(); // FableWin 0377DF60
#endif
        virtual void Main();
#endif
    };
#else
    class CHTE_AmbushPoint : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D69D50
#endif
#ifdef FABLE_RETAIL_HANGING_TREE_EVIL_ASSAULT_GUARD_ONE
    // Opt-in (row 0x00D6AEA0), off by default: Ego_r.pdb CHTE_AssaultGuard (0x1c bytes); vtable 0x012D223C, slot 1 Main, private in Ego_r.pdb and FableWin.pdb. Declarations only.
    class CHTE_AssaultGuard : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&);   // Alloc 0x00D6AD70
        virtual CScriptBase* GetParentScript() const;                    // slot 3
        CQ_HangingTreeEvilScript* ParentClass;                           // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        virtual void Main();                                             // slot 1 0x00D6AEA0
    };
#endif
#ifndef FABLE_RETAIL_HANGING_TREE_EVIL_ASSAULT_GUARD_ONE
    class CHTE_AssaultGuard : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D6AD70
#endif
    // Retail layout (chunk 781): Ego_r.pdb CHTE_FreedomFighter (struct_layouts_egor.tsv, 0x20 bytes: ParentClass +0x14,
    // PMasterData +0x18, HeroHitMe +0x1c; factory 0x00D6A3D0 `push 20h`); vtable 0x012D2170 [~ 0x00D6A540, Main 0x00D6A560,
    // Init 0x00D6A480, GetParentScript 0x00D6A470, 0x00CDEBC0, OnPredicateFail 0x00D6A4F0, 0x00CDEBE0]; the private virtuals
    // are FableWin/Ego_r ?Main/?Init/?OnPredicateFail@CHTE_FreedomFighter@CQ_HangingTreeEvilScript@NScript@@EAEXXZ.
    class CHTE_FreedomFighter : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&);   // Alloc 0x00D6A3D0
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D6A470
        CQ_HangingTreeEvilScript* ParentClass;                           // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
        long HeroHitMe;                                                  // +0x1c
    private:
        virtual void Main();                                             // slot 1 0x00D6A560
        virtual void Init();                                             // slot 2 0x00D6A480
        virtual void OnPredicateFail();                                  // slot 5 0x00D6A4F0
    };
    class CHTE_Audience : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D6B180
    class CHTE_Prisoner : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D69E30
    class CHTE_Executioner : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D69FD0
    class CGUARD1 : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D6A150
    class CGUARD2 : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeEvilScript&,CScriptDataBase*,const CScriptThing&); };   // Alloc 0x00D6A290
};
}
FABLE_STATIC_ASSERT_AT(94, sizeof(NScript::CQ_HangingTreeEvilScript)==0xd0);
FABLE_STATIC_ASSERT_AT(95, sizeof(NScript::CQ_HangingTreeEvilScript::CHTE_FreedomFighter)==0x20);
#endif
