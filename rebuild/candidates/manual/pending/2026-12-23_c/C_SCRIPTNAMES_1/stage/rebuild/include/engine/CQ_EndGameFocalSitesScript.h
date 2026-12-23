#ifndef FABLE_ENGINE_CQ_ENDGAMEFOCALSITESSCRIPT_H
#define FABLE_ENGINE_CQ_ENDGAMEFOCALSITESSCRIPT_H
// Retail opt-in (chunk 800): NScript::CQ_EndGameFocalSitesScript, new header (no includer before chunk 800; the 45 landed rows of
// this quest carry local models). Not engine/CQ_EndGameScript.h, which is a different quest.
// Layout: Ego_r.pdb CQ_EndGameFocalSitesScript (struct_layouts_egor.tsv, 168 bytes) at retail offsets = PDB - 0x14 (retail
// CLevelScriptBase is 0x48; no STLport container in the class): CurrentFocalSiteRegion +0x48, TeleportHSPs +0x4c,
// RegionDialogueNames +0x60, TeleportPosition +0x74, MissionFailed +0x80, JackLeaves +0x81, EndCutScenePlayed +0x82,
// QuestStartScreenShown +0x83, counter +0x84, JackTimer +0x88, WorldTimer +0x8c, JackReached +0x90 -- the offsets the landed
// Init 0x00D2A8A0 writes (+0x48, +0x4c.., +0x60..) and CEndGameScythe::Main 0x00D2ED20 reads (+0x81, +0x83).
// Retail level-script vtable 0x012CBEB4 (0 dtor, 1 RegisterMain 0x00D2A950, 2 Main, 3 Init 0x00D2A8A0, 4 OnPersist 0x00D2AA10).
// Nested entity script: CEndGameScythe (Ego_r.pdb CEndGameScythe, 28 bytes: CEntityScriptBase 0x14, ParentClass +0x14,
// PMasterData +0x18; vtable 0x012CC33C: 0 scalar deleting dtor 0x00D2C710, 1 Main 0x00D2ED20, 2 Init 0x00D2C700,
// 3 GetParentScript 0x00D2C6F0; Alloc 0x00D2C650 -- the landed rows' leaves).
// Base: CLevelScriptBase<CQ_SunnyvaleMasterData>, as the other quest headers; ParentClass is a reference (engine/CQ_BanditCampBossBattleScript.h).
#ifndef FABLE_RETAIL_NSCRIPT
#error engine/CQ_EndGameFocalSitesScript.h is the retail NScript model: define FABLE_RETAIL_NSCRIPT before including it
#else
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/C3DVector.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_EndGameFocalSitesScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_EMIT_VFTABLE
public:
    // Opt-in (row 0x00D2F620, the deleting destructor). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so that
    // the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CQ_EndGameFocalSitesScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    virtual ~CQ_EndGameFocalSitesScript();                                 // 0x00D2F640; declared only, so this unit calls it as retail does
#endif
public:
#ifdef FABLE_RETAIL_END_GAME_BATTLE_MINION_TEST_DECLS
    // Test only: Ego_r / FableWin ??0CQ_EndGameFocalSitesScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
    CQ_EndGameFocalSitesScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void RegisterMain();                                         // 0x00D2A950
    virtual void Main();
    virtual void Init();                                                 // 0x00D2A8A0
    virtual void OnPersist(CPersistContext&);                            // 0x00D2AA10
    class CEndGameFocalSite;                                             // Alloc 0x00D2C140
#ifdef FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29
    void FadeCreatureUp(CScriptThing);
#endif
    class CBattleMinion;                                                 // Alloc 0x00D2C340
    class CBattleGuard;                                                  // Alloc 0x00D2C430
    class CEndGameJackOfBlades;                                          // Alloc 0x00D2C260
    class CEndGameScythe;                                                // Alloc 0x00D2C650
    class CEndGameThunder;                                               // Alloc 0x00D2C730
    class CEndGameScarletRobe;                                           // Alloc 0x00D2CF80
    class CPermanentBarrier;
    long CurrentFocalSiteRegion;                                         // +0x48 (Ego_r.pdb +0x5c)
    CCharString TeleportHSPs[5];                                         // +0x4c
    CCharString RegionDialogueNames[5];                                  // +0x60
    C3DVector TeleportPosition;                                          // +0x74
    bool MissionFailed;                                                  // +0x80
    bool JackLeaves;                                                     // +0x81
    bool EndCutScenePlayed;                                              // +0x82
    bool QuestStartScreenShown;                                          // +0x83
    long counter;                                                        // +0x84
    CTimer JackTimer;                                                    // +0x88
    CTimer WorldTimer;                                                   // +0x8c
    bool JackReached;                                                    // +0x90
    class CEndGameScythe : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_EndGameFocalSitesScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D2C650
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D2C6F0
    private:
        virtual void Main();                                             // slot 1 0x00D2ED20
        virtual void Init();                                             // slot 2 0x00D2C700
    protected:
        NScript::CQ_EndGameFocalSitesScript & ParentClass;               // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#ifdef FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00D2F5F0 NScript::CQ_EndGameFocalSitesScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // constructor 0x00D2A820 ??0CQ_EndGameFocalSitesScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public, user-declared) and the script factory
    // ?Alloc@CQ_EndGameFocalSitesScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Declaration and
    // in-class Alloc body only, no layout change.
public:
    CQ_EndGameFocalSitesScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);    // 0x00D2A820
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_EndGameFocalSitesScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(68, sizeof(NScript::CQ_EndGameFocalSitesScript) == 0x94);
FABLE_STATIC_ASSERT_AT(69, sizeof(NScript::CQ_EndGameFocalSitesScript::CEndGameScythe) == 0x1c);
#ifdef FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_JACKOFBLADES
// Retail opt-in (chunk 805): the nested entity CEndGameJackOfBlades (Ego_r.pdb CEndGameJackOfBlades, 28 bytes: CEntityScriptBase
// 0x14, ParentClass +0x14, PMasterData +0x18; the Alloc 0x00D2C260 allocates 0x1c). Entity vtable 0x012CC2E8 (stored by the Alloc):
// 0 scalar deleting dtor 0x00D2C320, 1 Main 0x00D2D930, 2 Init 0x00D2C310, 3 GetParentScript 0x00D2C300; Ego_r.pdb
// ?Main@CEndGameJackOfBlades@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ (private), ?Alloc@CEndGameJackOfBlades@..@@SI..
namespace NScript {
class CQ_EndGameFocalSitesScript::CEndGameJackOfBlades : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_EndGameFocalSitesScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D2C260
    virtual CScriptBase* GetParentScript() const;                        // slot 3 0x00D2C300
private:
    virtual void Main();                                                 // slot 1 0x00D2D930
    virtual void Init();                                                 // slot 2 0x00D2C310
protected:
    NScript::CQ_EndGameFocalSitesScript & ParentClass;                   // +0x14
    NScript::CQ_SunnyvaleMasterData * PMasterData;                       // +0x18
};
}
FABLE_STATIC_ASSERT_AT(88, sizeof(NScript::CQ_EndGameFocalSitesScript::CEndGameJackOfBlades) == 0x1c);
#endif

#ifdef FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_SCARLETROBE
// Retail opt-in (NF205, 2026-11-20): the nested entity CEndGameScarletRobe (Ego_r.pdb CEndGameScarletRobe, 28 bytes: CEntityScriptBase
// 0x14, ParentClass +0x14, PMasterData +0x18; the Alloc 0x00D2CF80 installs entity vtable 0x012CC428, slot 1 Main 0x00D2D060);
// Ego_r.pdb / FableWin.pdb ?Main@CEndGameScarletRobe@CQ_EndGameFocalSitesScript@NScript@@EAEXXZ (private). Main reads
// ParentClass.JackLeaves (+0x81). Declaration only; the shape of CEndGameJackOfBlades above.
namespace NScript {
class CQ_EndGameFocalSitesScript::CEndGameScarletRobe : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_EndGameFocalSitesScript&, CScriptDataBase*, const CScriptThing&);   // 0x00D2CF80
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();                                                 // slot 1 0x00D2D060
    virtual void Init();
protected:
    NScript::CQ_EndGameFocalSitesScript & ParentClass;                   // +0x14
    NScript::CQ_SunnyvaleMasterData * PMasterData;                       // +0x18
};
}
#endif

#ifdef FABLE_RETAIL_END_GAME_BATTLE_MINION_PASS29
namespace NScript {
class CQ_EndGameFocalSitesScript::CBattleMinion : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_EndGameFocalSitesScript&, CScriptDataBase*, const CScriptThing&);
#ifdef FABLE_RETAIL_END_GAME_BATTLE_MINION_TEST_DECLS
    // Test only: the entity constructor the landed Alloc 0x00D2C340 expands, and the implicit virtual destructor.
    CBattleMinion(CQ_EndGameFocalSitesScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent), PMasterData((CQ_SunnyvaleMasterData*)data) { }
    virtual ~CBattleMinion();
#endif
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
protected:
    CQ_EndGameFocalSitesScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
};
}
#endif
#ifdef FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_CPERMANENTBARRIER_ALLOC_INCLASS
// Opt-in (agent T1B1, 2026-12-08, row 0x00D2D730): the nested entity CPermanentBarrier (Ego_r.pdb CPermanentBarrier: CEntityScriptBase 0x14,
// ParentClass +0x14 (CQ_EndGameFocalSitesScript*), PMasterData +0x18, particle_effectVector +0x1c, MyMarkerVector +0x28 (Dinkumware 16 bytes
// there, STLport 12 here), retail 0x34 = the Alloc's push 34h). Alloc defined in the class (NESTED_ALLOC_FORM.md: FableWin.pdb marks every
// nested entity-script Alloc inline), so a row taking its address emits it pick-any:
// ?Alloc@CPermanentBarrier@CQ_EndGameFocalSitesScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// (Ego_r.pdb + FableWin.pdb). The ctor is the landed row 0x00D2D7B0's
// ??0CPermanentBarrier@CQ_EndGameFocalSitesScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z. Virtuals: FableWin.pdb
// ?GetParentScript@..@@UBEPAVCScriptBase@@XZ (public), ?Init@..@@EAEXXZ and Ego_r.pdb + FableWin.pdb ?Main@..@@EAEXXZ (private).
// Declarations and the in-class Alloc only.
#include "stlport/fable_containers.h"
namespace NScript {
class CQ_EndGameFocalSitesScript::CPermanentBarrier : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_EndGameFocalSitesScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CPermanentBarrier(parent, data, me)); }
    CPermanentBarrier(CQ_EndGameFocalSitesScript& parent, CScriptDataBase* data, const CScriptThing& me);   // 0x00D2D7B0
#ifdef FABLE_RETAIL_CQ_ENDGAMEFOCALSITESSCRIPT_CPERMANENTBARRIER_EMIT_VFTABLE
    // Opt-in (row 0x00D2D900, the deleting destructor; C_SCRIPTNAMES_1). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so
    // that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CPermanentBarrier(CGameScriptInterfaceBase& game, const CScriptThing& me, EmitVftable*) : CEntityScriptBase(game, me) { }
#endif
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    virtual void Init();
protected:
    CQ_EndGameFocalSitesScript* ParentClass;                             // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    std::vector<CScriptThing> particle_effectVector;                     // +0x1c
    std::vector<CScriptThing> MyMarkerVector;                            // +0x28
};
}
FABLE_STATIC_ASSERT_AT(178, sizeof(NScript::CQ_EndGameFocalSitesScript::CPermanentBarrier) == 0x34);
#endif
#endif // FABLE_RETAIL_NSCRIPT
#endif // FABLE_ENGINE_CQ_ENDGAMEFOCALSITESSCRIPT_H
