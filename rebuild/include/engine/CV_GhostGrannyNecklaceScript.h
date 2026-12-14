#ifndef FABLE_ENGINE_CV_GHOSTGRANNYNECKLACESCRIPT_H
#define FABLE_ENGINE_CV_GHOSTGRANNYNECKLACESCRIPT_H
// Original Ego_r TPI11c50/11c6f; native daughter factory00e8be10 allocates24, vtable012ebb30.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CV_GhostGrannyNecklaceScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    typedef CV_GhostGrannyNecklaceScript TMyClass;
    typedef CQ_SunnyvaleMasterData TMyMasterScriptData;
    CV_GhostGrannyNecklaceScript(CScriptDataBase*,CGameScriptInterfaceBase&);
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase*,CGameScriptInterfaceBase&);
    static CCharString FABLE_FASTCALL StatGetClassName();
    static CScriptDataBase* (FABLE_FASTCALL *FABLE_FASTCALL StatGetMasterScriptDataAlloc())();
    virtual void RegisterMain();
    bool WifeNeededForCutscene;
    bool HeroKnowsAboutNecklace;
    bool NecklaceReturned;
    bool BanditKilled;
    bool WarnedGettingCold;
    bool GuidedToBanditLocation;
    bool GhostToRest;
    bool QuestCardGiven;
    enum GRANNY_STATES { GS_NONE=0, GS_INTRO=1, GS_CANT_REST=2, GS_GIVING_CLUES=3, GS_NECKLACE_NOT_RETURNED=4, GS_GOING_TO_REST=5, GS_MAX=6 };
    virtual void Init();
    virtual void OnPersist(CPersistContext&);
    virtual void Main();
    void CreateBandit();
    void CheckBanditDead(CScriptThing);
#ifdef FABLE_RETAIL_GRANNY_HINTS_PASS33
    // Inferred: FableWin and Ego_r mark this script member inline.
    void GhostGrannyHints()
    {
        TRetVoid _Fail_Val;
        if (Game->IsObjectInThingsPossession("OBJECT_GHOST_GRANNY_NECKLACE", Game->GetHero())) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            return;
        }
        while (!HeroKnowsAboutNecklace) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        while (!Game->IsLevelLoaded("Greatwood_3")) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        CScriptThing GettingCold = Game->GetThingWithScriptName("M_GhostGrannyGettingColder");
        CScriptThing MurderPoint = Game->GetThingWithScriptName("M_GhostGrannyMurderPoint");
        CScriptThing GrannyKilledBanditCS = Game->GetThingWithScriptName("M_GhostGrannyGiveNecklace");
        CScriptThing HeroKilledBanditCS = Game->GetThingWithScriptName("M_HeroPointForGetNecklaceCS");
        CScriptThing GhostGranny = Game->CreateCreature("CREATURE_GHOST_VILLAGER_FEMALE", GettingCold.GetPos(), "", false);
        Game->EntitySetAllStategroupsEnabled(GhostGranny, false);
        Game->EntitySetTargetable(GhostGranny, false);
        CScriptGameResourceObjectScriptedThingBase seh_me;
        if (seh_me.IsValid()) seh_me.Release();
        while (!Game->StartScriptingEntity(GhostGranny, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        long TriggerDistance = pGlobalScriptDef->GGN_GhostSpawnDistance;
        if (false) {} else for (;; Game->NewScriptFrame()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            if (BanditKilled) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                Game->RemoveThing(GhostGranny, false, true);
                GhostGranny = Game->CreateCreatureNearby("CREATURE_GHOST_VILLAGER_FEMALE", Game->GetHero().GetPos(), (float)pGlobalScriptDef->GGN_GhostSpawnNearby, "", false);
                Game->EntitySetAsDrawable(GhostGranny, false);
                Game->EntitySetAllStategroupsEnabled(GhostGranny, false);
                Game->EntitySetTargetable(GhostGranny, false);
                if (seh_me.IsValid()) seh_me.Release();
                while (!Game->StartScriptingEntity(GhostGranny, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game->NewScriptFrame();
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                }
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                {
                    CScriptGameResourceObjectScriptedThingBase seh_Hero;
                    while (!Game->StartScriptingEntity(Game->GetHero(), seh_Hero, SCRIPT_AI_PRIORITY_HIGHEST)) {
                        Game->NewScriptFrame();
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["HERO"] = seh_Hero;
                    mymap["GRAN"] = seh_me;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game->StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    Game->FixMovieSequenceCamera(true);
                    RunCutsceneMacro("CS_GHOSTGRANNY_NECKLACE", mymap, 0, 0, false, true);
                    Game->FixMovieSequenceCamera(false);
                    Game->GiveHeroObject("OBJECT_GHOST_GRANNY_NECKLACE", -1, false);
                }
                return;
            } else {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                if (IsDistanceBetweenThingsUnder(GettingCold, Game->GetHero(), (float)TriggerDistance) && !WarnedGettingCold) {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    Game->CreateEffect("Ghost_Appear_01", GettingCold.GetPos(), "", 0.0f, false, false);
                    Game->EntityTeleportToThing(GhostGranny, GettingCold, false);
                    {
                        CScriptGameResourceObjectMovieBase speech_movie;
                        Game->StartMovieSequence("", speech_movie);
                        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                        if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game->NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    }
                    WarnedGettingCold = true;
                }
                if (IsDistanceBetweenThingsUnder(MurderPoint, Game->GetHero(), (float)TriggerDistance) && !GuidedToBanditLocation) {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptThing Bandit = Game->GetThingWithScriptName("GhostGrannyBandit");
                    CScriptGameResourceObjectScriptedThingBase seh_hero;
                    CScriptGameResourceObjectScriptedThingBase seh_bandit;
                    Game->StartScriptingEntity(Game->GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
                    Game->StartScriptingEntity(Bandit, seh_bandit, SCRIPT_AI_PRIORITY_HIGHEST);
                    std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
                    mymap["BANDIT"] = seh_bandit;
                    mymap["HERO"] = seh_hero;
                    mymap["GRAN"] = seh_me;
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game->StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    Game->FixMovieSequenceCamera(true);
                    RunCutsceneMacro("CS_GHOSTGRANNY_MURDERED", mymap, 0, 0, false, true);
                    Game->FixMovieSequenceCamera(false);
                    GuidedToBanditLocation = true;
                }
                if (GhostGranny.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game->StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(*Game);
                    if (Game->GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game->GetHero(), "TEXT_QST_026_GHOST_GETTING_COLD", (ETextGroupSelectionMethod)0, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game->NewScriptFrame();
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                }
            }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
#else
    void GhostGrannyHints();
#endif
    class CGhostGrannyNecklace : public CEntityScriptBase {
    public:
        typedef CV_GhostGrannyNecklaceScript TParentClass;
        CGhostGrannyNecklace(CV_GhostGrannyNecklaceScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_GhostGrannyNecklaceScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CV_GhostGrannyNecklaceScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long BrainState;
        virtual void Init();
        virtual void OnPersist(CPersistContext&);
        virtual void Main();
    };
    class CGhostGrannyDaughterInLaw : public CEntityScriptBase {
    public:
        typedef CV_GhostGrannyNecklaceScript TParentClass;
        CGhostGrannyDaughterInLaw(CV_GhostGrannyNecklaceScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_GhostGrannyNecklaceScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CV_GhostGrannyNecklaceScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long TalkCounter;
        bool ShownItem;
        virtual void Init();
        virtual void Main();
    };
    class CGhostGrannySon : public CEntityScriptBase {
    public:
        typedef CV_GhostGrannyNecklaceScript TParentClass;
        CGhostGrannySon(CV_GhostGrannyNecklaceScript&,CScriptDataBase*,const CScriptThing&);
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CV_GhostGrannyNecklaceScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CV_GhostGrannyNecklaceScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long TalkCounter;
        bool ShownItem;
        virtual void Init();
        virtual void Main();
    };
};
}
FABLE_STATIC_ASSERT_AT(84, sizeof(NScript::CV_GhostGrannyNecklaceScript)==0x50);
FABLE_STATIC_ASSERT_AT(85, sizeof(NScript::CV_GhostGrannyNecklaceScript::CGhostGrannyNecklace)==0x20);
FABLE_STATIC_ASSERT_AT(86, sizeof(NScript::CV_GhostGrannyNecklaceScript::CGhostGrannyDaughterInLaw)==0x24);
FABLE_STATIC_ASSERT_AT(87, sizeof(NScript::CV_GhostGrannyNecklaceScript::CGhostGrannySon)==0x24);
#endif
