#include <stdio.h>
#include <stdlib.h>
#include "engine/TRetVoid.h"
#include <map>
#include <string>
#include <vector>

typedef std::string CCharString;
struct Pos { int Value; };
struct CScriptThing {
    int Tag;
    bool Open;
    unsigned long Kills;
    CScriptThing(int tag=0,bool open=false,unsigned long kills=0):Tag(tag),Open(open),Kills(kills) {}
    Pos GetPos() const { Pos pos={Tag}; return pos; }
    bool IsOpenDoor() const { return Open; }
    bool MsgGetThingsKilled(std::vector<unsigned long>& out) const
    {
        out.assign(Kills,1UL);
        return Kills!=0;
    }
};
struct CScriptGameResourceObjectMovieBase {};
struct CScriptGameResourceObjectScriptedThingBase {};
enum EScriptAIPriority { SCRIPT_PRIORITY=4 };
struct CRGBColour {
    CRGBColour(int r,int g,int b,int a) { if (r || g || b || a != 255) exit(1); }
};
struct ScriptGame {
    unsigned Frame,GateOpens,LevelLoads,StopsAt,Checks,StopCheck;
    unsigned Movies,HeroScripting,Fades,Pauses,Removals,Spawns;
    bool Bad;
    unsigned long HeroKills,FollowerKills,SummonKills;
    std::vector<int> Targets;
    ScriptGame():Frame(0),GateOpens(1),LevelLoads(0),StopsAt(100),Checks(0),StopCheck(0),Movies(0),HeroScripting(0),Fades(0),
        Pauses(0),Removals(0),Spawns(0),Bad(false),HeroKills(2),FollowerKills(1),SummonKills(2) {}
    CScriptThing GetThingWithScriptName(const CCharString& name) const
    {
        if(name=="Gate1") return CScriptThing(10,Frame>=GateOpens);
        if(name=="Gate2Guard1") return CScriptThing(20);
        if(name=="DefensiveGuardLeader") return CScriptThing(30);
        return CScriptThing(-1);
    }
    void NewScriptFrame() { ++Frame; }
    bool IsLevelLoaded(const CCharString& name) const { return name=="BanditCampMain" && Frame>=LevelLoads; }
    CScriptThing GetHero() const { return CScriptThing(1,false,HeroKills); }
    void GetFollowingEntityList(const CScriptThing& hero,std::vector<CScriptThing>& out)
    { Bad=Bad||hero.Tag!=1;out.assign(1,CScriptThing(2,false,FollowerKills)); }
    void GetHeroSummonedCreaturesList(std::vector<CScriptThing>& out) const
    { out.assign(1,CScriptThing(3,false,SummonKills)); }
    void StartMovieSequence(const CCharString& name,CScriptGameResourceObjectMovieBase&) { Bad=Bad||!name.empty(); ++Movies; }
    void StartScriptingEntity(const CScriptThing& hero,CScriptGameResourceObjectScriptedThingBase&,EScriptAIPriority priority)
    { Bad=Bad||hero.Tag!=1||priority!=SCRIPT_PRIORITY; ++HeroScripting; }
    void FadeScreenOut(float t,float hold,const CRGBColour&) { Bad=Bad||t!=0.5f||hold!=0.5f; ++Fades; }
    void Pause(float seconds) { Bad=Bad||seconds!=1.0f; ++Pauses; }
    void RemoveThing(const CScriptThing& thing,bool first,bool second) { Bad=Bad||thing.Tag!=20||first||!second; ++Removals; }
    void GetAllThingsWithScriptName(const CCharString& name,std::vector<CScriptThing>& out)
    { Bad=Bad||name!="DefensiveGuardBandit";out.push_back(CScriptThing(4));out.push_back(CScriptThing(5)); }
    void GiveThingBestEnemyTarget(const CScriptThing& thing,const CScriptThing& hero)
    { Bad=Bad||hero.Tag!=1;Targets.push_back(thing.Tag); }
    CScriptThing CreateCreature(const CCharString& name,Pos pos,const CCharString& label,bool activate)
    {
        Bad=Bad||name!="CREATURE_BANDIT_LEADER_LEVEL2"||pos.Value!=30||!label.empty()||activate;
        ++Spawns;
        return CScriptThing(6);
    }
};
struct CWideScreenMagicPauseEntities {
    explicit CWideScreenMagicPauseEntities(ScriptGame&) {}
};
struct GlobalScriptDef { float BAC_EnemiesToKillInFirstArea; };
struct GlobalScriptDef fixtureDef={5.0f};
GlobalScriptDef* pGlobalScriptDef=&fixtureDef;
namespace NScript {
struct CQ_BanditCampBossBattleScript {
    ScriptGame& Game;
    bool Gate2Open;
    unsigned Cutscenes;
    explicit CQ_BanditCampBossBattleScript(ScriptGame& game):Game(game),Gate2Open(false),Cutscenes(0) {}
    bool IsActiveThreadTerminating() { ++Game.Checks; return Game.Frame>=Game.StopsAt || Game.Checks==Game.StopCheck; }
    void RunCutsceneMacro(const CCharString& name,std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>& cast,
        int first,int second,bool third,bool fourth)
    {
        Game.Bad=Game.Bad||name!="CS_BANDITCAMP_ALARM_OUTER"||!cast.empty()||first||second||third||!fourth;
        ++Cutscenes;
    }
    void CheckForFirstAreaMassacre();
};
}

void NScript::CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre()
{
    TRetVoid _Fail_Val;
    while (!Game.GetThingWithScriptName("Gate1").IsOpenDoor()) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating())
        return _Fail_Val.Return();
    long FirstAreaDeaths = 0;
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (!Game.IsLevelLoaded("BanditCampMain")) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            while (!Game.IsLevelLoaded("BanditCampMain")) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
        std::vector<unsigned long> KilledCreatures;
        if (Game.GetHero().MsgGetThingsKilled(KilledCreatures)) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            FirstAreaDeaths += KilledCreatures.size();
            KilledCreatures.clear();
        }
        std::vector<CScriptThing> followers;
        Game.GetFollowingEntityList(Game.GetHero(), followers);
        if (false) {} else for (long i = 0; i < followers.size(); i++) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (followers[i].MsgGetThingsKilled(KilledCreatures)) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                FirstAreaDeaths += KilledCreatures.size();
                KilledCreatures.clear();
            }
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        Game.GetHeroSummonedCreaturesList(followers);
        if (false) {} else for (long i = 0; i < followers.size(); i++) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (followers[i].MsgGetThingsKilled(KilledCreatures)) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                FirstAreaDeaths += KilledCreatures.size();
                KilledCreatures.clear();
            }
        }
        if (IsActiveThreadTerminating())
            return _Fail_Val.Return();
        long EnemiesToKill = (long)pGlobalScriptDef->BAC_EnemiesToKillInFirstArea;
        if ((float)FirstAreaDeaths >= pGlobalScriptDef->BAC_EnemiesToKillInFirstArea) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            {
                CScriptGameResourceObjectMovieBase speech_movie;
                Game.StartMovieSequence("", speech_movie);
                CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                CScriptGameResourceObjectScriptedThingBase seh_hero;
                Game.StartScriptingEntity(Game.GetHero(), seh_hero, (EScriptAIPriority)4);
                Game.FadeScreenOut(0.5f, 0.5f, CRGBColour(0, 0, 0, 255));
                Game.Pause(1.0f);
                std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
                RunCutsceneMacro("CS_BANDITCAMP_ALARM_OUTER", mymap, 0, 0, false, true);
                Game.RemoveThing(Game.GetThingWithScriptName("Gate2Guard1"), false, true);
            }
            Gate2Open = true;
            std::vector<CScriptThing> AllBandits;
            Game.GetAllThingsWithScriptName("DefensiveGuardBandit", AllBandits);
            if (false) {} else for (long i = 0; i < AllBandits.size(); i++) {
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                Game.GiveThingBestEnemyTarget(AllBandits[i], Game.GetHero());
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            CScriptThing NewLeader = Game.CreateCreature("CREATURE_BANDIT_LEADER_LEVEL2", Game.GetThingWithScriptName("DefensiveGuardLeader").GetPos(), "", false);
            Game.GiveThingBestEnemyTarget(NewLeader, Game.GetHero());
            return _Fail_Val.Return();
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}

int main()
{
    ScriptGame game;
    game.LevelLoads = 3;
    NScript::CQ_BanditCampBossBattleScript script(game);
    script.CheckForFirstAreaMassacre();
    if (!script.Gate2Open || game.Frame != 3 || game.Bad || script.Cutscenes != 1 ||
        game.Movies != 1 || game.HeroScripting != 1 || game.Fades != 1 || game.Pauses != 1 ||
        game.Removals != 1 || game.Spawns != 1 || game.Targets.size() != 3 ||
        game.Targets[0] != 4 || game.Targets[1] != 5 || game.Targets[2] != 6) return 1;
    for (unsigned i = 1; i <= game.Checks; ++i) {
        ScriptGame stop;
        stop.LevelLoads = 3; stop.StopCheck = i;
        NScript::CQ_BanditCampBossBattleScript interrupted(stop);
        interrupted.CheckForFirstAreaMassacre();
        if (stop.Checks != i || stop.Spawns || stop.Bad) return 2;
    }
    ScriptGame accumulated;
    accumulated.HeroKills = 0; accumulated.FollowerKills = 1; accumulated.SummonKills = 0;
    NScript::CQ_BanditCampBossBattleScript repeated(accumulated);
    repeated.CheckForFirstAreaMassacre();
    if (!repeated.Gate2Open || accumulated.Frame != 5 || repeated.Cutscenes != 1 || accumulated.Bad) return 3;
    fixtureDef.BAC_EnemiesToKillInFirstArea = 1.5f;
    ScriptGame fractional;
    fractional.HeroKills = 1; fractional.FollowerKills = 0; fractional.SummonKills = 0;
    NScript::CQ_BanditCampBossBattleScript threshold(fractional);
    threshold.CheckForFirstAreaMassacre();
    if (!threshold.Gate2Open || fractional.Frame != 2 || fractional.Spawns != 1 || fractional.Bad) return 4;
    puts("00d0ee70_TEST PASS");
    return 0;
}
