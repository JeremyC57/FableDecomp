#ifndef FABLE_ENGINE_CQ_HEROSOULSNOSTROSCRIPT_H
#define FABLE_ENGINE_CQ_HEROSOULSNOSTROSCRIPT_H
#include "engine/CLevelScriptBase.h"
#include "engine/CTimer.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_HeroSoulsNostroScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    CQ_HeroSoulsNostroScript(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual ~CQ_HeroSoulsNostroScript();
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*, CGameScriptInterfaceBase&);
    virtual void Init();
    virtual void RegisterMain();
    virtual void OnPersist(CPersistContext&);
    virtual void Main();
    void WatchForNostroHit();
    void DealWithCreatureGeneration();
    void PlayCutscene(CCharString);
    long SummonerCount;
    bool PlayedNostroCS;
    bool KickedOffQuestStartScreen;
    long UndeadAlive;
    CTimer NostroVulnerableTimer;
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH
    // Retail opt-in (B12A 2026-12-08, row 0x00D886B0): Ego_r.pdb CGuardNearGraveyardPath (28 bytes: CEntityScriptBase 0x14,
    //   ParentClass +0x14, PMasterData +0x18); Alloc 0x00D885E0, GetParentScript 0x00D88680, scalar deleting dtor 0x00D88690,
    //   Main 0x00D886B0 (Ego_r.pdb / FableWin.pdb ?<Name>@CGuardNearGraveyardPath@CQ_HeroSoulsNostroScript@NScript@@).
    //   Main, the ctor and Alloc in class (EXTRA_RULES 2026-11-27 R1/R2: the script compiler's .hpp bodies, inline in register_scripts). R1 not verified for this class (no FableWin line-table check); cited by precedent of 0x00D07E50 / 0x00D09010.
    class CGuardNearGraveyardPath : public CEntityScriptBase {
    public:
        CGuardNearGraveyardPath(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing)
          : CEntityScriptBase(parent.Game, thing), ParentClass(parent), PMasterData(static_cast<CQ_SunnyvaleMasterData*>(data)) {}
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_HeroSoulsNostroScript& parent, CScriptDataBase* data, const CScriptThing& thing) {
            return CCountedPointer<CEntityScriptBase>(new CGuardNearGraveyardPath(parent,data,thing));
        }   // 0x00D885E0
        virtual CScriptBase* GetParentScript() const;                    // slot 3 0x00D88680
    private:
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingAlive(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_me;
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            Game.SetThingHasInformation(Me, false, false, false);
            long TimesHit = 0;
            while (!IsActiveThreadTerminating()) {
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_B04_" + Me.GetDataString() + "_ONTALK", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                    }
                }
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    ++TimesHit;
                    CCharString OnHitText;
                    switch (TimesHit) {
                    case 1:
                        OnHitText = "TEXT_QST_B04_" + Me.GetDataString() + "_ONHIT_10";
                        break;
                    case 2:
                        OnHitText = "TEXT_QST_B04_" + Me.GetDataString() + "_ONHIT_20";
                        break;
                    case 3:
                        OnHitText = "TEXT_QST_B04_" + Me.GetDataString() + "_ONHIT_30";
                        break;
                    default:
                        OnHitText = "TEXT_QST_B04_" + Me.GetDataString() + "_ONHIT_30";
                        break;
                    }
                    if (!Game.IsInCutscene() && Game.GetHealth(Me) > 0.0001f) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game.StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), OnHitText, GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating())
                                    return _Fail_Val.Return();
                            }
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                    if (TimesHit < 3) {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        Game.EntitySetThingAsAllyOfThing(Me, Game.GetHero());
                        Game.EntitySetThingAsAllyOfThing(Game.GetHero(), Me);
                    } else {
                        if (IsActiveThreadTerminating())
                            return _Fail_Val.Return();
                        Game.EntityUnsetThingAsAllyOfThing(Me, Game.GetHero());
                        Game.EntityUnsetThingAsAllyOfThing(Game.GetHero(), Me);
                        Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
                        if (seh_me.IsValid())
                            seh_me.Release();
                        while (true) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating())
                                return _Fail_Val.Return();
                        }
                    }
                }
                Game.NewScriptFrame();
            }
        }
    protected:
        NScript::CQ_HeroSoulsNostroScript & ParentClass;                 // +0x14
    protected:
        NScript::CQ_SunnyvaleMasterData * PMasterData;                   // +0x18
    };
#endif
};
}
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_HeroSoulsNostroScript) == 0x58);
FABLE_STATIC_ASSERT(offsetof(NScript::CQ_HeroSoulsNostroScript,KickedOffQuestStartScreen)==0x4d);
FABLE_STATIC_ASSERT(offsetof(NScript::CQ_HeroSoulsNostroScript,UndeadAlive)==0x50);
#ifdef FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH
FABLE_STATIC_ASSERT(sizeof(NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath) == 0x1c);
#endif
#endif
