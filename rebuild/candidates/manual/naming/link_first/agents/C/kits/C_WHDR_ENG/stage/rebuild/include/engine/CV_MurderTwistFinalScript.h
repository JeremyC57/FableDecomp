#ifndef FABLE_ENGINE_CV_MURDERTWISTFINALSCRIPT_H
#define FABLE_ENGINE_CV_MURDERTWISTFINALSCRIPT_H
// Retail model (chunk 746, 2026-11-04): NScript::CV_MurderTwistFinalScript (Ego_r.pdb TPI CV_MurderTwistFinalScript, 0xA4)
// with its four entity classes. Retail sizes: factory 0x00EB6A60 `push 88h` (level script 0x88); entity Allocs 0x00EAED10 /
// 0x00EB1F80 / 0x00EB3C60 / 0x00EB5450.
// Layout (retail code; Ego_r offsets run 0x14 high, 0x18 high after the 12-byte STLport Guards vector): SheriffState +0x48,
// AssassinState +0x4C, TaskDeclined +0x50, PreemptiveAttackInProgress +0x51, Sheriff +0x54, Guards +0x60, seh_Sheriff +0x6C,
// seh_Guards +0x7C (ctor 0x00EAE910, OnPersist 0x00EB6520). Entity members equal Ego_r (CEntityScriptBase 0x14): ParentClass
// +0x14, PMasterData +0x18, MyEntityHandle +0x1C, then the per-class members (0x00EB2900 NextLine +0x2C / Name +0x34,
// 0x00EAF810 AttractTimer +0x2C / NextLine +0x30 / flags +0x34..+0x37).
// Methods: Ego_r.pdb / FableWin.pdb name sets (class key V, nested in CV_MurderTwistFinalScript, namespace NScript); the
// entity Do* members are private (AAE), Init / Main / OnPredicateFail / OnPersist private virtual (EAE).
// Enumerators of ESheriffState / EAssassinState are not in either PDB dump: descriptive names.
// Contract: the includer defines FABLE_RETAIL_NSCRIPT, FABLE_RETAIL_CLEVELSCRIPTBASE, FABLE_RETAIL_BASE_OBJECT and
// FABLE_RETAIL_CCHARSTRING first.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CTimer.h"
#include "stlport/fable_containers.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_MurderTwistFinalScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum ESheriffState { SHERIFF_STATE_0=0, SHERIFF_STATE_1=1, SHERIFF_STATE_2=2, SHERIFF_STATE_3=3 };
    enum EAssassinState { ASSASSIN_STATE_0=0, ASSASSIN_STATE_1=1, ASSASSIN_STATE_2=2, ASSASSIN_STATE_3=3 };
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*,CGameScriptInterfaceBase&);
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
    virtual void OnPersist(CPersistContext&);
    bool DoesAssassinTrustHero();                                        // 0x00EB03A0
    bool DoesSheriffTrustHero();
    bool HasHeroEnflamedEntity(const CScriptThing&);                     // 0x00EB07D0
    void WaitForEnflameReactionIfNecessary(const CScriptThing&);         // 0x00EB0700
    void PlayBeingRumbledCutscene();                                     // 0x00EAF1E0
    ESheriffState  SheriffState;                                         // +0x48
    EAssassinState AssassinState;                                        // +0x4C
    bool TaskDeclined;                                                   // +0x50
    bool PreemptiveAttackInProgress;                                     // +0x51
    CScriptThing Sheriff;                                                // +0x54
    std::vector<CScriptThing> Guards;                                    // +0x60
    CScriptGameResourceObjectScriptedThingBase seh_Sheriff;              // +0x6C
    std::vector<CScriptGameResourceObjectScriptedThingBase> seh_Guards;  // +0x7C
#ifdef FABLE_RETAIL_MURDER_ASSASSIN_GUARD_PASS26
    // Both PDBs and native Init at 00EB5500 establish the member order and original types.
    class CMurderTwistAssassinGuard : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_ASSASSIN_GUARD_REGISTRATION_PASS33
        // Inferred: FableWin register_scripts and the 00eb5450 allocation.
        CMurderTwistAssassinGuard(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game, me), ParentClass(parent)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(data);
        }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
            CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me)
        {
            return CCountedPointer<CEntityScriptBase>(new CMurderTwistAssassinGuard(parent, data, me));
        }
#elif defined(FABLE_TEST_GHOST_GUARD_FACTORY_PASS33) && defined(FABLE_TEST_LINK_SUBJECT)
        CMurderTwistAssassinGuard(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(
            CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me);
#elif defined(FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTASSASSINGUARD_CTOR)   // Opt-in: only the two declarations; the unit defines both inline
        CMurderTwistAssassinGuard(CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);   // 0x00EB5450
#endif
        virtual CScriptBase* GetParentScript() const;
    protected:
        CV_MurderTwistFinalScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
        CScriptGameResourceObjectScriptedThingBase MyEntityHandle;
        unsigned long NextLine;
        bool HasBeenSpokenTo;
        bool PreemptiveAttackInProgress;
    private:
        virtual void Init();
#if defined(FABLE_RETAIL_ASSASSIN_GUARD_REGISTRATION_PASS33) || (defined(FABLE_TEST_GHOST_GUARD_FACTORY_PASS33) && defined(FABLE_TEST_LINK_SUBJECT))
        // Both original PDBs and slot 4 at 012f036c + 0x10, target 00eb69d0.
        virtual void OnPersist(CPersistContext&);
#endif
#ifdef FABLE_RETAIL_ASSASSIN_GUARD_REGISTRATION_PASS33
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            // Inferred: 00eb55df stores an unused conditional-temporary flag.
            // The folded expression is unknown. Without the flag Main loses eight bytes.
#if defined(_MSC_VER) && !defined(_DEBUG) && !defined(FABLE_PORTABLE)
            true ? void() : void(CIsThingAlive(Me));
#endif
            {
                CIsThingAlive filter(Me);
                SetPredicate(filter);
            // Inline-budget: block exit calls the complete destructor at 00e241b0.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (MyEntityHandle.IsValid()) MyEntityHandle.Release();
            while (!Game.StartScriptingEntity(Me, MyEntityHandle, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            bool trusts_hero = ParentClass.DoesAssassinTrustHero();
            while (ParentClass.AssassinState == ASSASSIN_STATE_0 || ParentClass.AssassinState == ASSASSIN_STATE_1) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (trusts_hero) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    DoAskingHeroToTalkToAssassin();
                } else {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    DoAskingHeroToTalkToAssassin();
                }
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (ParentClass.AssassinState == ASSASSIN_STATE_3) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                DoSayingThankYouToHero();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (ParentClass.AssassinState == ASSASSIN_STATE_2) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                AttackHero();
            }
            while (true) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
#else
        virtual void Main();
#endif
#ifdef FABLE_RETAIL_ASSASSIN_GUARD_ASK_PASS33
        // 00eb5750. Inline-budget: cancellation during or after a speech wait
        // leaves the pause scope, then calls the complete movie destructor.
        void DoAskingHeroToTalkToAssassin()
        {
            TRetVoid _Fail_Val;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptGameResourceObjectMovieBase speech_movie;
                {
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (HasBeenSpokenTo) {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (NextLine > 2) NextLine = 1;
                        CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_BUSY" + Me.GetDataString() + GFIntToCharString(NextLine);
                        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                            MyEntityHandle.Speak(Game.GetHero(),full_text_name,GROUP_SELECT_NONE,false,true,false);
                            while (MyEntityHandle.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) goto askBusy;
                            }
                            if (IsActiveThreadTerminating()) goto askFinished;
                        }
                        ++NextLine;
                    } else {
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                            MyEntityHandle.Speak(Game.GetHero(),"TEXT_QST_B07_HENCHMAN_BUSY" + Me.GetDataString(),GROUP_SELECT_NONE,false,true,false);
                            while (MyEntityHandle.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) goto askFirst;
                            }
                            if (IsActiveThreadTerminating()) goto askTalk;
                        }
                        HasBeenSpokenTo = true;
                    }
                }
                goto normalAsk;
            askBusy:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            askFinished:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            askFirst:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            askTalk:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            normalAsk:
                ;
            }
            if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
                 !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) &&
                !ParentClass.HasHeroEnflamedEntity(Me)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptGameResourceObjectMovieBase speech_movie;
                {
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (NextLine > 2) NextLine = 1;
                    CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_ATTACKED" + Me.GetDataString() + GFIntToCharString(NextLine);
                    if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                        MyEntityHandle.Speak(Game.GetHero(),full_text_name,GROUP_SELECT_NONE,false,true,false);
                        while (MyEntityHandle.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) goto hitBusy;
                        }
                        if (IsActiveThreadTerminating()) goto hitFinished;
                    }
                    ++NextLine;
                }
                goto normalHit;
            hitBusy:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            hitFinished:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            normalHit:
                ;
            }
        }
#else
        void DoAskingHeroToTalkToAssassin();
#endif
#ifdef FABLE_RETAIL_MURDER_ASSASSIN_GUARD_MAIN_PASS32
        // FableWin Main +0x227 and +0x26f, both classes' PDB publics.
#ifdef FABLE_RETAIL_ASSASSIN_GUARD_THANKS_PASS33
        // 00eb5d50. Inline-budget: cancellation exits after the pause guard use
        // the full movie destructor. Normal exits release the counted member.
        void DoSayingThankYouToHero()
        {
            TRetVoid _Fail_Val;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptGameResourceObjectMovieBase speech_movie;
                {
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (NextLine > 2) NextLine = 1;
                    CCharString full_text_name = "TEXT_QST_B07_HENCHMAN_THANKS" + Me.GetDataString() + GFIntToCharString(NextLine);
                    if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                        MyEntityHandle.Speak(Game.GetHero(), full_text_name, GROUP_SELECT_NONE, false, true, false);
                        while (MyEntityHandle.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating()) goto stopTalking;
                    }
                    ++NextLine;
                }
                goto talked;
            stopTalking:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            talked:
                ;
            }
            if ((Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                 (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") &&
                  !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) &&
                !ParentClass.HasHeroEnflamedEntity(Me)) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                CScriptGameResourceObjectMovieBase speech_movie;
                {
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(MyEntityHandle.GetScriptThing()) > 0.0f) {
                        MyEntityHandle.Speak(Game.GetHero(), "TEXT_QST_B07_HENCHMAN_DOUBLE_CROSSED" + Me.GetDataString(), GROUP_SELECT_NONE, false, true, false);
                        while (MyEntityHandle.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) goto stopAttack;
                        }
                        if (IsActiveThreadTerminating()) goto stopAttack;
                    }
                    ParentClass.AssassinState = ASSASSIN_STATE_2;
                }
                goto attacked;
            stopAttack:
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            attacked:
                ;
            }
        }
#else
        void DoSayingThankYouToHero();
#endif
        void AttackHero();
#endif
#ifdef FABLE_RETAIL_CMURDERTWISTASSASSINGUARD_OVERRIDES
        // Fable.exe has these overrides in the class table (their own rows); a unit that writes the table declares them.
    private:
        virtual void OnPersist(CPersistContext& context);   // 0x00EB69D0
#endif
    };
#endif
    class CMurderTwistSheriff : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_SHERIFFS_EMIT_VFTABLE
        // Opt-in (rows 0x00EB62B0 and 0x00EB62E0, the deleting destructors). Fidelity: scaffolding, not retail -- a constructor without a retail
        // counterpart, so that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
        struct EmitVftable;
        CMurderTwistSheriff(CGameScriptInterfaceBase& game, const CScriptThing& me, EmitVftable*) : CEntityScriptBase(game, me) { }
#endif
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTSHERIFF_ALLOC_INCLASS
        // Opt-in (agent BEH4, 2026-12-06, row 0x00EAED10; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script
        // Alloc inline, 581 of 581): ?Alloc@CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
        // (Ego_r.pdb + FableWin.pdb), defined in the class so a row taking its address emits it pick-any; with the out-of-line ctor declared. The #else line is the
        // unchanged default declaration. No layout change.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CMurderTwistSheriff(parent, data, me)); }
        CMurderTwistSheriff(CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);   // 0x00EAED90 (FableWin.pdb ??0CMurderTwistSheriff@CV_MurderTwistFinalScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z: one PDB; the landed row's Leaf)
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_MurderTwistFinalScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
    protected:
        CV_MurderTwistFinalScript* ParentClass;                          // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
        CScriptGameResourceObjectScriptedThingBase MyEntityHandle;       // +0x1C
        CTimer AttractTimer;                                             // +0x2C
        unsigned long NextLine;                                          // +0x30
        bool HasGivenReminderToHero;                                     // +0x34
        bool HasBeingRumbledCutscenePlayed;                              // +0x35
        bool HasExpressedSuspicionToHero;                                // +0x36
        bool HasSaidWellDoneToHero;                                      // +0x37
    private:
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void OnPredicateFail();
        virtual void Main();
        void DoAskingHeroToKillAssassin();                               // 0x00EAF810
        void DoRemindingHeroToKillAssassin();                            // 0x00EB0830
        void DoBecomingSuspiciousOfHero();                               // 0x00EB10C0
        void DoGivingRewardToHero();                                     // 0x00EB15C0
        void DoSayingWellDoneToHero();                                   // 0x00EB19C0
        void AttackHero();                                               // 0x00EB1EC0
    };
    class CMurderTwistSheriffGuard : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTSHERIFFGUARD_CTOR
        // Opt-in (row 0x00EB2000): the constructor; names in FableWin.pdb, Ego_d.pdb.
        CMurderTwistSheriffGuard(CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);   // 0x00EB2000 ??0CMurderTwistSheriffGuard@CV_MurderTwistFinalScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z
#endif
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_SHERIFFS_EMIT_VFTABLE
        // Opt-in (rows 0x00EB62B0 and 0x00EB62E0, the deleting destructors). Fidelity: scaffolding, not retail -- a constructor without a retail
        // counterpart, so that the unit emits the vftable and with it ??_G, and no copy of the real constructor, whose home is its own row.
        struct EmitVftable;
        CMurderTwistSheriffGuard(CGameScriptInterfaceBase& game, const CScriptThing& me, EmitVftable*) : CEntityScriptBase(game, me) { }
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_MurderTwistFinalScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
    protected:
        CV_MurderTwistFinalScript* ParentClass;                          // +0x14
        CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
        CScriptGameResourceObjectScriptedThingBase MyEntityHandle;       // +0x1C
        unsigned long NextLine;                                          // +0x2C
        unsigned long ID;                                                // +0x30
        CCharString Name;                                                // +0x34
    private:
        virtual void Init();                                             // 0x00EB2070
        virtual void Main();
        void DoAskingHeroToSpeakToBoss();                                // 0x00EB23E0
        void DoRemindingHeroToKillAssassin();                            // 0x00EB2900
        void DoAskingHeroToSpeakToBossAgain();                           // 0x00EB2DC0
        void DoCongratulatingHero();                                     // 0x00EB3280
        void DoSayingThankYouToHero();                                   // 0x00EB3740
        void AttackHero();
    };
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
    class CMurderTwistAssassin;
#endif
};
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
// Retail opt-in (chunk 782): the nested assassin entity (Ego_r.pdb TPI CMurderTwistAssassin, 0x3C; retail Alloc 0x00EB3C60).
// Members equal Ego_r (CEntityScriptBase 0x14), checked against retail code: ParentClass +0x14 (0x00EB4B0A `mov ecx,[esi+14h]`),
// MyEntityHandle +0x1C (0x00EB47C9 `lea edi,[esi+1Ch]`), NextLine +0x2C (0x00EB4F80 DoRemindingHeroToKillSheriff). Methods:
// Ego_r.pdb / FableWin.pdb name sets (Do* / AttackHero / IsFeelingThreatened private AAE, Init / Main / OnPredicateFail /
// OnPersist private virtual EAE).
class CV_MurderTwistFinalScript::CMurderTwistAssassin : public CEntityScriptBase {
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTASSASSIN_CTOR   // Opt-in: Alloc 0x00EB3C60 expands this constructor; the unit defines both inline
public:
    CMurderTwistAssassin(CV_MurderTwistFinalScript&, CScriptDataBase*, const CScriptThing&);
#endif
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN_CTOR
    // Opt-in (row 0x00EB3C60): the constructor that Alloc has in line; Ego_r.pdb and FableWin.pdb ??0CMurderTwistAssassin@CV_MurderTwistFinalScript@NScript@@.
public:
    CMurderTwistAssassin(CV_MurderTwistFinalScript& parent, CScriptDataBase* data, const CScriptThing& me)
        : CEntityScriptBase(*parent.Game, me), ParentClass(&parent) { PMasterData = (CQ_SunnyvaleMasterData*)data; }
#endif
public:
    static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_MurderTwistFinalScript&,CScriptDataBase*,const CScriptThing&);   // 0x00EB3C60
    virtual CScriptBase* GetParentScript() const;                    // 0x00EB3D00
protected:
    CV_MurderTwistFinalScript* ParentClass;                          // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                             // +0x18
    CScriptGameResourceObjectScriptedThingBase MyEntityHandle;       // +0x1C
    unsigned long NextLine;                                          // +0x2C
    bool HasBeenThreatened;                                          // +0x30
    float ThreatDistSq;                                              // +0x34
    bool HasGivenIntroToHero;                                        // +0x38
    bool PreemptiveAttackInProgress;                                 // +0x39
private:
    virtual void Init();                                             // 0x00EB3E40
    virtual void OnPersist(CPersistContext&);
    virtual void OnPredicateFail();                                  // 0x00EB3D10
    virtual void Main();                                             // 0x00EB3F40
    void DoWatchingForTrouble();                                     // 0x00EB40C0
    bool IsFeelingThreatened();                                      // 0x00EB4710
    void DoDealWithHero();                                           // 0x00EB4760
    void DoRemindingHeroToKillSheriff();                             // 0x00EB4F80
    void AttackHero();
};
#endif
}
FABLE_STATIC_ASSERT_AT(130,sizeof(NScript::CV_MurderTwistFinalScript)==0x88);
FABLE_STATIC_ASSERT_AT(131,sizeof(NScript::CV_MurderTwistFinalScript::CMurderTwistSheriff)==0x38);
FABLE_STATIC_ASSERT_AT(132,sizeof(NScript::CV_MurderTwistFinalScript::CMurderTwistSheriffGuard)==0x38);
#ifdef FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_ASSASSIN
FABLE_STATIC_ASSERT_AT(134,sizeof(NScript::CV_MurderTwistFinalScript::CMurderTwistAssassin)==0x3C);
#endif
#endif
