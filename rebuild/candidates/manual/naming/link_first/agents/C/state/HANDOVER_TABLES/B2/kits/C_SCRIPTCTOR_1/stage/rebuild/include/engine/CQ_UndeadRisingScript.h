#ifndef FABLE_ENGINE_CQ_UNDEADRISINGSCRIPT_H
#define FABLE_ENGINE_CQ_UNDEADRISINGSCRIPT_H
// Retail opt-in (chunk 807): NScript::CQ_UndeadRisingScript, new header (no includer before chunk 807; the 42 landed sibling rows
// keep their local models).
// Layout: Ego_r.pdb CQ_UndeadRisingScript (struct_layouts_egor.tsv, 148 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48), a further - 4 after the first STLport vector (0xC, Dinkumware 0x10):
// number_of_zombie_tokens_in_right_area +0x48, number_of_boss_kills_in_right_area +0x4c, HeroReachedCentre +0x50,
// BossCutscenePlayed +0x51, MissionSucceeded +0x52, MissionFailed +0x53, LightsActivated[8] +0x54, quest_status +0x5c,
// activation_points +0x60, boss_points +0x6c, sizeof 0x78. Checked against retail: Main 0x00E0B160 tests HeroReachedCentre at
// [esi+50h], stores quest_status 1/2/3 at [esi+5Ch], fills activation_points at lea [esi+60h] and boss_points at lea [esi+6Ch]
// and compares their size() with +0x48 / +0x4c; the landed LampChecker 0x00E0C4C0 reads LightsActivated +0x54 and
// activation_points +0x60; the thread 0x00E0C350 (WatchForTermination) waits on +0x52 / +0x53.
// quest_status: the PDB type is unnamed (<unnamed-type-quest_status>, no enumerator names in the dumps); the enumerators below
// are descriptive (Main stores 1, 2 and 3).
// Retail methods (Ego_r.pdb / FableWin.pdb name set ?<Name>@CQ_UndeadRisingScript@NScript@@): RegisterMain 0x00E0B0A0 (slot 1),
// Main 0x00E0B160 (slot 2), Init 0x00E0B020 (slot 3) of the script vtable 0x012DFD3C that the landed ctor 0x00E0AFE0 stores;
// WatchForTermination 0x00E0C350 and LampChecker 0x00E0C4C0 (spawned by Main under those thread-name literals),
// ActivateNextLamp 0x00E0E040, LookAfterHealth(CScriptThing) 0x00E0DBB0.
// Nested entity scripts (Ego_r.pdb ?Alloc@<Class>@CQ_UndeadRisingScript@NScript@@...; Main binds each under its class name less the
// `C`): CUndeadRisingFirefly (Alloc 0x00E0C970), CUndeadRisingZombieAttacker (0x00E0CF20), CUndeadRisingZombieAttackerBoss
// (0x00E0D590), CUndeadRisingBoss (0x00E0D130), CUndeadRisingCentre (0x00E0D760), forward-declared only.
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData> (the landed CreateActiveEntityScript 0x00E0E5A0 reads the master data at +0x44).
#ifdef FABLE_RETAIL_NSCRIPT
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "stlport/fable_containers.h"
class CPersistContext;
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_UndeadRisingScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CTOR
    // Opt-in (row 0x00E0AFE0): the constructor (name in FableWin.pdb, Ego_d.pdb) and Alloc 0x00E0E760 (Ego_r.pdb, FableWin.pdb, Ego_d.pdb).
public:
    CQ_UndeadRisingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game);
#endif
#ifdef FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_EMIT_VFTABLE
public:
    // Opt-in (row 0x00E0E7B0, the deleting destructor). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so that
    // the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CQ_UndeadRisingScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
#endif
public:
    virtual void RegisterMain();                                         // 0x00E0B0A0 (slot 1)
#ifdef FABLE_RETAIL_FIREFLY_FIXTURE_PASS33
    CQ_UndeadRisingScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void Main();                                                 // 0x00E0B160 (slot 2)
    virtual void Init();                                                 // 0x00E0B020 (slot 3)
    void WatchForTermination();                                          // 0x00E0C350
    void LampChecker();                                                  // 0x00E0C4C0
    void ActivateNextLamp();                                             // 0x00E0E040
    void LookAfterHealth(CScriptThing);                                  // 0x00E0DBB0
    unsigned long number_of_zombie_tokens_in_right_area;                 // +0x48
    unsigned long number_of_boss_kills_in_right_area;                    // +0x4c
    bool HeroReachedCentre;                                              // +0x50
    bool BossCutscenePlayed;                                             // +0x51
    bool MissionSucceeded;                                               // +0x52
    bool MissionFailed;                                                  // +0x53
    bool LightsActivated[8];                                             // +0x54
#ifdef FABLE_RETAIL_UNDEAD_RISING_FIREFLY_PASS29
    enum { NOT_ACTIVE, GRUNT_BATTLE, BOSS_BATTLE, FINISHED } quest_status;
#else
    enum { QUEST_STATUS_NOT_STARTED, QUEST_STATUS_COLLECTING_TOKENS, QUEST_STATUS_FIGHTING_BOSSES, QUEST_STATUS_COMPLETED } quest_status;   // +0x5c
#endif
    std::vector<CScriptThing> activation_points;                         // +0x60
    std::vector<CScriptThing> boss_points;                               // +0x6c
    class CUndeadRisingFirefly;                                          // Alloc 0x00E0C970
    class CUndeadRisingZombieAttacker;                                   // Alloc 0x00E0CF20
    class CUndeadRisingZombieAttackerBoss;                               // Alloc 0x00E0D590
    class CUndeadRisingBoss;                                             // Alloc 0x00E0D130
    class CUndeadRisingCentre;                                           // Alloc 0x00E0D760
};
}
FABLE_STATIC_ASSERT_AT(60, sizeof(NScript::CQ_UndeadRisingScript) == 0x78);
#ifdef FABLE_RETAIL_UNDEAD_RISING_FIREFLY_PASS29
namespace NScript {
class CQ_UndeadRisingScript::CUndeadRisingFirefly : public CEntityScriptBase {
public:

#ifdef FABLE_RETAIL_FIREFLY_FIXTURE_PASS33
    virtual ~CUndeadRisingFirefly();
#endif
    CUndeadRisingFirefly(CQ_UndeadRisingScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent), PMasterData((CQ_SunnyvaleMasterData*)data) {}
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_UndeadRisingScript&, CScriptDataBase*, const CScriptThing&);
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    virtual void Init();
protected:
    CQ_UndeadRisingScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
};
}
#endif

#ifdef FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKER
// Opt-in (C_SCRIPTNAMES_1): the nested entity script CUndeadRisingZombieAttacker, from the PDBs (Ego_r.pdb and FableWin.pdb name sets,
// ?<Name>@CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@; Ego_r.pdb layout, sizeof 0x1c: ParentClass +0x14 (a reference, as in the sibling entities),
// PMasterData +0x18). Main / Init / OnPredicateFail are private virtual (EAE), GetParentScript public (UBE).
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_UndeadRisingScript::CUndeadRisingZombieAttacker : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKER_CTOR
    // Opt-in (row 0x00E0CF20): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CUndeadRisingZombieAttacker@CQ_UndeadRisingScript@NScript@@.
public:
    CUndeadRisingZombieAttacker(CQ_UndeadRisingScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_UndeadRisingScript&, CScriptDataBase*, const CScriptThing&);   // 0x00E0CF20
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_UndeadRisingScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
};
}
FABLE_STATIC_ASSERT_AT(117, sizeof(NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttacker) == 0x1c);
#endif // FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKER

#ifdef FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKERBOSS
// Opt-in (rows 0x00E0D590, 0x00E0D630, 0x00E0D680): the nested entity script CUndeadRisingZombieAttackerBoss, class table 0x012DFFDC. Members from Ego_r.pdb at the offsets of Fable.exe; names and access from
// FableWin.pdb and Ego_r.pdb. The destructor is the compiler's own.
#include "engine/CEntityScriptBase.h"
class CScriptDataBase;
namespace NScript {
class CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss : public CEntityScriptBase {
public:
    CUndeadRisingZombieAttackerBoss(CQ_UndeadRisingScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_UndeadRisingScript&, CScriptDataBase*, const CScriptThing&);   // 0x00E0D590
    virtual CScriptBase* GetParentScript() const;                        // slot 3, 0x00E0D630
private:
    virtual void Main();                                                 // slot 1, 0x00E0E2E0
    virtual void Init();                                                 // slot 2, 0x00E0D640
    virtual void OnPredicateFail();                                      // slot 5, 0x00E0D6A0
public:
    CQ_UndeadRisingScript* ParentClass;             // +0x14
    CQ_SunnyvaleMasterData* PMasterData;            // +0x18
    C3DVector initial_position;             // +0x1C C3DVector (Ego_r, 12 bytes, 1-aligned in retail)
    float initial_health;                           // +0x28
};
}
#endif // FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKERBOSS
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_UNDEADRISINGSCRIPT_H
