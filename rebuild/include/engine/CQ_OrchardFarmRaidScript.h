#ifndef FABLE_ENGINE_CQ_ORCHARDFARMRAIDSCRIPT_H
#define FABLE_ENGINE_CQ_ORCHARDFARMRAIDSCRIPT_H
// NEW shared header (w22 agent2027, row 0x00DCD350 NScript::CQ_OrchardFarmRaidScript::CTeamSpawn::Main): the retail
// NScript::CQ_OrchardFarmRaidScript (no includer before this chunk; the landed rows of the class use local models).
// Layout: Ego_r.pdb CQ_OrchardFarmRaidScript (struct_layouts_egor.tsv, 292 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48), and - 0x18 past the 12-byte retail STLport CrateList vector (PDB 16): CrateCount +0x48,
// CommentTimer +0x4c, DoneIntroduction +0x50, HeroAtWrongEntrance +0x51, WhisperSpawned +0x52, CrateList +0x54, MissionSucceeded
// +0x60, MissionFailed +0x64, FailReasons +0x68, HeroTeam +0x78, BanditWavesSpawned +0x7c, RemindHeroOfObjectivesTimer +0x80,
// TextSystemScriptCode +0x84, the four bools +0x88..+0x8b, Teams[2] +0x8c (CCrateTeamManager, 0x40 each), sizeof 0x10c.
// Retail evidence: CTeamSpawn::Main reads DoneIntroduction +0x50, WhisperSpawned +0x52, HeroTeam +0x78, BanditWavesSpawned +0x7c,
// Teams[TeamID] (shl 6) MemberCount +0xa4 / TeamReinforcementsTimer +0xa8 and stores MissionFailed +0x64; the landed
// MakeTeamMemberComment 0x00DCDA80 reads CommentTimer +0x4c / TextSystemScriptCode +0x84, the landed Main 0x00DCC770 HeroTeam +0x78 /
// Teams +0x8c (CrateDropPos +0x24), the landed CTeamSpawn::Init 0x00DCD1D0 HeroTeam +0x78.
// MissionFailed's PDB type is an unnamed 4-byte type (`<unnamed-type-MissionFailed>`, no enumerator names in the name sets): modelled
// as long (Main stores 3 into it, `mov [ecx+64h],edi` with edi = 3, 0x00DCDA5F).
// Method set: Ego_r.pdb / FableWin.pdb ?..@CQ_OrchardFarmRaidScript@NScript@@ (declarations only). ERaidComment is the nested enum
// of MakeTeamMemberComment's third parameter (`W4ERaidComment@12@`); its enumerator names are in neither name set.
// CCrateTeamManager (Ego_r.pdb, 64 bytes, the same in retail: no container): StateCounter[6] +0, MemberCount +0x18,
// TeamReinforcementsTimer +0x1c, MaxTeamMembers +0x20, CrateDropPos +0x24, TeamCrateCarrier +0x30, EnemyTeam +0x3c.
// CTeamSpawn (Ego_r.pdb, 64 bytes, opt-in FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_MAIN): CEntityScriptBase (0x14), ParentClass
// +0x14 (a pointer in the PDB layout; Main reads `mov eax,[esi+14h] ; mov cl,[eax+50h]`), PMasterData +0x18, OtherSpawnPoint +0x1c,
// TeamID +0x28, TeamMemberLimit +0x2c, TeamRespawnTime +0x30, TeamMemberName +0x34, TeamMemberDefName +0x38, BanditsLeftID +0x3c (the
// landed ctor 0x00DCD160 / Init 0x00DCD1D0 agree). Spellings: Ego_r.pdb / FableWin.pdb ?<Name>@CTeamSpawn@CQ_OrchardFarmRaidScript@NScript@@
// (Alloc SI 0x00DCD0E0, ctor QAE 0x00DCD160, Init / Main EAE (private virtual), GetParentScript UBE).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_OrchardFarmRaidScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
#include "stlport/fable_containers.h"
class CPersistContext;
class CScriptDataBase;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_OrchardFarmRaidScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_EMIT_VFTABLE
public:
    // Opt-in (row 0x00DD1F20, the deleting destructor). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so that
    // the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CQ_OrchardFarmRaidScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    virtual ~CQ_OrchardFarmRaidScript();                                 // 0x00DD1F40; declared only, so this unit calls it as retail does
#endif
public:
    enum ERaidComment { };                                               // enumerators unproven (W4ERaidComment@12@)
    class CCrateTeamManager {
    public:
        CCrateTeamManager();
#ifndef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CRATETEAMMANAGER_INLINE   // compiler-made in Ego_r and FableWin, so the opt-in declares none
        ~CCrateTeamManager();
#endif
        long StateCounter[6];                                            // +0x00
        long MemberCount;                                                // +0x18
        CTimer TeamReinforcementsTimer;                                  // +0x1c
        long MaxTeamMembers;                                             // +0x20
        CScriptThing CrateDropPos;                                       // +0x24
        CScriptThing TeamCrateCarrier;                                   // +0x30
        CCrateTeamManager* EnemyTeam;                                    // +0x3c
    };
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTOR_DECL
    // Opt-in (agent BEH56, 2026-12-07, row 0x00DD1EF0 NScript::CQ_OrchardFarmRaidScript::Alloc): the constructor 0x00DCC040
    // ??0CQ_OrchardFarmRaidScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb; public, user-declared).
    // Declaration only, no layout change.
    CQ_OrchardFarmRaidScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00DCC040
#endif
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_DTOR_DECL
    // Opt-in (C_CRATETEAM_1, row 0x00DCC040; off by default): the destructor 0x00DD1F40, declared only: retail's deleting destructor 0x00DD1F20 calls it out of line.
    virtual ~CQ_OrchardFarmRaidScript();
#endif
    virtual void RegisterMain();
    virtual void Main();                                                 // 0x00DCC770
    virtual void Init();                                                 // 0x00DCC140
    virtual void OnPersist(CPersistContext&);                            // 0x00DCC720
    void WatchForExternalScriptDeactivation();                           // 0x00DCCF30
    void ReplaceQuestCards();
    bool MakeTeamMemberComment(const CCharString&, CScriptThing&, ERaidComment);   // 0x00DCDA80
    void DoMultiplierCutscene();
    void DoCutsceneIfRequired();                                         // 0x00DCFA60
    void ProcessGameRulesEvil();                                         // 0x00DD03D0
    void ProcessGameRulesGood();                                         // 0x00DD0F60
    long CrateCount;                                                     // +0x48
    CTimer CommentTimer;                                                 // +0x4c
    bool DoneIntroduction;                                               // +0x50
    bool HeroAtWrongEntrance;                                            // +0x51
    bool WhisperSpawned;                                                 // +0x52
    std::vector<CScriptThing,std::allocator<CScriptThing> > CrateList;  // +0x54
    bool MissionSucceeded;                                               // +0x60
    long MissionFailed;                                                  // +0x64 (PDB: <unnamed-type-MissionFailed>, 4 bytes)
    CWideString FailReasons[4];                                          // +0x68
    long HeroTeam;                                                       // +0x78
    long BanditWavesSpawned;                                             // +0x7c
    CTimer RemindHeroOfObjectivesTimer;                                  // +0x80
    CCharString TextSystemScriptCode;                                    // +0x84
    bool HeroMetWhisperBeforeFarm;                                       // +0x88
    bool ShownCombatMultiplierTutorial;                                  // +0x89
    bool ShownCombatFlourishTutorial;                                    // +0x8a
    bool WhisperInCutscene;                                              // +0x8b
    CCrateTeamManager Teams[2];                                          // +0x8c
    class CTeamSpawn;                                                    // Alloc 0x00DCD0E0
    class CArtefact;                                                     // Alloc 0x00DCDB80
    class COrchardFarmWhisper;                                           // Alloc 0x00DCEF50
    class CCrateTeamMember;                                              // Alloc 0x00DCDE20
    class CFarmRearEntrance;                                             // Alloc 0x00DCF3D0
    class CM_WhisperFarmRaidIntro;                                       // Alloc 0x00DCF540
    class CMK_OFI_GWLL_WHIS2;                                            // Alloc 0x00DCF610
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_MAIN
    class CTeamSpawn : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_ALLOC_INCLASS
        // Opt-in (agent BEH4, 2026-12-06, row 0x00DCD0E0; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script
        // Alloc inline, 581 of 581): ?Alloc@CTeamSpawn@CQ_OrchardFarmRaidScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
        // (Ego_r.pdb + FableWin.pdb), defined in the class so a row taking its address emits it pick-any; needs _CTEAMSPAWN_MAIN (the ctor 0x00DCD160). The #else line is the
        // unchanged default declaration. No layout change.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OrchardFarmRaidScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CTeamSpawn(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OrchardFarmRaidScript&, CScriptDataBase*, const CScriptThing&); // 0x00DCD0E0
#endif
        CTeamSpawn(CQ_OrchardFarmRaidScript&, CScriptDataBase*, const CScriptThing&);   // 0x00DCD160
        virtual CScriptBase* GetParentScript() const;
    private:
        virtual void Main();                                             // 0x00DCD350
        virtual void Init();                                             // 0x00DCD1D0
    protected:
        CQ_OrchardFarmRaidScript* ParentClass;                           // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    private:
        CScriptThing OtherSpawnPoint;                                    // +0x1c
        long TeamID;                                                     // +0x28
        long TeamMemberLimit;                                            // +0x2c
        long TeamRespawnTime;                                            // +0x30
        CCharString TeamMemberName;                                      // +0x34
        CCharString TeamMemberDefName;                                   // +0x38
        long BanditsLeftID;                                              // +0x3c
    };
#endif
};
}
FABLE_STATIC_ASSERT_AT(116, sizeof(NScript::CQ_OrchardFarmRaidScript) == 0x10c);
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CTEAMSPAWN_MAIN
FABLE_STATIC_ASSERT_AT(118, sizeof(NScript::CQ_OrchardFarmRaidScript::CTeamSpawn) == 0x40);
#endif
#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CCRATETEAMMEMBER_MAIN
// Opt-in (wfA2, row 0x00DCE230 CCrateTeamMember::Main): the nested entity class, defined after the enclosing class (declared there)
// so no existing assert moves. Layout Ego_r.pdb CCrateTeamMember (60 bytes; entity offsets equal retail: Main reads TeamID +0x24,
// MemberState +0x28, MyTeam +0x2c, CurrentAIState / PreviousAIState +0x1c / +0x20). Members from Ego_r.pdb + FableWin.pdb name sets
// (?Main / ?Init / ?OnPredicateFail EAE private virtual, ?GoOnPatrol / ?IsThingCarryingCrate / ?GetNearestCrateToMe / ?SetState AAE
// private, ?GetMasterData QAE, ?GetParentScript UBE, ??0 QAE(CQ_OrchardFarmRaidScript&, CScriptDataBase*, const CScriptThing&)).
namespace NScript {
class CQ_OrchardFarmRaidScript::CCrateTeamMember : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OrchardFarmRaidScript&, CScriptDataBase*, const CScriptThing&); // 0x00DCDE20
    CCrateTeamMember(CQ_OrchardFarmRaidScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;                        // 0x00DCDEC0
    CQ_SunnyvaleMasterData* GetMasterData();
private:
    virtual void Main();                                                 // 0x00DCE230
    virtual void Init();                                                 // 0x00DCDF60
    virtual void OnPredicateFail();                                      // 0x00DCDED0
    void GoOnPatrol();                                                   // 0x00DCEC70
    bool IsThingCarryingCrate(const CScriptThing&);                      // 0x00DCED10
    CScriptThing GetNearestCrateToMe();                                  // 0x00DCEDF0
    void SetState(long);                                                 // 0x00DCEC50
protected:
    CQ_OrchardFarmRaidScript* ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
private:
    long CurrentAIState;                                                 // +0x1c
    long PreviousAIState;                                                // +0x20
    long TeamID;                                                         // +0x24
    long MemberState;                                                    // +0x28
    CCrateTeamManager* MyTeam;                                           // +0x2c
    CScriptThing ThingToPatrolTo;                                        // +0x30
};
}
FABLE_STATIC_ASSERT_AT(153, sizeof(NScript::CQ_OrchardFarmRaidScript::CCrateTeamMember) == 0x3c);
#endif

#ifdef FABLE_RETAIL_CQ_ORCHARDFARMRAIDSCRIPT_CRATETEAMMANAGER_INLINE
// Opt-in (C_CRATETEAM_1; off by default): the crate team manager's constructor (0x00CDB360, 94 bytes) inline, as in retail: 0x00DCC0C0 to 0x00DCC115 in 0x00DCC040 is the
// whole constructor, expanded in a loop over the two managers, and nothing in Fable.exe calls 0x00CDB360. The class then has no destructor line: the compiler makes 0x00CDB3C0
// (141 bytes), as in Ego_r and FableWin. The unit defines the inline members of CTimer and CScriptThing that these two expand.
namespace NScript {
inline CQ_OrchardFarmRaidScript::CCrateTeamManager::CCrateTeamManager() : TeamReinforcementsTimer(), CrateDropPos(), TeamCrateCarrier()
{
    for (long i = 0; i < 6; ++i)
        StateCounter[i] = 0;
    MemberCount = 0;
}
}
#endif

#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_ORCHARDFARMRAIDSCRIPT_H
