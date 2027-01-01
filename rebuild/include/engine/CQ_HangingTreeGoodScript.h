#ifndef FABLE_ENGINE_CQ_HANGINGTREEGOODSCRIPT_H
#define FABLE_ENGINE_CQ_HANGINGTREEGOODSCRIPT_H
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
#include "fable_string.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
// Layout: original complete PDB field order, native base0x48 and twelve-byte vectors.
// Retail opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT (chunk 744): the remaining PDB methods (Ego_r/FableWin name sets, all
// ...@CQ_HangingTreeGoodScript@NScript@@QAE..) with their retail addresses, and the ten nested entity scripts the Main 0x00D6F4B0
// binds (FableWin/Ego_r ?Alloc@CHTG_*@CQ_HangingTreeGoodScript@NScript@@SI...; Alloc address = the ClassAllocFunc stored by Main).
// Requires engine/CEntityScriptBase.h and engine/CCountedPointer.h before the include. The default text is unchanged.
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HangingTreeGoodScript:public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HangingTreeGoodScript(CScriptDataBase*,CGameScriptInterfaceBase&);
#ifndef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_IMPLICIT_DTOR   // retail: the compiler's own, 0x00D782E0 stores no class table
    virtual ~CQ_HangingTreeGoodScript();
#endif
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    bool UpdateWayPoint();
    void ReassignLeader();
    void WatchForHeroNearExit();
    void SpawnParty(long RemainingGuards,CScriptThing& SpawnPoint);
#ifdef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT
    void RemoveDregs();                                                  // 0x00D6FD00
    void CleanUp();                                                      // 0x00D72B70
    void RemoveParty(bool);                                              // 0x00D732F0
    void DoMission();                                                    // 0x00D74430
    void WatchForMissionEnd();                                           // 0x00D74CE0
    void MonitorHeroProximity();                                         // 0x00D74D30
    void FinalRound();                                                   // 0x00D75060
    void SetGuardsHealth();                                              // 0x00D766C0
    void DoConversations();                                              // 0x00D767F0
    void GetGuardsHealth();                                              // 0x00D77340
    void MonitorRegionPresence();                                        // 0x00D773E0
    void DoCutscene(long);                                               // 0x00D77690
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_PASS32
    class CHTG_Prisoner;
#else
    class CHTG_Prisoner : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };
#endif           // 0x00D71980
#ifdef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_GUARD
    class CHTG_Guard;                                                    // defined below (chunk 805 opt-in)
#else
    class CHTG_Guard : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };              // 0x00D70520
#endif
    class CHTG_AmbushPoint : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };        // 0x00D6FD70
    class CHTG_AmbushPointRear : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };    // 0x00D6FF30
    class CHTG_AmbushPointCond : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };    // 0x00D6FE50
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_BACKUP_PASS33
    // FableWin type 12C04 and SpawnEnemies at 00D736B0.
    void SpawnEnemies(const C3DVector& position, CCharString name, long count);
    class CHTG_AmbushPointBackup : public CEntityScriptBase {
    protected:
        CQ_HangingTreeGoodScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    public:
        CHTG_AmbushPointBackup(CQ_HangingTreeGoodScript&, CScriptDataBase*, const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&, CScriptDataBase*, const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    private:
        virtual void Main();
    };
#else
    class CHTG_AmbushPointBackup : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };  // 0x00D70010
#endif
#ifdef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS
    class CHTG_Executioner;                                              // defined below (agent T1B1 opt-in)
#else
    class CHTG_Executioner : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };        // 0x00D731A0
#endif
#ifdef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS
    class CHTG_Audience;                                                 // defined below (agent T1B4 opt-in)
#else
    class CHTG_Audience : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };           // 0x00D720E0
#endif
    class CHTG_Boss : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };               // 0x00D724D0
    class CHTG_FreedomFighter : public CEntityScriptBase { public: static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); };     // 0x00D700E0
#endif
    bool LeaderSpokenTo; // +0x48
    bool PartySuccessfullySetUp; // +0x49
    bool MissionSucceeded; // +0x4a
    bool MissionFailed; // +0x4b
    bool SwitchingRegions; // +0x4c
    bool ReassignLeaderNow; // +0x4d
    bool PartyDefeated; // +0x4e
    bool SpawnHere; // +0x4f
    bool AtWayPoint; // +0x50
    bool HeroKilledPrisoner; // +0x51
    bool QuestStartScreenShown; // +0x52
    bool PartyReadyToTransition; // +0x53
    bool BanditYelledOut; // +0x54
    bool ExecutionerBeenAttacked; // +0x55
    bool ExecutionerBeenAttackedByHero; // +0x56
    bool BanditsFlee; // +0x57
    bool PrisonerEscaping; // +0x58
    bool ExitCutsceneStart; // +0x59
    long HTG_State; // +0x5c
    long CurrentWayPoint; // +0x60
    long CurrentGuards; // +0x64
    CScriptThing Leader; // +0x68
    CScriptThing Prisoner; // +0x74
    CScriptThing PartySpawnPoint; // +0x80
    CScriptThing ActiveWayPoint; // +0x8c
    CCharString CurrentLevel; // +0x98
    CCharString ReasonForFailing; // +0x9c
    std::vector<CScriptThing,std::allocator<CScriptThing> > CurrentEnemyVector; // +0xa0
    std::vector<CScriptThing,std::allocator<CScriptThing> > CurrentGuardVector; // +0xac
    std::vector<CCharString,std::allocator<CCharString> > RegionsWhereSpawned; // +0xb8
    std::vector<CCharString,std::allocator<CCharString> > AreasSpawnedIn; // +0xc4
    std::vector<float,std::allocator<float> > GuardsHealthVector; // +0xd0
#ifdef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00D78290 NScript::CQ_HangingTreeGoodScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // script factory ?Alloc@CQ_HangingTreeGoodScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    // (Ego_r.pdb + FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. Its
    // constructor 0x00D6EF20 ??0CQ_HangingTreeGoodScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb + FableWin.pdb) is
    // declared above. In-class Alloc body only, no layout change.
public:
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_HangingTreeGoodScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(89, sizeof(NScript::CQ_HangingTreeGoodScript)==0xdc);
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_PASS32
// FableWin TPI 12BC8. ParentClass is a protected reference at +0x14.
namespace NScript {
class CQ_HangingTreeGoodScript::CHTG_Prisoner : public CEntityScriptBase {
protected:
    CQ_HangingTreeGoodScript& ParentClass;
    CQ_SunnyvaleMasterData* PMasterData;
public:
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_FAMILY_PASS33
    // Inferred: FableWin module 23 flags the constructor, Alloc, GetParentScript,
    // Init, OnPredicateFail and Main inline. The factory installs 012d28a0.
    CHTG_Prisoner(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(parent.Game, me), ParentClass(parent)
    {
        PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
    }
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
        CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me)
    {
        return CCountedPointer<CEntityScriptBase>(new CHTG_Prisoner(parent, data, me));
    }
#else
    CHTG_Prisoner(CQ_HangingTreeGoodScript&, CScriptDataBase*, const CScriptThing&);
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&, CScriptDataBase*, const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_FAMILY_PASS33
    virtual CScriptBase* GetParentScript() const { return &ParentClass; }
#else
    virtual CScriptBase* GetParentScript() const;
#endif
    CQ_SunnyvaleMasterData* GetMasterData();
private:
    CScriptThing ChopBlockMarker;
    bool ReturningToParty;
    bool GuardsCalledAfterMe;
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_FAMILY_PASS33
    virtual void Init()
    {
        Game.MiniMapAddMarker(Me, "HUD_ORB_QUEST_CORE");
        GuardsCalledAfterMe = false;
    }
#else
    virtual void Init();
#endif
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_FAMILY_PASS33
    virtual void OnPredicateFail()
    {
        if (Me.MsgIsKilledBy("SCRIPT_NAME_HERO")) {
            ParentClass.HeroKilledPrisoner = true;
            ParentClass.MissionSucceeded = true;
            return;
        }
        if (Me.MsgIsKilledBy("HTG_Executioner")) {
            ParentClass.MissionSucceeded = true;
            return;
        }
        if (Me.MsgIsKilledBy(""))
            ParentClass.MissionFailed = true;
    }
#else
    virtual void OnPredicateFail();
#endif
#ifdef FABLE_RETAIL_HANGINGTREEGOOD_PRISONER_MAIN_PASS33
    virtual void Main()
    {
        {
            CIsThingAlive filter(Me);
            SetPredicate(filter);
        }
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
        CScriptGameResourceObjectScriptedThingBase prisoner;
        if (prisoner.IsValid())
            prisoner.Release();
        while (!Game.StartScriptingEntity(Me, prisoner, (EScriptAIPriority)4)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        CScriptThing exitPoint;
        Game.EntitySetAsHavingBoundHands(Me, true);
        Game.SetIsThingForcePushable(Me, false);
        while (!ParentClass.PartySuccessfullySetUp) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
        if (IsActiveThreadTerminating())
            return;
        while (ParentClass.HTG_State != 7) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (ParentClass.HTG_State == 2) {
                if (IsActiveThreadTerminating())
                    return;
                prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
                while (ParentClass.HTG_State == 2) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            } else if (ParentClass.HTG_State == 5) {
                if (IsActiveThreadTerminating())
                    return;
                exitPoint = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
                GuardsCalledAfterMe = false;
                prisoner.ClearCommands();
                if (exitPoint.IsAlive() && exitPoint.GetName() != "NoQuestRoute") {
                    if (IsActiveThreadTerminating())
                        return;
                    while (ParentClass.HTG_State == 5) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating())
                            return;
                        if (!GuardsCalledAfterMe && !ReturningToParty
                            && IsDistanceBetweenThingsOver(Me, ParentClass.Leader, 12.0f)) {
                            long conversation = Game.AddNewConversation(ParentClass.Leader, false, false);
                            Game.AddPersonToConversation(conversation, Game.GetHero());
                            Game.AddLineToConversation(conversation, "TEXT_QST_030_GUARD_PRISONER_ESCAPING", false, ParentClass.Leader, Game.GetHero());
                            GuardsCalledAfterMe = true;
                        } else if (!prisoner.IsPerformingScriptTask()) {
                            prisoner.MoveToPosition(exitPoint.GetPos(), 0.0f, (EScriptEntityMoveType)0, false, true);
                            ParentClass.PrisonerEscaping = true;
                            ReturningToParty = false;
                        } else if (IsDistanceBetweenThingsUnder(Me, exitPoint, 1.5f)) {
                            FadeOutAndKillEntity(Me, 0.5f, true, true);
                            ParentClass.BanditsFlee = true;
                            Game.Pause(10.0f);
                            ParentClass.ReasonForFailing = "TEXT_QST_030_FAILURE_PRISONER_ESCAPED";
                            ParentClass.MissionFailed = true;
                        } else {
                            bool closeToHero = IsDistanceBetweenThingsUnder(Me, Game.GetHero(), 3.0f);
                            if (closeToHero && !ReturningToParty) {
                                prisoner.ClearCommands();
                                prisoner.FollowThing(ParentClass.Leader, 1.0f, true);
                                if (GuardsCalledAfterMe) {
                                    long conversation = Game.AddNewConversation(Me, false, false);
                                    Game.AddLineToConversation(conversation, "TEXT_QST_030_PRISONER_RETURNING", false, Me, Game.GetHero());
                                    GuardsCalledAfterMe = false;
                                }
                                ReturningToParty = true;
                                ParentClass.PrisonerEscaping = false;
                            } else if (ReturningToParty && IsDistanceBetweenThingsOver(Me, Game.GetHero(), 4.0f)) {
                                prisoner.ClearCommands();
                                ReturningToParty = false;
                            }
                        }
                    }
                    if (IsActiveThreadTerminating())
                        return;
                    prisoner.ClearCommands();
                }
            } else {
                if (IsActiveThreadTerminating())
                    return;
                prisoner.ClearCommands();
                while (ParentClass.HTG_State != 2 && ParentClass.HTG_State != 7) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
            }
        }
        if (IsActiveThreadTerminating())
            return;
        prisoner.ClearCommands();
        if (prisoner.IsValid())
            prisoner.Release();
        for (;;) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
        }
    }
#else
    virtual void Main();
#endif
};
FABLE_STATIC_ASSERT_AT(32171, sizeof(CQ_HangingTreeGoodScript::CHTG_Prisoner) == 0x2c);
}
#endif

#if defined(FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT) && defined(FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_GUARD)
// Retail opt-in FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_GUARD (chunk 805): the full CHTG_Guard entity (needs
// FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT). Ego_r.pdb layout (struct_layouts_egor.tsv): 28 bytes, ParentClass +0x14, PMasterData +0x18,
// no own members; the Alloc 0x00D70520 allocates 0x1c. Entity vtable 0x012D27A8 (stored by the Alloc): 0 scalar deleting dtor
// 0x00D706C0, 1 Main 0x00D706E0, 2 Init 0x00D705D0, 3 GetParentScript 0x00D705C0, 4 OnPersist (base 0x00CDEBC0), 5 OnPredicateFail
// 0x00D70650 (Ego_r ?Main/?Init/?OnPredicateFail/?OnInterrupted@CHTG_Guard@CQ_HangingTreeGoodScript@NScript@@EAEXXZ, private).
namespace NScript {
class CQ_HangingTreeGoodScript::CHTG_Guard : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript&,CScriptDataBase*,const CScriptThing&); // 0x00D70520
    virtual CScriptBase* GetParentScript() const;                        // 0x00D705C0
private:
    virtual void Main();                                                 // 0x00D706E0
    virtual void Init();                                                 // 0x00D705D0
    virtual void OnPredicateFail();                                      // 0x00D70650
    virtual void OnInterrupted();                                        // 0x00D706B0
protected:
    CQ_HangingTreeGoodScript& ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
};
}
FABLE_STATIC_ASSERT_AT(111, sizeof(NScript::CQ_HangingTreeGoodScript::CHTG_Guard)==0x1c);
#endif
#if defined(FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT) && defined(FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_ALLOC_INCLASS)
// Opt-in (agent T1B1, 2026-12-08, row 0x00D731A0): the full CHTG_Executioner entity (needs FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT). Ego_r.pdb
// layout (struct_layouts_egor.tsv CHTG_Executioner, 44 bytes): CEntityScriptBase 0x14, ParentClass +0x14 (CQ_HangingTreeGoodScript*), PMasterData
// +0x18, AudienceMembers +0x1c (Dinkumware 16-byte vector there, STLport 12 here: retail 0x28, the Alloc's push 28h). Alloc defined in the class
// (NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script Alloc inline; Ego_r.pdb + FableWin.pdb
// ?Alloc@CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z),
// so a row taking its address emits it pick-any. Ctor: the landed row 0x00D73220's
// ??0CHTG_Executioner@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z. Virtuals: FableWin.pdb
// ?GetParentScript@..@@UBEPAVCScriptBase@@XZ (public); Ego_r.pdb + FableWin.pdb ?Main / ?Init / ?OnPredicateFail@..@@EAEXXZ (private).
namespace NScript {
class CQ_HangingTreeGoodScript::CHTG_Executioner : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CHTG_Executioner(parent, data, me)); } // 0x00D731A0
    CHTG_Executioner(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me); // 0x00D73220
#ifdef FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_EXECUTIONER_EMIT_VFTABLE
    // Opt-in (row 0x00D732C0, the deleting destructor; C_SCRIPTNAMES_1). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so
    // that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CHTG_Executioner(CGameScriptInterfaceBase& game, const CScriptThing& me, EmitVftable*) : CEntityScriptBase(game, me) { }
#endif
    virtual CScriptBase* GetParentScript() const;
private:
    virtual void Main();
    virtual void Init();
    virtual void OnPredicateFail();
protected:
    CQ_HangingTreeGoodScript* ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    std::vector<CScriptThing> AudienceMembers;                           // +0x1c
};
}
#endif
#if defined(FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT) && defined(FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT_AUDIENCE_INCLASS)
// Opt-in (agent T1B4, 2026-12-08, run p0d72160 / row 0x00D720E0): the full CHTG_Audience entity (needs FABLE_RETAIL_CQ_HANGINGTREEGOODSCRIPT), the
// CHTG_Executioner form above. Ego_r.pdb layout (struct_layouts_egor.tsv CHTG_Audience, 64 bytes = the Alloc's push 40h): CEntityScriptBase 0x14,
// ParentClass +0x14 (CQ_HangingTreeGoodScript*), PMasterData +0x18, ChopBlockMarker +0x1c, ExecutionerGuy +0x28, PrisonerGuy +0x34 (CScriptThing).
// Alloc defined in the class (NESTED_ALLOC_FORM.md; Ego_r.pdb 0x00D8FAB0 + FableWin.pdb 0x037926D0
// ?Alloc@CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z),
// so a row taking its address emits it pick-any. Ctor: Ego_r.pdb 0x00D8F9E0 + FableWin.pdb 0x03792790
// ??0CHTG_Audience@CQ_HangingTreeGoodScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z, out of line in retail at 0x00D72160.
// Virtuals (entity vtable 0x012D292C: 0 ??_G 0x00D728D0, 1 Main 0x00D72200, 2 Init 0x00D721F0, 3 GetParentScript 0x00D721E0, 4..6 the base's):
// FableWin.pdb ?GetParentScript@..@@UBEPAVCScriptBase@@XZ (public); FableWin.pdb ?Init / Ego_r + FableWin ?Main@..@@EAEXXZ (private).
// Declarations only, besides the in-class Alloc body; no change to any existing class.
namespace NScript {
class CQ_HangingTreeGoodScript::CHTG_Audience : public CEntityScriptBase {
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CHTG_Audience(parent, data, me)); } // 0x00D720E0
    CHTG_Audience(CQ_HangingTreeGoodScript& parent, CScriptDataBase* data, const CScriptThing& me); // 0x00D72160
    virtual CScriptBase* GetParentScript() const;                        // 0x00D721E0
private:
    virtual void Main();                                                 // 0x00D72200
    virtual void Init();                                                 // 0x00D721F0
protected:
    CQ_HangingTreeGoodScript* ParentClass;                               // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                                 // +0x18
    CScriptThing ChopBlockMarker;                                        // +0x1c
    CScriptThing ExecutionerGuy;                                         // +0x28
    CScriptThing PrisonerGuy;                                            // +0x34
};
}
#endif
#endif
