#ifndef FABLE_ENGINE_CQ_WIZARDBATTLESCRIPT_H
#define FABLE_ENGINE_CQ_WIZARDBATTLESCRIPT_H
// Retail opt-in (chunk Q9, row 0x00E1CAE0 MonitorMazePhases): NScript::CQ_WizardBattleScript, new header (no includer before
// chunk Q9; the landed PhaseTwo 0x00E1C580 / PhaseOne 0x00E1CFD0 / WatchForLeaving 0x00E1C4D0 / CutsceneScreamers 0x00E1CD40
// keep their local models).
// Layout: Ego_r.pdb CQ_WizardBattleScript (struct_layouts_egor.tsv, 148 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48): VillagersTurnOnHero +0x48 .. MazeDefeated +0x4f, MazePhase +0x50, NumberOfScreamersAlive +0x54,
// MazeConversation +0x58, Maze +0x5c, TopOfLighthouse +0x68, MiddleOfLighthouse +0x74, sizeof 0x80 (Alloc 0x00E1D9F0 allocates
// 0x80 and calls the ctor 0x00E1A800). Checked against retail: MonitorMazePhases reads MazeDefeated +0x4f and writes MazePhase
// +0x50; the landed PhaseTwo reads MissionFailed +0x4c, MazeConversation +0x58 and Maze +0x5c.
// Methods: Ego_r.pdb ?<Name>@CQ_WizardBattleScript@NScript@@ (FableWin.pdb has the same set); only the retail addresses of
// landed or graded rows are given.
#ifdef FABLE_RETAIL_NSCRIPT   // the retail NScript model only; no #error branch (VC7.1 under Wine spins on #error)
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_WizardBattleScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
#ifdef FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_CINITIALSCREAMERPOINT
    class CInitialScreamerPoint;                              // defined below
#endif
    void WatchForLeaving();                                              // 0x00E1C4D0
    void MonitorMazePhases(CScriptThing& maze);                          // 0x00E1CAE0
    void PhaseTwo();                                                     // 0x00E1C580
    void CutsceneScreamers();                                            // 0x00E1CD40
    void PhaseOne();                                                     // 0x00E1CFD0
#ifdef FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_INITIALISEVARIABLES
    // NF348 opt-in (row 0x00E1AD30): FableWin.pdb ?InitialiseVariables@CQ_WizardBattleScript@NScript@@QAEXXZ (absent from the Ego_r.pdb name set), out of
    // line at 0x00E1AD30, the first call of Main 0x00E1A990 (as FableWin's Main). Declaration only.
    void InitialiseVariables();                                          // 0x00E1AD30
#endif
    bool VillagersTurnOnHero;                                            // +0x48
    bool VillagersChased;                                                // +0x49
    bool FightersStart;                                                  // +0x4a
    bool MissionSucceeded;                                               // +0x4b
    bool MissionFailed;                                                  // +0x4c
    bool MissionOver;                                                    // +0x4d
    bool QuestStartScreenShown;                                          // +0x4e
    bool MazeDefeated;                                                   // +0x4f
    long MazePhase;                                                      // +0x50
    long NumberOfScreamersAlive;                                         // +0x54
    long MazeConversation;                                               // +0x58
    CScriptThing Maze;                                                   // +0x5c
    CScriptThing TopOfLighthouse;                                        // +0x68
    CScriptThing MiddleOfLighthouse;                                     // +0x74
#ifdef FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00E1D9F0 NScript::CQ_WizardBattleScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // constructor 0x00E1A800 ??0CQ_WizardBattleScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb; public,
    // user-declared) and the script factory
    // ?Alloc@CQ_WizardBattleScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Declaration and
    // in-class Alloc body only, no layout change.
public:
    CQ_WizardBattleScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);         // 0x00E1A800
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_WizardBattleScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(43, sizeof(NScript::CQ_WizardBattleScript) == 0x80);

#ifdef FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_CINITIALSCREAMERPOINT
// Opt-in (rows 0x00E1BB80, 0x00E1BC20, 0x00E1BC40, 0x00E1BC50): the nested entity script CInitialScreamerPoint, class table 0x012E10CC. Members from Ego_r.pdb at the offsets of Fable.exe; names and access from
// FableWin.pdb and Ego_r.pdb. The destructor is the compiler's own.
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_WizardBattleScript::CInitialScreamerPoint : public CEntityScriptBase {
public:
    CInitialScreamerPoint(CQ_WizardBattleScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_WizardBattleScript&, CScriptDataBase*, const CScriptThing&);   // 0x00E1BB80
    virtual CScriptBase* GetParentScript() const;                        // slot 3, 0x00E1BC20
private:
    virtual void Main();                                                 // slot 1, 0x00E1BC70
    virtual void Init();                                                 // slot 2, 0x00E1BC30
    virtual void OnPredicateFail();                                      // slot 5, 0x00E1BC40
public:
    CQ_WizardBattleScript* ParentClass;             // +0x14
    CQ_SunnyvaleMasterData* PMasterData;            // +0x18
    long CurrentAlpha;                              // +0x1C
};
}
#endif // FABLE_RETAIL_CQ_WIZARDBATTLESCRIPT_CINITIALSCREAMERPOINT
#endif // FABLE_RETAIL_NSCRIPT
#endif
