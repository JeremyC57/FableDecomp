#ifndef FABLE_ENGINE_CQ_MINIONCAMPSCRIPT_H
#define FABLE_ENGINE_CQ_MINIONCAMPSCRIPT_H
// Retail opt-in (chunk 809): NScript::CQ_MinionCampScript, new header (the landed sibling rows keep their local models).
// Layout: Ego_r.pdb CQ_MinionCampScript (struct_layouts_egor.tsv, 208 bytes) at retail offsets = PDB - 0x14 (retail CLevelScriptBase
// is 0x48) up to CurrentStage +0x74; the two STLport lists are 4 bytes each in retail (the PDB's 12), so ShouldSpawn +0x98,
// SpawnPointToSpawn +0x9c, BriarState +0xa8, sizeof 0xAC -- the offsets the landed siblings use (AddNewHeroAttacker 0x00DA0B30,
// GetRandomSpawnPoint 0x00DA0E40: HeroAttackerOne / Two +0x78 / +0x84, LeftSpawnPoints / RightSpawnPoints +0x90 / +0x94) and
// CBriarRose::Main 0x00DA0EF0 reads (IntroDone +0x49, BriarRoseAtAltar +0x4a, MinionsSummoned +0x4b, PortalSealed +0x4c,
// MissionFailed +0x4d, ChantTimer +0x60, ChantTimerBar +0x64, ChantTimerPaused +0x68, CurrentStage +0x74, BriarState +0xa8).
// The lists are opaque here (no std::list model in rebuild/include; header debt): one pointer word each.
// MissionStage / BriarRoseState: the PDB names the member types but no enumerators (as the landed siblings declare them).
// Nested CBriarRose (Ego_r.pdb, 80 bytes): CEntityScriptBase (0x14), ParentClass +0x14, PMasterData +0x18, seh_me +0x1c,
// MyDestination +0x2c, Target +0x38, NumHitsBetweenForcePushes +0x44, SpeechTimer +0x48, IsPlayingChantAnim +0x4c. Entity vtable
// 0x012D6D0C (stored by the ctor 0x00D9E930 that Alloc 0x00D9E8B0 calls): 0 scalar deleting dtor 0x00D9FEB0, 1 Main 0x00DA0EF0,
// 2 Init 0x00D9E9E0, 3 GetParentScript 0x00D9E9C0, 4 0x00CDEBC0, 5 OnPredicateFail 0x00D9E9D0. Spellings: Ego_r.pdb / FableWin.pdb
// ?<Name>@CBriarRose@CQ_MinionCampScript@NScript@@ (Main / Init / OnPredicateFail EAE, the helpers AAE, GetParentScript UBE).
// DoChant / DoOnHeroHitSpeech: in both PDB name sets, no out-of-line copy in retail (Main expands them).
#ifdef FABLE_RETAIL_NSCRIPT
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_MinionCampScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum MissionStage { };
    enum BriarRoseState { };
    virtual void RegisterMain();                                         // 0x00D9E520
    virtual void Main();                                                 // 0x00D9E5E0
    virtual void Init();                                                 // 0x00D9E2E0
    void DoMission();                                                    // 0x00DA0230
    void PhaseOne();                                                     // 0x00DA05D0
    void RunFirstWaveControl();                                          // 0x00DA0820
    void RunSpawnPointControl();                                         // 0x00DA0C40
    void AddNewHeroAttacker(const CScriptThing&);                        // 0x00DA0B30
    bool IsAssignedAsHeroAttacker(const CScriptThing&);                  // 0x00D9EC50
    void StartMinionSpawnTimer();                                        // 0x00D9F200
    void PauseChantTimer();                                              // 0x00DA2490
    void RunChantTimer();                                                // 0x00DA24F0
    void CheckBriarHit(CScriptThing);                                    // 0x00DA2860
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONSPAWN
    // Opt-in (rows 0x00D9EE20 and 0x00D9F1A0; C_SCRIPTNAMES_1): FableWin.pdb ?OnMinionKilled@..@@QAEXXZ and ?ShouldSpawnPointSpawn@..@@QAE_NABVCScriptThing@@@Z.
    // Declarations only.
    void OnMinionKilled();                                               // 0x00D9F1B0
    bool ShouldSpawnPointSpawn(const CScriptThing&);
#endif
    bool QuestStartScreenShown;                                          // +0x48
    bool IntroDone;                                                      // +0x49
    bool BriarRoseAtAltar;                                               // +0x4a
    bool MinionsSummoned;                                                // +0x4b
    bool PortalSealed;                                                   // +0x4c
    bool MissionFailed;                                                  // +0x4d
    long NumberOfMinions;                                                // +0x50
    long MaxNumberOfMinions;                                             // +0x54
    float MinMinionSpawnPeriod;                                          // +0x58
    float MaxMinionSpawnPeriod;                                          // +0x5c
    CTimer ChantTimer;                                                   // +0x60
    long ChantTimerBar;                                                  // +0x64
    bool ChantTimerPaused;                                               // +0x68
    long PausedTime;                                                     // +0x6c
    CTimer MinionSpawnTimer;                                             // +0x70
    MissionStage CurrentStage;                                           // +0x74
    CScriptThing HeroAttackerOne;                                        // +0x78
    CScriptThing HeroAttackerTwo;                                        // +0x84
    void* LeftSpawnPoints;                                               // +0x90 std::list<CScriptThing> (opaque)
    void* RightSpawnPoints;                                              // +0x94 std::list<CScriptThing> (opaque)
    bool ShouldSpawn;                                                    // +0x98
    CScriptThing SpawnPointToSpawn;                                      // +0x9c
    BriarRoseState BriarState;                                           // +0xa8
    class CBriarRose : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CBRIARROSE_ALLOC_INCLASS
        // Opt-in (agent BEH4, 2026-12-06, row 0x00D9E8B0; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script
        // Alloc inline, 581 of 581): ?Alloc@CBriarRose@CQ_MinionCampScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
        // (Ego_r.pdb + FableWin.pdb), defined in the class so a row taking its address emits it pick-any; needs _CBRIARROSE_CTOR (the ctor 0x00D9E930, agent BEH3). The #else line is the
        // unchanged default declaration. No layout change.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CBriarRose(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&); // 0x00D9E8B0
#endif
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CBRIARROSE_CTOR
        // Opt-in (agent BEH3, 2026-12-06, tier-1b row 0x00D9E8B0 CBriarRose::Alloc, which calls it): the out-of-line constructor 0x00D9E930
        // ??0CBriarRose@CQ_MinionCampScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb + FableWin.pdb; public;
        // the landed row's Leaf). Declaration only, no layout change.
        CBriarRose(CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D9E930
#endif
        virtual CScriptBase* GetParentScript() const;                    // 0x00D9E9C0
    private:
        virtual void Main();                                             // 0x00DA0EF0
        virtual void Init();                                             // 0x00D9E9E0
        virtual void OnPredicateFail();                                  // 0x00D9E9D0
        void DoChant();                                                  // (expanded by Main)
        void DoOnHeroHitSpeech();                                        // (expanded by Main)
        void DoOnHitSpeech();                                            // 0x00DA26B0
        void DoOnSpeakToSpeech();                                        // 0x00DA27B0
        void DoSpeech(const CCharString&);                               // 0x00DA2610
        void PlayCutscene(CCharString);                                  // 0x00DA2CA0
        bool UpdateTarget();                                             // 0x00DA2A20
    protected:
        CQ_MinionCampScript& ParentClass;                                // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
        CScriptGameResourceObjectScriptedThingBase seh_me;               // +0x1c
        CScriptThing MyDestination;                                      // +0x2c
        CScriptThing Target;                                             // +0x38
        long NumHitsBetweenForcePushes;                                  // +0x44
        CTimer SpeechTimer;                                              // +0x48
        bool IsPlayingChantAnim;                                         // +0x4c
    };
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_MINIONGUARD
    // Opt-in (chunk 898, row 0x00D9EB30 CMC_MinionGuard::Main): the nested guard script with its Ego_r.pdb spelling CMC_MinionGuard
    // (?Main@CMC_MinionGuard@CQ_MinionCampScript@NScript@@EAEXXZ, ?SetTarget@..@@AAEXABVCScriptThing@@@Z; the default branch's
    // `CMCMinionGuard` forward declaration drops the underscore) and its Ego_r layout (0x28: ParentClass +0x14, PMasterData +0x18,
    // Target +0x1C). Vtable: slot 0 the deleting dtor 0x00D9FFA0, slot 1 Main, slot 3 GetParentScript 0x00D9EB20.
    class CMC_MinionGuard : public CEntityScriptBase {
    public:
        CQ_MinionCampScript*    ParentClass;                             // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
        CScriptThing            Target;                                  // +0x1c
        virtual ~CMC_MinionGuard();
    private:
        virtual void Main();                                             // 0x00D9EB30
        void SetTarget(const CScriptThing& target);                      // 0x00D9ECF0
    public:
        virtual CScriptBase* GetParentScript() const;                    // 0x00D9EB20
    };
#else
    class CMCMinionGuard;                                                // Alloc 0x00D9EA80
#endif
    class CMCSpawnPoint;                                                 // Alloc 0x00D9ED50
    class CMCMinion;                                                     // Alloc 0x00D9F0B0
    class CFadeinSummoner;                                               // Alloc 0x00D9F5B0
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00DA2F40 NScript::CQ_MinionCampScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // constructor 0x00D9E210 ??0CQ_MinionCampScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb; public,
    // user-declared) and the script factory
    // ?Alloc@CQ_MinionCampScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb;
    // public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Declaration and in-class Alloc
    // body only, no layout change.
public:
    CQ_MinionCampScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);           // 0x00D9E210
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_MinionCampScript(data, game); }
#endif
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT
    class CMC_SpawnPoint;   // opt-in, body at the end of this header
#endif
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
    class CMC_Minion;   // opt-in, body at the end of this header
#endif
};
}
FABLE_STATIC_ASSERT_AT(119, sizeof(NScript::CQ_MinionCampScript) == 0xAC);
FABLE_STATIC_ASSERT_AT(120, sizeof(NScript::CQ_MinionCampScript::CBriarRose) == 0x50);

#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CMC_SpawnPoint, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CMC_SpawnPoint@CQ_MinionCampScript@NScript@@; Ego_r.pdb layout, sizeof 0x20: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18, DoneIntroMinion +0x1c). Main / Init are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_MinionCampScript::CMC_SpawnPoint : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT_CTOR
    // Opt-in (row 0x00D9ED50): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CMC_SpawnPoint@CQ_MinionCampScript@NScript@@.
public:
    CMC_SpawnPoint(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D9ED50
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionCampScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    bool DoneIntroMinion;
    virtual void Main();
    virtual void Init();
};
}
FABLE_STATIC_ASSERT_AT(179, sizeof(NScript::CQ_MinionCampScript::CMC_SpawnPoint) == 0x20);
#endif // FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_SPAWNPOINT
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CMC_Minion, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CMC_Minion@CQ_MinionCampScript@NScript@@; Ego_r.pdb layout, sizeof 0x1c: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18). Main / Init / OnPredicateFail are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_MinionCampScript::CMC_Minion : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION_CTOR
    // Opt-in (row 0x00D9F0B0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CMC_Minion@CQ_MinionCampScript@NScript@@.
public:
    CMC_Minion(CQ_MinionCampScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D9F0B0
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_MinionCampScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
};
}
FABLE_STATIC_ASSERT_AT(201, sizeof(NScript::CQ_MinionCampScript::CMC_Minion) == 0x1c);
#endif // FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CMC_MINION
#ifdef FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CFADEINSUMMONER
// Opt-in (rows 0x00D9F6C0, 0x00D9FD80, 0x00D9FE40): the nested entity script CFadeinSummoner, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CFadeinSummoner@CQ_MinionCampScript@NScript@@; Ego_r.pdb layout, sizeof 0x28: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18, MyAlpha +0x1c, AlphaGradient +0x20, AlphaMax +0x24). Main / Init are private virtual (EAE), PhaseMe / GetAlphaChange private (AAE),
// GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_MinionCampScript::CFadeinSummoner : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_MinionCampScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D9F5B0
    virtual CScriptBase* GetParentScript() const;                        // 0x00D9F650
protected:
    CQ_MinionCampScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    float MyAlpha;
    float AlphaGradient;
    bool AlphaMax;
    virtual void Main();                                                 // 0x00D9F6C0
    virtual void Init();                                                 // 0x00D9F660
    void PhaseMe();                                                      // 0x00D9FD80
    float GetAlphaChange();                                              // 0x00D9FE40
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_MinionCampScript::CFadeinSummoner) == 0x28);
#endif // FABLE_RETAIL_CQ_MINIONCAMPSCRIPT_CFADEINSUMMONER
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_MINIONCAMPSCRIPT_H
