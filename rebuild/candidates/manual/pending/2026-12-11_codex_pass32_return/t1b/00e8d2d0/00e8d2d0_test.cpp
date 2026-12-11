#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>
#include "engine/TRetVoid.h"
static void check(bool b) { if (!b) std::exit(1); }
static bool eq(const char* a,const char* b){return std::strcmp(a,b)==0;}
struct Scenario {
    int stop,checks,frames,lookups,creations,near,removed,attempts,heroAttempts,health,speech,task,fx,teleport,movie,camera,given,cut1,cut2;
    int countdown,activePause,activeMovie,cleaned;
    bool own,level,wait,nearCold,nearMurder,talk,dead,seen;
};
static Scenario* run;
typedef std::string CCharString;
enum ETextGroupSelectionMethod{T_DEFAULT};
enum EScriptAIPriority{SCRIPT_AI_PRIORITY_HIGHEST=4};
struct CScriptThing {
    int id;
    CScriptThing(int i=0):id(i){}
    int GetPos() const {return id;}
    bool MsgIsTalkedToBy(const char* n) const {check(id==6 && eq(n,"SCRIPT_NAME_HERO"));return run->talk;}
};
struct CScriptGameResourceObjectScriptedThingBase {
    int id;
    CScriptGameResourceObjectScriptedThingBase():id(0){}
    bool IsValid() const {return id!=0;}
    void Release(){check(id==6);id=0;}
    CScriptThing GetScriptThing()const {return CScriptThing(id);}
    void Speak(CScriptThing hero,const char* n,ETextGroupSelectionMethod,int a,int b,int c){
        check(id==6 && hero.id==1 && eq(n,"TEXT_QST_026_GHOST_GETTING_COLD") && !a && b && !c && run->activePause);++run->speech;run->countdown=run->wait;
    }
    bool IsPerformingScriptTask() const {return run->countdown-->0;}
};
struct CScriptGameResourceObjectMovieBase {
    bool started;
    CScriptGameResourceObjectMovieBase():started(false){}
    ~CScriptGameResourceObjectMovieBase(){if(started){check(!run->activePause);--run->activeMovie;++run->cleaned;}}
};
struct GameInterface {
    CScriptThing GetHero(){return CScriptThing(1);}
    bool IsObjectInThingsPossession(const char* n,CScriptThing h){check(eq(n,"OBJECT_GHOST_GRANNY_NECKLACE")&&h.id==1);return run->own;}
    bool IsLevelLoaded(const char* n){check(eq(n,"Greatwood_3"));bool b=run->level;run->level=true;return b;}
    void NewScriptFrame();
    CScriptThing GetThingWithScriptName(const char* n){
        const char* names[]={"M_GhostGrannyGettingColder","M_GhostGrannyMurderPoint","M_GhostGrannyGiveNecklace","M_HeroPointForGetNecklaceCS","GhostGrannyBandit"};
        for(int i=0;i<5;++i) if(eq(n,names[i])){++run->lookups;return CScriptThing(i==4?8:2+i);}
        check(false);return CScriptThing();
    }
    CScriptThing CreateCreature(const char* n,int pos,const char* text,bool b){check(eq(n,"CREATURE_GHOST_VILLAGER_FEMALE") && pos==2 && !*text && !b);++run->creations;return CScriptThing(6);}
    CScriptThing CreateCreatureNearby(const char* n,int pos,float dist,const char* text,bool b){check(eq(n,"CREATURE_GHOST_VILLAGER_FEMALE") && pos==1 && dist==10 && !*text && !b);++run->near;return CScriptThing(7);}
    void EntitySetAllStategroupsEnabled(CScriptThing g,bool b){check((g.id==6 || g.id==7) && !b);}
    void EntitySetTargetable(CScriptThing g,bool b){check((g.id==6 || g.id==7) && !b);}
    void EntitySetAsDrawable(CScriptThing g,bool b){check(g.id==7 && !b);}
    bool StartScriptingEntity(CScriptThing g,CScriptGameResourceObjectScriptedThingBase& handle,EScriptAIPriority p){
        check(p==SCRIPT_AI_PRIORITY_HIGHEST);
        if(g.id==6 || g.id==7){++run->attempts;if(run->wait && (g.id==6?run->attempts==1:run->attempts==3))return false;}
        if(g.id==1){++run->heroAttempts;if(run->wait && run->near && run->heroAttempts==(run->cut2?2:1))return false;}
        handle.id=g.id;return true;
    }
    void RemoveThing(CScriptThing g,bool b,bool c){check(g.id==6 && !b && c);++run->removed;}
    void StartMovieSequence(const char* n,CScriptGameResourceObjectMovieBase& m){check(!*n && !m.started && !run->activeMovie);m.started=true;++run->activeMovie;++run->movie;}
    void FixMovieSequenceCamera(bool b){check(run->activePause);check((++run->camera%2)==(int)b);}
    void GiveHeroObject(const char* n,int count,bool b){check(run->cut1 && run->activePause && eq(n,"OBJECT_GHOST_GRANNY_NECKLACE") && count==-1 && !b);++run->given;}
    void CreateEffect(const char* n,int pos,const char* name,float size,bool a,bool b){check(eq(n,"Ghost_Appear_01") && pos==2 && !*name && size==0 && !a && !b);++run->fx;}
    void EntityTeleportToThing(CScriptThing g,CScriptThing dest,bool b){check(g.id==6 && dest.id==2 && !b);++run->teleport;}
    float GetHealth(CScriptThing g){check(g.id==6);++run->health;return run->dead?0:5;}
};
struct CWideScreenMagicPauseEntities {
    CWideScreenMagicPauseEntities(GameInterface&){check(run->activeMovie==1);++run->activePause;}
    ~CWideScreenMagicPauseEntities(){--run->activePause;}
};
struct ScriptDef{long GGN_GhostSpawnDistance,GGN_GhostSpawnNearby;};
static ScriptDef def={16,10};static ScriptDef* pGlobalScriptDef=&def;
static bool IsDistanceBetweenThingsUnder(CScriptThing a,CScriptThing hero,float d){
    check(hero.id==1 && d==16 && (a.id==2 || a.id==3));return a.id==2?run->nearCold:run->nearMurder;
}
typedef std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> Actors;
static void RunCutsceneMacro(const char* n,Actors& m,int a,int b,bool c,bool d){
    check(!a && !b && !c && d && run->activePause && (run->camera%2)==1 && m["HERO"].id==1);
    if(eq(n,"CS_GHOSTGRANNY_NECKLACE")){check(m.size()==2 && m["GRAN"].id==7);++run->cut1;}
    else {check(eq(n,"CS_GHOSTGRANNY_MURDERED") && m.size()==3 && m["GRAN"].id==6 && m["BANDIT"].id==8);++run->cut2;}
}
namespace NScript {
struct CV_GhostGrannyNecklaceScript {
    GameInterface* Game;bool HeroKnowsAboutNecklace,BanditKilled,WarnedGettingCold,GuidedToBanditLocation;
    bool IsActiveThreadTerminating(){return ++run->checks==run->stop;}
    void GhostGrannyHints();
};
}
static NScript::CV_GhostGrannyNecklaceScript* script;
void GameInterface::NewScriptFrame(){
    check(++run->frames<20);script->HeroKnowsAboutNecklace=true;
    if(run->attempts>=1 && !run->activeMovie && (script->WarnedGettingCold || !run->nearCold) && (script->GuidedToBanditLocation || !run->nearMurder) && run->seen)script->BanditKilled=true;
    if(run->attempts>=1 && !run->activeMovie)run->seen=true;
}
void NScript::CV_GhostGrannyNecklaceScript::GhostGrannyHints()
{
    TRetVoid _Fail_Val;
    if (Game->IsObjectInThingsPossession("OBJECT_GHOST_GRANNY_NECKLACE", Game->GetHero())) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        return _Fail_Val.Return();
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
static int simulate(int mode,int stop) {
    Scenario s={0};run=&s;s.stop=stop;s.own=mode==0;s.level=mode!=3;s.wait=mode==3;s.nearCold=mode>=2;s.nearMurder=mode>=2;s.talk=mode==3;s.dead=mode==4;
    GameInterface game;NScript::CV_GhostGrannyNecklaceScript q={&game,mode!=3,mode==1,false,false};script=&q;
    q.GhostGrannyHints();check(!s.activeMovie && !s.activePause && s.cleaned==s.movie);
    if(!stop) {
        if(s.own) {check(!s.creations && !s.given);}
        else{
            check(s.creations==1 && s.near==1 && s.removed==1 && s.given==1 && s.cut1==1);
            check(s.fx==(int)s.nearCold && s.teleport==s.fx && s.cut2==(int)s.nearMurder && q.WarnedGettingCold==s.nearCold && q.GuidedToBanditLocation==s.nearMurder);
            check(s.camera==2*(s.cut1+s.cut2) && (s.dead?s.speech==0:((s.speech>0)==s.nearCold)));
        }
    } else check(s.checks==stop);
    return s.checks;
}
int main(){
    for(int mode=0;mode<5;++mode){int count=simulate(mode,0);for(int stop=1;stop<=count;++stop)simulate(mode,stop);}
    puts("00e8d2d0_TEST PASS");return 0;
}
