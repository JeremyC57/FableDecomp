#ifndef FABLE_ENGINE_NSCRIPT_CQ_WASPBOSSSCRIPT_H
#define FABLE_ENGINE_NSCRIPT_CQ_WASPBOSSSCRIPT_H
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
// Layout: original PDB complete0x70 minus native CScriptBase shrink0x14 gives0x5c.
// Native e133ee/e135b9/e137d4 prove QueenHornetAttacks+4b, MissionSucceeded+48, PanickedVillagersScene+4e.
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_WaspBossScript:public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_WaspBossScript(CScriptDataBase*,CGameScriptInterfaceBase&);
    virtual ~CQ_WaspBossScript();
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_DOMISSION
    // NF68 opt-in (row 0x00E12580 DoMission): the members DoMission calls or is (no PDB name in either name set: Ego_r inlines them;
    // the landed rows 0x00E12580 / 0x00E12B30 / 0x00E12F20 use these names). Declarations only.
    void DoMission();                                                    // 0x00E12580
    void GuildmasterHelp();                                              // 0x00E12B30 (Ego_r.pdb ?GuildmasterHelp@CQ_WaspBossScript@NScript@@QAEXXZ)
    void WaspIntro();                                                    // 0x00E12F20
#endif
    void EndMission();
    void Outro();
    bool MissionSucceeded;
    bool MissionFailed;
    bool DronesCreated;
    bool QueenHornetAttacks;
    bool CutsceneFinished;
    bool SaidLineOnce;
    bool PanickedVillagersScene;
    bool StartChase;
    long SavedVillagerCount;
    bool QuestStartScreened;
    CTimer ReachedWaspHelper;
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_ENTITIES
    // Chunk 772: nested entity scripts (Ego_r.pdb CQ_WaspBossScript::CWaspVictim, 0x1c: ParentClass +0x14, PMasterData +0x18;
    // vtable 0x012E0490, Alloc 0x00E11580). A row defines the class body after the include.
    class CWaspVictim;
#endif
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_CHASEWOMAN
    // Chunk 2003: nested entity script CQ_WaspBossScript::CWaspChaseWoman (Ego_r.pdb / FableWin.pdb, 0x1c: ParentClass +0x14,
    // PMasterData +0x18; Alloc 0x00E10D70, Init 0x00E10E20, Main 0x00E10E60). A row defines the class body after the include.
    class CWaspChaseWoman;
#endif
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_WASPHELPER
    // Chunk 831: nested entity script CQ_WaspBossScript::CWaspHelper (Ego_r.pdb, 0x20: ParentClass +0x14, PMasterData +0x18,
    // PleadedToHero +0x1c, LeadToRegion +0x1d, WavedOver +0x1e; vtable 0x012E0284 stored by the landed Alloc 0x00E0F7F6, slot 1
    // Main 0x00E0F8A0). A row defines the class body after the include.
    class CWaspHelper;
#endif
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_FLEEINGWOMAN
    // Opt-in (row 0x00E0F4E0): the nested entity script CQ_WaspBossScript::CFleeingWoman (Ego_r.pdb, FableWin.pdb). A row defines the class body
    // after the include.
    class CFleeingWoman;
#endif
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE
    class CHornetDrone;   // opt-in, body at the end of this header
#endif
};
}
FABLE_STATIC_ASSERT_AT(48, sizeof(NScript::CQ_WaspBossScript)==0x5c);
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CHornetDrone, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CHornetDrone@CQ_WaspBossScript@NScript@@; Ego_r.pdb layout, sizeof 0x20: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18, EatNow +0x1c). Main / Init are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_WaspBossScript::CHornetDrone : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE_CTOR
    // Opt-in (row 0x00E11CD0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CHornetDrone@CQ_WaspBossScript@NScript@@.
public:
    CHornetDrone(CQ_WaspBossScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_WaspBossScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_WaspBossScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    long EatNow;
    virtual void Main();
    virtual void Init();
};
}
FABLE_STATIC_ASSERT_AT(79, sizeof(NScript::CQ_WaspBossScript::CHornetDrone) == 0x20);
#endif // FABLE_RETAIL_CQ_WASPBOSSSCRIPT_HORNETDRONE
#endif
