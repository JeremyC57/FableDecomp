#ifndef FABLE_ENGINE_CV_ARCHERYCOMPETITIONSCRIPT_H
#define FABLE_ENGINE_CV_ARCHERYCOMPETITIONSCRIPT_H
// Original Ego_r TPI0x13011, native child vtable012e3178 and fields in00e36d50.
// Layout: original complete owner data, base0x48; child offsets match donor exactly.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_ArcheryCompetitionScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_VIRTUALS
    // Opt-in (row 0x00E32350): slot 1 of the class table 0x012E2EE4; names in Ego_r.pdb, FableWin.pdb, Ego_d.pdb.
public:
    virtual void RegisterMain();                                         // 0x00E324A0 (slot 1)
#endif
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_EMIT_VFTABLE
public:
    // Opt-in (row 0x00E37660, the deleting destructor; C_SCRIPTNAMES_1). Fidelity: scaffolding, not retail -- a constructor without a retail counterpart, so
    // that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
    struct EmitVftable;
    CV_ArcheryCompetitionScript(CScriptDataBase* data, CGameScriptInterfaceBase& game, EmitVftable*) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game) { }
    virtual void RegisterMain();   // slot 1 of the class table 0x012E2EE4: 0x00E324A0; ?RegisterMain@CV_ArcheryCompetitionScript@NScript@@UAEXXZ in both PDB name sets
#endif
public:
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_CTOR
    // NF174 (q4102): Ego_r.pdb / FableWin.pdb ??0CV_ArcheryCompetitionScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    //   (0x00E32350; vtable 0x012E2EE4). Declaration only.
    CV_ArcheryCompetitionScript(CScriptDataBase*, CGameScriptInterfaceBase&);
#endif
    virtual void Main();
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    void CalculateScoreForHit(long,float);
    void UpdateHighScore(long);
    void UpdateGameScore();
    void AddArcheryQuestInfo();
    void RemoveArcheryQuestInfo();
    void WatchForQuestFinished();
    void WatchForOwnerKilled();
    void WatchForSignpostConditions();
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_DOCOUNTDOWN
    void DoCountDown(long);
#endif
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_OWNERMAIN
    // wfE2 (row 0x00E33EA0 CAC_Owner::Main): Ego_r.pdb / FableWin.pdb ?ResetRandomSpeechTime@...@QAEXXZ (0x00E337C0, landed),
    // ?WatchForAttack@...@QAEXVCScriptThing@@@Z, ?DoTimesUp@...@QAEXABVCScriptThing@@AAVCScriptGameResourceObjectScriptedThingBase@@@Z.
    void ResetRandomSpeechTime();
    void WatchForAttack(CScriptThing);
    void DoTimesUp(const CScriptThing&, CScriptGameResourceObjectScriptedThingBase&);
#endif

    long Score; // +0x48
    bool IsOwnerDead; // +0x4c
    bool PrizeAlreadyGot; // +0x4d
    bool QuestActivated; // +0x4e
    bool AttackedByHero; // +0x4f
    bool GiveAttackWarning; // +0x50
    bool QuestFinished; // +0x51
    bool WelcomeComplete; // +0x52
    bool Pickpocketed; // +0x53
    long DummyCounter; // +0x54
    long ArcheryHighScoreInfoID; // +0x58
    long ArcheryGameScoreInfoID; // +0x5c
    long ArcheryGameTimerID; // +0x60
    bool SteppedOut; // +0x64
    bool UsedMagic; // +0x65
    bool ShotOwner; // +0x66
    bool GivenReallyCoolPrize; // +0x67
    bool GivenFirstHighScorePrize; // +0x68
    bool AddedReallyCoolPrizeToOwner; // +0x69
    bool AddedFirstHighScorePrizeToOwner; // +0x6a
    CTimer GameTimeLeft; // +0x6c
    CTimer RandomSpeechTimer; // +0x70
    CCharString RandomSpeech[10]; // +0x74
    enum { POWER_LEVEL_LOW=0, POWER_LEVEL_MEDIUM=1, POWER_LEVEL_HIGH=2, POWER_LEVEL_MAX_LEVELS=3 } ScorePowerLevel; // +0x9c
    enum { CONTEST_WAITING=0, CONTEST_COUNTDOWN=1, CONTEST_FINISHED=2, CONTEST_STARTED=3 } ContestState; // +0xa0
    class CAC_DummyMoving : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_ArcheryCompetitionScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        NScript::CV_ArcheryCompetitionScript & ParentClass; // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData; // +0x18
    private:
        long PointsValue; // +0x1c
    private:
        long Steps; // +0x20
    private:
        virtual void Init();
    private:
        virtual void Main();
    };
    class CAC_DummyStatic : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_ArcheryCompetitionScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        NScript::CV_ArcheryCompetitionScript & ParentClass; // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData; // +0x18
    private:
        long PointsValue; // +0x1c
    private:
        virtual void Init();
    private:
        virtual void Main();
    };
    class CM_AC_DummyMoving : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_ArcheryCompetitionScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        NScript::CV_ArcheryCompetitionScript & ParentClass; // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData; // +0x18
    private:
        virtual void Init();
    private:
        virtual void Main();
    };
    class CM_AC_DummyStatic : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_ArcheryCompetitionScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        NScript::CV_ArcheryCompetitionScript & ParentClass; // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData; // +0x18
    private:
        virtual void Init();
    private:
        virtual void Main();
    };
    class CAC_Owner : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_CAC_OWNER_CTOR
    // Opt-in (row 0x00E335B0): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CAC_Owner@CV_ArcheryCompetitionScript@NScript@@.
public:
    CAC_Owner(CV_ArcheryCompetitionScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_ArcheryCompetitionScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        NScript::CV_ArcheryCompetitionScript & ParentClass; // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData; // +0x18
    private:
        long lastRandomSpeechIdx1; // +0x1c
    private:
        long lastRandomSpeechIdx2; // +0x20
    private:
        virtual void Init();
    private:
        virtual void OnPredicateFail();
    private:
        virtual void Main();
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_OWNERMAIN
    private:
        CCharString GetRandomSpeech();   // Ego_r.pdb ?GetRandomSpeech@CAC_Owner@CV_ArcheryCompetitionScript@NScript@@AAE?AVCCharString@@XZ
#endif
    };
    class CAC_HighScorePost : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_ArcheryCompetitionScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        NScript::CV_ArcheryCompetitionScript & ParentClass; // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData; // +0x18
    private:
        CScriptThing HighScorePost; // +0x1c
    private:
        virtual void Init();
    private:
        virtual void OnPredicateFail();
    private:
        virtual void Main();
    };
#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00E37630 NScript::CV_ArcheryCompetitionScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88 form): the
    // constructor 0x00E32350 ??0CV_ArcheryCompetitionScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public, user-declared) and the script factory
    // ?Alloc@CV_ArcheryCompetitionScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z (Ego_r.pdb +
    // FableWin.pdb; public static __fastcall), defined in the class so that a row taking its address emits it pick-any. The constructor is
    // also declared under `#ifdef FABLE_RETAIL_CV_ARCHERYCOMPETITIONSCRIPT_CTOR`: define only one of the two. Declaration and in-class
    // Alloc body only, no layout change.
public:
    CV_ArcheryCompetitionScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00E32350
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CV_ArcheryCompetitionScript(data, game); }
#endif
};
}
FABLE_STATIC_ASSERT_AT(150, sizeof(NScript::CV_ArcheryCompetitionScript) == 0xa4);
FABLE_STATIC_ASSERT_AT(151, sizeof(NScript::CV_ArcheryCompetitionScript::CAC_DummyMoving) == 0x24);
#endif
