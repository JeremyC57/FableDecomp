#ifndef FABLE_ENGINE_CQ_AWAKENINGTHEORACLESCRIPT_H
#define FABLE_ENGINE_CQ_AWAKENINGTHEORACLESCRIPT_H
// Retail opt-in (chunk 787): NScript::CQ_AwakeningTheOracleScript, new header (no includer before chunk 787).
// Layout: Ego_r.pdb CQ_AwakeningTheOracleScript (struct_layouts_egor.tsv, 184 bytes) at retail offsets = PDB - 0x14 up to GotA (retail
// CLevelScriptBase is 0x48), then 12-byte STLport vector / maps (PDB 16): DiggingPoints +0x74, cs_args +0x80, cs_chars +0x8c, sizeof 0x98 --
// the offsets the landed ctor 0x00CFAD30 builds and Init 0x00CFADD0 writes (MissionSucceeded +0x48 .. GotA +0x70).
// Methods (Ego_r.pdb): Init 0x00CFADD0, Main 0x00CFB080 (slot 2), WatchForAliveTablets 0x00CFF110 (?WatchForAliveTablets@...@QAEXXZ, spawned by
// Main under its thread-name literal), PlayCutscene(CCharString, bool) 0x00CFF9A0 (?PlayCutscene@...@QAEXVCCharString@@_N@Z, landed).
// Nested entity scripts: the eleven classes Main binds (Ego_r.pdb ?Alloc@<Class>@CQ_AwakeningTheOracleScript@NScript@@SI...; the binding
// name is the class name less its `C`), forward-declared only.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, the one CLevelScriptBase instance in the Ego_r.pdb name set.
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_AwakeningTheOracleScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST
#include "engine/CEntityScriptBase.h"
#endif
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_AwakeningTheOracleScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CTOR
    // Opt-in (row 0x00CFAD30): the constructor, and slot 4 of the class table 0x012C78B0; names in Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
public:
    CQ_AwakeningTheOracleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
    virtual void OnPersist(CPersistContext&);                            // 0x00CFAF70 (slot 4)
#endif
public:
#ifdef FABLE_RETAIL_SCYTHE_BEFORE_TABLETS_PASS27
    CQ_AwakeningTheOracleScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();
    virtual void Main();                                                 // 0x00CFB080
    virtual void Init();                                                 // 0x00CFADD0
    void WatchForAliveTablets();                                         // 0x00CFF110
    void PlayCutscene(CCharString, bool);                                // 0x00CFF9A0
    bool MissionSucceeded;                                               // +0x48
    bool PlayedOpeningCS;                                                // +0x49
    bool PlayedLostBayCS;                                                // +0x4a
    bool PlayedNecroCS;                                                  // +0x4b
    long TabletsCollected;                                               // +0x4c
    bool SpawnedFinalSpotsStuff;                                         // +0x50
    long PositionTaken;                                                  // +0x54
    bool GivenDiggingSpotsRewards;                                       // +0x58
    long GraveNumbersGivenOut;                                           // +0x5c
    long FinalSummonersAlive;                                            // +0x60
    bool DisplayedBadTabletMessage;                                      // +0x64
    bool PlayedOpeningNecroCS;                                           // +0x65
    long TotalSpawnedCreaturesAlive;                                     // +0x68
    bool AutosavedInNW3;                                                 // +0x6c
    bool GotY;                                                           // +0x6d
    bool GotM;                                                           // +0x6e
    bool GotC;                                                           // +0x6f
    bool GotA;                                                           // +0x70
    std::vector<CScriptThing> DiggingPoints;                             // +0x74
    std::map<CCharString,CCharString,std::less<CCharString>,std::allocator<std::pair<CCharString const ,CCharString> > > cs_args;   // +0x80
    std::map<CCharString,CScriptGameResourceObjectScriptedThingBase,std::less<CCharString>,std::allocator<std::pair<CCharString const ,CScriptGameResourceObjectScriptedThingBase> > > cs_chars;   // +0x8c
    class COracleTablet;                                                 // Alloc 0x00CFBB20
    class CFinalTabletSarcophagus;                                       // Alloc 0x00CFBC00
    class CNecropolisGhost;                                              // Alloc 0x00CFBCE0
    class CNecropolisGate;                                               // Alloc 0x00CFC700
    class CLostBayCutsceneTrigger;                                       // Alloc 0x00CFC7D0
    class CChunkCollectionIndicator;                                     // Alloc 0x00CFC8A0
    class CNecropolisEnemy;                                              // Alloc 0x00CFCA60
    class CScytheBeforeGettingTablets;                                   // Alloc 0x00CFCDC0
    class CATO_MagicBarrier;                                             // Alloc 0x00CFD5D0
    class CFinalSummoner;                                                // Alloc 0x00CFDCA0
    class CPretendGuard;                                                 // Alloc 0x00CFCBD0
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00D00590 NScript::CQ_AwakeningTheOracleScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // constructor 0x00CFAD30 ??0CQ_AwakeningTheOracleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb;
    // public, user-declared) and the script factory
    // ?Alloc@CQ_AwakeningTheOracleScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. The constructor is
    // also declared under `#ifdef FABLE_RETAIL_SCYTHE_BEFORE_TABLETS_PASS27`: define only one of the two. Declaration and in-class Alloc
    // body only, no layout change.
public:
    CQ_AwakeningTheOracleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00CFAD30
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_AwakeningTheOracleScript(data, game); }
#endif
};
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CORACLETABLET
// Retail opt-in (chunk 789): the nested entity script COracleTablet (Ego_r.pdb, 0x20: ParentClass +0x14, PMasterData +0x18,
// AlreadyDugHere +0x1c, struct_layouts_egor.tsv; retail Main 0x00CFE030 reads [this+0x14] / [this+0x18] and writes [this+0x1c]).
// Methods: Ego_r.pdb ?Main@COracleTablet@...@EAEXXZ (vtable slot 1, 0x00CFE030), ?OnPersist@...@EAEXAAVCPersistContext@@@Z
// (0x00CFDFD0), ?RemoveCursedTablets@...@AAEXXZ (private, 0x00CFEE30, called by Main), ?Alloc@...@SI... (0x00CFBB20);
// Init 0x00CFBBD0 / GetParentScript 0x00CFBBC0 are the anniversary-wave labels.
class CQ_AwakeningTheOracleScript::COracleTablet : public CEntityScriptBase {
public:
    typedef CQ_AwakeningTheOracleScript TParentClass;
    COracleTablet(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&); // 0x00CFBB20
    virtual CScriptBase* GetParentScript() const;                        // 0x00CFBBC0
    CQ_SunnyvaleMasterData* GetMasterData();
protected:
    CQ_AwakeningTheOracleScript& ParentClass;                            // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    bool AlreadyDugHere;                                                 // +0x1c
    virtual void Init();                                                 // 0x00CFBBD0
    virtual void OnPersist(CPersistContext&);                            // 0x00CFDFD0
    virtual void Main();                                                 // 0x00CFE030
    void RemoveCursedTablets();                                          // 0x00CFEE30
};
#endif
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CATO_MAGICBARRIER_ONE
// Opt-in (row 0x00CFD6C0), off by default: Ego_r.pdb CATO_MagicBarrier (0x1c bytes); vtable 0x012C7D38, slot 1 Main, private in Ego_r.pdb and FableWin.pdb. Declarations only.
class CQ_AwakeningTheOracleScript::CATO_MagicBarrier : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00CFD5D0
    virtual CScriptBase* GetParentScript() const;                        // slot 3
    CQ_AwakeningTheOracleScript* ParentClass;                            // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    virtual void Main();                                                 // slot 1 0x00CFD6C0
};
#endif
#ifdef FABLE_RETAIL_SCYTHE_BEFORE_TABLETS_PASS27
class CQ_AwakeningTheOracleScript::CScytheBeforeGettingTablets : public CEntityScriptBase {
public:
    CScytheBeforeGettingTablets(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    CQ_AwakeningTheOracleScript* ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
};
#endif
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST
// Ego_r and FableWin agree on the 0x20-byte ghost layout. The 00CFBCE0 factory installs its vtable.
// FableWin calls SetGraveNumber at offsets 0xBF and 0xD1A in Main.
class CQ_AwakeningTheOracleScript::CNecropolisGhost : public CEntityScriptBase {
public:
    typedef CQ_AwakeningTheOracleScript TParentClass;
#if defined(FABLE_RETAIL_NECROPOLIS_GHOST_MAIN_PASS33) || defined(FABLE_RETAIL_NECROPOLIS_GHOST_ALLOC_PASS33) || defined(FABLE_TEST_NECROPOLIS_GHOST_CTOR)
    // Inferred: FableWin module 23 marks constructor, Alloc, and Main inline.
    // Section 2 offsets 01eec3d0, 01eec310 and 01eec510, respectively.
    CNecropolisGhost(CQ_AwakeningTheOracleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent)
    {
        PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
    }
#else
    CNecropolisGhost(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&);
#endif
#if defined(FABLE_RETAIL_NECROPOLIS_GHOST_MAIN_PASS33) || defined(FABLE_RETAIL_NECROPOLIS_GHOST_ALLOC_PASS33)
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AwakeningTheOracleScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new CNecropolisGhost(parent, data, me));
    }
#else
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&); // 0x00CFBCE0
#endif
    virtual CScriptBase* GetParentScript() const;
    CQ_SunnyvaleMasterData* GetMasterData();
protected:
    CQ_AwakeningTheOracleScript& ParentClass;                            // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    long MyGraveNumber;                                                  // +0x1c
    void SetGraveNumber() { MyGraveNumber = ++ParentClass.GraveNumbersGivenOut; }
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
#ifdef FABLE_RETAIL_NECROPOLIS_GHOST_MAIN_PASS33
    virtual void Main()
    {
        TRetVoid _Fail_Val;
        SetPredicate(CIsThingAlive(Me));
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        CScriptThing DiggingPoint;
        SetGraveNumber();
        if (ParentClass.DiggingPoints.size() > (unsigned long)ParentClass.PositionTaken) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            DiggingPoint = ParentClass.DiggingPoints[ParentClass.PositionTaken];
            ++ParentClass.PositionTaken;
        }
        {
            CScriptThing GhostStandsHere = Game.GetNearestWithScriptName(DiggingPoint, "GhostPos");
            GhostStandsHere.SetDataString("SpotTaken");
            Game.EntityTeleportToThing(Me, GhostStandsHere, false);
        }
        // The generated script uses the VC6 for-scope wrapper on both loops.
        if (false) {} else for (;; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CTimer DiggingFlash;
            CTimer ConvDelay;
            while (Game.IsDiggingSpotEnabled(DiggingPoint)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (DiggingFlash == 0) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
                    DiggingFlash = 8;
                }
                if (ConvDelay == 0 && IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 15.0f) && MyGraveNumber < 13) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
                    long HLStyleConversationIndex = Game.AddNewConversation(Me, false, false);
                    Game.AddPersonToConversation(HLStyleConversationIndex, Game.GetHero());
                    if (Game.EntityGetSex(Me) == 1 /* SEX_MALE */) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_B03_GHOST_MALE_NEAR_GRAVE" + GFIntToCharString(MyGraveNumber), false, Me, Game.GetHero());
                    }
                    else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        Game.AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_B03_GHOST_NEAR_GRAVE" + GFIntToCharString(MyGraveNumber), false, Me, Game.GetHero());
                    }
                    ConvDelay = 16;
                }
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
            if (ParentClass.DiggingPoints.size() != 0) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (false) {} else for (long i = 0; i < ParentClass.DiggingPoints.size(); ++i) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    DiggingPoint = ParentClass.DiggingPoints[i];
                    if (Game.GetNearestWithScriptName(DiggingPoint, "GhostPos").GetDataString() != "SpotTaken") {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        break;
                    }
                    else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                CScriptThing GhostStandsHere = Game.GetNearestWithScriptName(DiggingPoint, "GhostPos");
                if (GhostStandsHere.GetDataString() != "SpotTaken") {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.EntityTeleportToThing(Me, GhostStandsHere, false);
                    GhostStandsHere.SetDataString("SpotTaken");
                    SetGraveNumber();
                    Game.EntitySetFacingAngleTowardsThing(Me, DiggingPoint, false);
                }
                else {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    Game.RemoveThing(Me, false, true);
                }
            }
            else {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.RemoveThing(Me, false, true);
            }
        }
    }
#else
    virtual void Main();                                                 // 0x00CFBDF0
#endif
};
#endif
}
FABLE_STATIC_ASSERT_AT(91,sizeof(NScript::CQ_AwakeningTheOracleScript) == 0x98);
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CORACLETABLET
FABLE_STATIC_ASSERT_AT(93,sizeof(NScript::CQ_AwakeningTheOracleScript::COracleTablet) == 0x20);
#endif

#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CNecropolisEnemy, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CNecropolisEnemy@CQ_AwakeningTheOracleScript@NScript@@; Ego_r.pdb layout, sizeof 0x1c: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18). Main / Init / OnPredicateFail are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_AwakeningTheOracleScript::CNecropolisEnemy : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY_CTOR
    // Opt-in (row 0x00CFCA60): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CNecropolisEnemy@CQ_AwakeningTheOracleScript@NScript@@.
public:
    CNecropolisEnemy(CQ_AwakeningTheOracleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_AwakeningTheOracleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00CFCA60
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_AwakeningTheOracleScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
};
}
FABLE_STATIC_ASSERT_AT(286, sizeof(NScript::CQ_AwakeningTheOracleScript::CNecropolisEnemy) == 0x1c);
#endif // FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISENEMY
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_AWAKENINGTHEORACLESCRIPT_H
