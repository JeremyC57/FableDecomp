#ifndef FABLE_ENGINE_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_H
#define FABLE_ENGINE_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_H
// Original Ego_r TPI12c06/12c51; retail base contraction: owner74, KeeperFriend1c.
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CLevelScriptBase.h"
#include "engine/CEntityScriptBase.h"
namespace NScript {
class CQ_SunnyvaleMasterData;
class CQ_OpeningGraveyardSecretPassageScript : public CLevelScriptBase<CQ_SunnyvaleMasterData> {
public:
    enum { GHOST_DISTANCE=7 };
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
    // Add-only opt-in (NF434): the PDB constructors (FableWin.pdb publics ??0CQ_OpeningGraveyardSecretPassageScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z,
    // ??0CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z), declared only.
    CQ_OpeningGraveyardSecretPassageScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
#endif
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_ALLOC_DECLS
    // Opt-in (agent BEH56, 2026-12-07, row 0x00DCBFD0 NScript::CQ_OpeningGraveyardSecretPassageScript::Alloc; EXTRA_RULES AUTH30 R2, the nf88
    // form): the script factory ?Alloc@CQ_OpeningGraveyardSecretPassageScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
    // (Ego_r.pdb + FableWin.pdb; public static __fastcall), defined in the class, and the constructor 0x00DC2570 (FableWin.pdb, one PDB; the
    // same declaration as _CTORS above, made here only when _CTORS is not defined). Declaration and in-class Alloc body only, no layout change.
#ifndef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
    CQ_OpeningGraveyardSecretPassageScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);   // 0x00DC2570
#endif
    static CScriptBase* FABLE_FASTCALL Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) { return new CQ_OpeningGraveyardSecretPassageScript(data, game); }
#endif
    bool finished_quest;
    bool DoorChange;
    bool ZombieCamPlayed;
    bool skeleton_visited;
    bool doors_open;
    bool GravekeeperIntroduced;
    bool GravekeeperCutsceneStart;
    bool UndeadCutscenePlayed;
    bool UndeadCutsceneStarted;
    bool SkeletonStuff[4];
    bool MissionSucceeded;
    bool MissionFailed;
    bool DoorClosed;
    CCharString hero_object[4];
    bool LieutenantAround;
    long FriendliesKilled;
    bool VisitorsAttacked;
    bool QuestStartScreenShown;
    bool HaveOpenedDemonDoor;
    virtual void RegisterMain();
    virtual void Init();
    virtual void Main();
    virtual void OnPersist(CPersistContext&);
    void InitializeVariables();
    void WatchForArmour();
    void WatchForTermination();
    void FadeObjectUp(CScriptThing);
#ifdef FABLE_RETAIL_GRAVEYARD_CHECK_DOOR_PASS31
    // Inferred: FableWin register_scripts.obj records this member inline on original quest header lines 339–397.
    void CheckDoor()
    {
        std::vector<CScriptThing> gates;
        Game.CreatureGeneratorTrigger(Game.GetThingWithScriptName("GraveyardPathGenerator"));
        Game.SetThingPersistent(Game.GetThingWithScriptName("GraveyardPathGenerator"), true);
        Game.GetAllThingsWithScriptName("SecretPassageGate", gates);
        CScriptThing gate = gates[0];
        DoorClosed = true;
        Game.SetThingAsUsable(gate, false);
        while (!LieutenantAround) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (!Game.IsRegionLoaded("GraveyardPath")) {
                if (IsActiveThreadTerminating())
                    return;
                while (!Game.IsRegionLoaded("GraveyardPath")) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
                Game.CreatureGeneratorTrigger(Game.GetThingWithScriptName("GraveyardPathGenerator"));
            }
        }
        if (IsActiveThreadTerminating())
            return;
        while (Game.GetThingWithScriptName("UndeadLieutenant").IsAlive()) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (!Game.IsRegionLoaded("GraveyardPath")) {
                if (IsActiveThreadTerminating())
                    return;
                while (!Game.IsRegionLoaded("GraveyardPath")) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return;
                }
                if (IsActiveThreadTerminating())
                    return;
                Game.CreatureGeneratorTrigger(Game.GetThingWithScriptName("GraveyardPathGenerator"));
            }
        }
        if (IsActiveThreadTerminating())
            return;
        Game.Pause(1.0f);
        {
            CScriptGameResourceObjectScriptedThingBase hero;
            Game.StartScriptingEntity(Game.GetHero(), hero, SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = hero;
            CScriptGameResourceObjectMovieBase movie;
            Game.StartMovieSequence("", movie);
            CWideScreenMagicPauseEntities pause(Game);
            RunCutsceneMacro("CS_OPENGRAVE_PATHDOOR", cast, 0, 0, false, true);
        }
        Game.SetQuestCardObjective(Game.GetActiveQuestName(), "TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_04B", "", "Graveyard");
        FadeOutAndKillEntity(gate, 0.2f, false, true);
        Game.RemoveThing(Game.GetThingWithScriptName("GraveyardPathGenerator"), false, true);
        Game.SetThingAsUsable(gate, true);
        Game.SetThingPersistent(Game.GetThingWithScriptName("GraveyardPathNewDoor"), true);
        DoorClosed = false;
    }
#else
    void CheckDoor();
#endif
    class CUndeadLieutenant : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool DoorOpen;
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CSpeakingMarker : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        unsigned long test;
        virtual void Init();
        virtual void Main();
    };
    class CSecretPassageGate : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CSecretPassageFirstGate : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CSecretPassageKeeperFriend : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CUndeadSpawnCutscene : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CStartGravekeeperCutsceneMarker : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_GRAVEKEEPER_MARKER_PASS33
        // Inferred: FableWin register_scripts marks the constructor, Alloc and Main inline.
        CStartGravekeeperCutsceneMarker(CQ_OpeningGraveyardSecretPassageScript& parent_class, CScriptDataBase* pmaster_data, const CScriptThing& thing)
            : CEntityScriptBase(parent_class.Game, thing), ParentClass(parent_class)
        {
            PMasterData = static_cast<CQ_SunnyvaleMasterData*>(pmaster_data);
        }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript& parent_class, CScriptDataBase* pmaster_data, const CScriptThing& thing)
        {
            return CCountedPointer<CEntityScriptBase>(new CStartGravekeeperCutsceneMarker(parent_class, pmaster_data, thing));
        }
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
#ifdef FABLE_RETAIL_GRAVEKEEPER_MARKER_PASS33
        virtual void Main()
        {
            TRetVoid _Fail_Val;
            SetPredicate(CIsThingConscious(Me));
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (!IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 5.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.GravekeeperCutsceneStart = true;
        }
#else
        virtual void Main();
#endif
    };
    class CSecretPassageWoman : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGEWOMAN_CTOR   // Opt-in: Alloc 0x00DC5E50 expands this constructor
        CSecretPassageWoman(CQ_OpeningGraveyardSecretPassageScript&, CScriptDataBase*, const CScriptThing&);
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool AttackedByHero;
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CSecretPassageMan : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGEMAN_CTOR   // Opt-in: Alloc 0x00DC4C40 expands this constructor
        CSecretPassageMan(CQ_OpeningGraveyardSecretPassageScript&, CScriptDataBase*, const CScriptThing&);
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool AttackedByHero;
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CSecretPassageGraveyardKeeper : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        bool already_talked_to;
        bool Helmfound;
        bool Swordfound;
        bool Shieldfound;
        bool Armourfound;
        virtual void Init();
        virtual void OnPredicateFail();
        virtual void Main();
    };
    class CCeremonialEffect : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CSecretPassageSarcophagos : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        virtual void Init();
        virtual void Main();
    };
    class CGraveyardDemon : public CEntityScriptBase {
    public:
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        long TimesSpoken;
        virtual void Init();
        virtual void Main();
    };
#if defined(FABLE_RETAIL_GRAVEYARD_SKELETON_MAIN_PASS31) || defined(FABLE_RETAIL_GRAVEYARD_SKELETON_FACTORY_PASS31)
    class CSecretPassageSkeleton;
};
} // namespace NScript
// The stored pointer-to-member uses the complete single-inheritance quest type.
#ifdef FABLE_RETAIL_GRAVEYARD_SKELETON_MAIN_PASS31
#include "engine/CSpawnedFunc1.h"
#endif
namespace NScript {
class CQ_OpeningGraveyardSecretPassageScript::CSecretPassageSkeleton : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_GRAVEYARD_SKELETON_FACTORY_PASS31
        // Inferred: retail 00DC3DF0 copies Me, retains the parent, constructs skeleton_object, then sets the master data.
        CSecretPassageSkeleton(CQ_OpeningGraveyardSecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me)
            : CEntityScriptBase(parent.Game,me), ParentClass(parent) { PMasterData=static_cast<CQ_SunnyvaleMasterData*>(data); }
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript& parent,CScriptDataBase* data,const CScriptThing& me) {
            return CCountedPointer<CEntityScriptBase>(new CSecretPassageSkeleton(parent,data,me));
        }
#else
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
        CSecretPassageSkeleton(CQ_OpeningGraveyardSecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me);
#endif
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        enum ARTIFACTS { SWORD=0,SHIELD=1,ARMOUR=2,HELMET=3,LAST=4 };
        bool returned[4];
        CCharString skeleton_object[4];
        bool collected_all;
        virtual void Init();
#ifdef FABLE_RETAIL_GRAVEYARD_SKELETON_MAIN_PASS31
        // Inferred: FableWin register_scripts.obj marks Main inline in the original graveyard quest header.
        virtual void Main()
{
    TRetVoid _Fail_Val;
    bool first_time=true;
    bool Triggered=false;
    Game.SetThingAsUsable(Me,true);
    while (!collected_all) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!Triggered) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (!IsDistanceBetweenThingsUnder(Game.GetHero(),Game.GetThingWithScriptName("CryptCutsceneMarker"),2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Triggered=true;
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            Game.StartScriptingEntity(Game.GetHero(),seh_hero,SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["HERO"]=seh_hero;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("",speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_OPENGRAVE_CRYPT_ENTER",mymap,0,0,false,true);
            Game.FixMovieSequenceCamera(false);
            Game.SetQuestCardObjective(Game.GetActiveQuestName(),"TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_03","","Graveyard");
        }
        ParentClass.skeleton_visited=true;
        while (!Me.MsgIsUsedBy("SCRIPT_NAME_HERO")) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        bool cut_scene=false;
        for (int count=0; count<LAST; ++count) {
            if (Game.IsObjectInThingsPossession(ParentClass.hero_object[count],Game.GetHero())) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                returned[count]=true;
                CScriptThing new_item=Game.CreateObjectOnEntity(skeleton_object[count],Me,"");
                Game.SetThingPersistent(new_item,true);
                Game.EntitySetAlpha(new_item,0.0f,true);
                Game.TakeObjectFromHero(ParentClass.hero_object[count]);
                ParentClass.AddSpawnedFunction(new CSpawnedFunc1<CQ_OpeningGraveyardSecretPassageScript,CScriptThing>(CCharString("ParentClass.")+CCharString("FadeObjectUp"),0,&ParentClass,&CQ_OpeningGraveyardSecretPassageScript::FadeObjectUp,new_item),CCharString(""));
                if (!first_time) {
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    cut_scene=true;
                }
            }
        }
        collected_all=true;
        for (int count=0; count<LAST; ++count) {
            ParentClass.SkeletonStuff[count]=!returned[count];
            if (!returned[count]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                collected_all=false;
            }
        }
        if (collected_all) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.GiveHeroExperience(pGlobalScriptDef->EXPERIENCE_GRANT_LARGE);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("",speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            ParentClass.DoorChange=true;
            {
                CScriptGameResourceObjectScriptedThingBase seh_Demon;
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                Game.StartScriptingEntity(Game.GetThingWithScriptName("GraveyardDemon"),seh_Demon,SCRIPT_AI_PRIORITY_HIGHEST);
                Game.StartScriptingEntity(Game.GetHero(),seh_hero,SCRIPT_AI_PRIORITY_HIGHEST);
                mymap["HERO"]=seh_hero;
                mymap["DOOR"]=seh_Demon;
                Game.FixMovieSequenceCamera(true);
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_COMPLETE",mymap,0,0,false,true);
                Game.FixMovieSequenceCamera(false);
                CScriptThing door=Game.GetThingWithScriptName("DemonDoorGate");
                Game.SetThingAsUsable(Game.GetThingWithScriptName("DemonDoorGate"),true);
                Game.OpenDoor(door);
                Game.SetThingPersistent(door,true);
            }
            ParentClass.finished_quest=true;
            Game.SetQuestCardObjective(Game.GetActiveQuestName(),"TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_04","GraveyardCircle","Graveyard");
        }
        else {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            Game.StartScriptingEntity(Game.GetHero(),seh_hero,SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["HERO"]=seh_hero;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("",speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[SWORD],Game.GetHero()) && !returned[SWORD]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_SWORD",mymap,0,0,false,true);
            }
            else if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[SHIELD],Game.GetHero()) && !returned[SHIELD]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_SHIELD",mymap,0,0,false,true);
            }
            else if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[ARMOUR],Game.GetHero()) && !returned[ARMOUR]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_ARMOUR",mymap,0,0,false,true);
            }
            else if (!Game.IsObjectInThingsPossession(ParentClass.hero_object[HELMET],Game.GetHero()) && !returned[HELMET]) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                RunCutsceneMacro("CS_OPENGRAVE_SKELETON_REMIND_HELMET",mymap,0,0,false,true);
            }
            Game.FixMovieSequenceCamera(false);
            Game.SetQuestCardObjective(Game.GetActiveQuestName(),"TEXT_QUEST_GRAVEYARD_SECRET_PASSAGE_OBJECTIVE_03","","Graveyard");
        }
        first_time=false;
    }
    while (!IsActiveThreadTerminating()) Game.NewScriptFrame();
}

#else
        virtual void Main();
#endif
    };
}
#else
    class CSecretPassageSkeleton : public CEntityScriptBase {
    public:
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
        CSecretPassageSkeleton(CQ_OpeningGraveyardSecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me);
#endif
#ifdef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGESKELETON_ALLOC_INCLASS
        // Opt-in (agent BEH5, 2026-12-06, row 0x00DC3D70; coordinator ruling NESTED_ALLOC_FORM.md: FableWin.pdb marks every nested entity-script
        // Alloc inline, 581 of 581): ?Alloc@CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
        // (Ego_r.pdb + FableWin.pdb), defined in the class (default branch: neither _MAIN_PASS31 nor _FACTORY_PASS31) so a row taking its address emits it
        // pick-any; it calls the out-of-line ctor 0x00DC3DF0 (FableWin.pdb ??0CSecretPassageSkeleton@CQ_OpeningGraveyardSecretPassageScript@NScript@@QAE@AAV12@PAVCScriptDataBase@@ABVCScriptThing@@@Z,
        // one PDB), declared here unless _CTORS already declares it. The #else line is the unchanged default declaration. No layout change.
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript& parent, CScriptDataBase* data, const CScriptThing& me) { return CCountedPointer<CEntityScriptBase>(new CSecretPassageSkeleton(parent, data, me)); }
#ifndef FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CTORS
        CSecretPassageSkeleton(CQ_OpeningGraveyardSecretPassageScript&, CScriptDataBase*, const CScriptThing&);   // 0x00DC3DF0
#endif
#else
        static CCountedPointer<CEntityScriptBase> FABLE_FASTCALL Alloc(CQ_OpeningGraveyardSecretPassageScript&,CScriptDataBase*,const CScriptThing&);
#endif
        virtual CScriptBase* GetParentScript() const;
        CQ_SunnyvaleMasterData* GetMasterData();
    protected:
        CQ_OpeningGraveyardSecretPassageScript& ParentClass;
        CQ_SunnyvaleMasterData* PMasterData;
    private:
        enum ARTIFACTS { SWORD=0,SHIELD=1,ARMOUR=2,HELMET=3,LAST=4 };
        bool returned[4];
        CCharString skeleton_object[4];
        bool collected_all;
        virtual void Init();
        virtual void Main();
    };
};
}
#endif

FABLE_STATIC_ASSERT_AT(230, sizeof(NScript::CQ_OpeningGraveyardSecretPassageScript)==0x74);
FABLE_STATIC_ASSERT_AT(231, sizeof(NScript::CQ_OpeningGraveyardSecretPassageScript::CSecretPassageKeeperFriend)==0x1c);
#endif
