#ifndef FABLE_ENGINE_CQ_TRADERESCORTSCRIPT_H
#define FABLE_ENGINE_CQ_TRADERESCORTSCRIPT_H
// Original Ego_r TPI1257d/1258d; retail base shrinks0x14, owner0x7c, CEndTrader0x20.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_TraderEscortScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum ETraderComment { TRADER_COMMENT_SINGLE=0, TRADER_COMMENT_MULTIPLE=1, TRADER_COMMENT_ATTACKED_SPEECH=2 };
    enum EInfectedState { INFECTED_NONE=0, INFECTED_ONLY_JUST=1, INFECTED_LOW=2, INFECTED_MEDIUM=3, INFECTED_HIGH=4, INFECTED_MAX=5 };
    enum ETRADER_STATE { TRADER_STATE_NONE=0, TRADER_STATE_JUST_ATTACKED=1, TRADER_STATE_FOLLOWING=2, TRADER_STATE_SCARED=3, TRADER_STATE_MAX=4 };
    CTimer CommentTimer;
    long BalverinesToSurpriseHeroNeeded;
    long TradersStillAliveCounter;
    bool InfectedTraderCanGetUp;
    bool TradersShouldBeScared;
    bool IntroFinished;
    bool FollowInfoGiven;
    bool EndStarted;
    bool SavedInMiddle;
    bool SavedNearEnd;
    long IncubationTimeLow;
    long IncubationTimeMedium;
    long IncubationTimeHigh;
    long TraderPickpocketedCount;
    bool MissionSucceeded;
    bool MissionFailed;
    bool QuestStartScreened;
    bool GoneWrongWay;
    bool ShownBalverine;
    bool ShownEarthTroll;
    long TimesBantered;
    CCharString TraderToTalk;
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
    virtual void OnPersist(CPersistContext&);
    void WatchForMissionRules();
    void WatchForSurprisingBalverines();
    bool MakeTraderComment(const CCharString&,const CScriptThing&,ETraderComment);
    void TurnToBalv(CScriptThing);
    void WatchForPickpocketing(CScriptThing);
    class CEndTrader : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool EndingCanStart;
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CDW5_Balv : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CDW5_Bandit : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CMagicBarrier : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CDarkwoodRockTroll : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_CDARKWOODROCKTROLL_CTOR
    // Opt-in (row 0x00E03A50): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CDarkwoodRockTroll@CQ_TraderEscortScript@NScript@@.
public:
    CDarkwoodRockTroll(CQ_TraderEscortScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long HealthBarID;
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CRockTrollTrigger : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool RockTrollSpawned;
        virtual void Init();
        virtual void Main();
    };
    class CBanditCronies : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CTE_BanditLeader : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CDarkwoodBalverineTrader : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CDarkwoodAssassinSpawn : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CTraderComment : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CInfectedBalverine : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CFleshEatingBalverine : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CDarkwoodTrader : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_ALLOC_INCLASS
        // Opt-in (agent BEH4, 2026-12-06, row 0x00E015F0; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script
        // Alloc inline, 581 of 581): ?Alloc@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
        // (Ego_r.pdb + FableWin.pdb), defined in the class so a row taking its address emits it pick-any; needs _DARKWOODTRADER_CTOR (the ctor 0x00E01670). The #else line is the
        // unchanged default declaration. No layout change.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CDarkwoodTrader(parent, data, me)); }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_CTOR
        CDarkwoodTrader(CQ_TraderEscortScript&,CScriptDataBase*,const CScriptThing&);  // 0x00E01670 ??0CDarkwoodTrader@CQ_TraderEscortScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z (Ego_r.pdb + FableWin.pdb)
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_TraderEscortScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long Infected;
        long BrainState;
        long CurrentAIState;
        long PreviousAIState;
        CTimer IncubationTime;
        long TraderHealthID;
        bool GreetedBuddy;
        bool LeadToCamp;
        bool InSafeZone;
        CTimer RegulateFollowStateComment;
        CTimer RegulateBanterComment;
#ifdef FABLE_RETAIL_CQ_TRADERESCORTSCRIPT_DARKWOODTRADER_SETBRAINSTATE
        void SetBrainState(long);  // 0x00E0A510 ?SetBrainState@CDarkwoodTrader@CQ_TraderEscortScript@NScript@@AAEXJ@Z (Ego_r.pdb + FableWin.pdb)
#endif
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
};
}
FABLE_STATIC_ASSERT_AT(238, sizeof(NScript::CQ_TraderEscortScript)==0x7c);
FABLE_STATIC_ASSERT_AT(239, sizeof(NScript::CQ_TraderEscortScript::CEndTrader)==0x20);
#endif
