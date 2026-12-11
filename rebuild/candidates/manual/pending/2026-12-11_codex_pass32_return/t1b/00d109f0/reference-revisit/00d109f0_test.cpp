#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <map>
#include <vector>
#include "engine/TRetVoid.h"
static void ck(bool v){if(!v)std::exit(1);}
static bool eq(const char* a,const char* b){return std::strcmp(a,b)==0;}
typedef std::string CCharString;
enum {HERO_ABILITY_GHOST_SWORD_SPELL=1,HERO_ABILITY_SUMMON_SPELL=2,MUSIC_SET_NULL=3,MUSIC_SET_BOSS=4,SCRIPT_AI_PRIORITY_HIGHEST=4};
struct Scenario{
    bool alive,wait,quest,ui;int walls,shown,checks,stop,frames,entrance,resident,health,hudValues,pause,movie,camera,scenes,remove,experience,morality,renown,teleport,door,cancel,ability,autosave,reset;
};
static Scenario* run;
struct CRGBColour {CRGBColour(int r,int g,int b,int a){ck(r==255 && !g && !b && a==255);}};
struct CScriptThing{int id;CScriptThing(int i=0):id(i){} int GetPos()const{return id;} bool IsAlive() const{ck(id==3);return run->alive;}};
struct CScriptGameResourceObjectScriptedThingBase {int id;CScriptGameResourceObjectScriptedThingBase():id(0){}void Release(){ck(id==3);id=0;}};
struct CScriptGameResourceObjectMovieBase {bool started;CScriptGameResourceObjectMovieBase():started(false){}~CScriptGameResourceObjectMovieBase(){if(started){ck(run->pause==0);--run->movie;}}};
struct CTimer{int n;void operator=(int t){ck(t==5);n=run->wait?1:0;}int GetTime(){return n--;}};
struct GameInterface{
    bool IsLevelLoaded(const char* n){int* x=eq(n,"BanditCampBoss")?&run->entrance:&run->resident;ck(x==&run->entrance || eq(n,"BanditCampResidential"));return ++*x>1 || !run->wait;}
    void NewScriptFrame(){ck(++run->frames<20);if(run->ui)run->health=20;}
    void CancelUsingAbility(int a){ck(a==1 || a==2);++run->cancel;}
    void SetAbilityAvailability(int a,bool enable){ck(a==1 || a==2);run->ability+=enable?1:-1;}
    void AutoSaveCheckPoint(){++run->autosave;}
    CScriptThing GetThingWithScriptName(const char* n){ck(eq(n,"Gate3Inner")||eq(n,"BanditKingSpawn"));return CScriptThing(eq(n,"Gate3Inner")?1:2);}
    void SetThingAsUsable(CScriptThing t,bool v){ck(t.id==1 && !v);}
    void SetTeleportingAsActive(bool v){run->teleport+=v?1:-1;}
    void OverrideMusic(int m,bool a,bool b){ck((m==MUSIC_SET_NULL || m==MUSIC_SET_BOSS) && !a && !b);}
    CScriptThing CreateCreature(const char* def,int pos,const char* n,bool b){ck(pos==2 && !b);if(eq(def,"CREATURE_BOSS_BANDIT_KING")){ck(eq(n,"BanditKing"));return CScriptThing(3);}ck(eq(def,"CREATURE_SISTER")&&eq(n,"HeroSister"));return CScriptThing(5);}
    void StartScriptingEntity(CScriptThing t, CScriptGameResourceObjectScriptedThingBase& h,int p){ck(p==4);h.id=t.id;}
    CScriptThing GetHero(){return CScriptThing(4);}
    void StartMovieSequence(const char* n,CScriptGameResourceObjectMovieBase& m){ck(!*n && !m.started && !run->movie);m.started=true;++run->movie;}
    void FixMovieSequenceCamera(bool b){ck(run->pause && (++run->camera%2)==(int)b);}
    void SetAllowScreenFadingIfAlreadyFaded(bool e){ck(run->pause && (e?run->scenes==0:run->scenes==1));}
    float GetHealth(CScriptThing t){ck(t.id==3);return (float)run->health;}
    void ActivateQuest(const char* n){ck(eq(n,"Q_BanditCamp_Barriers"));run->quest=true;}
    void GetAllThingsWithScriptName(const char* n,std::vector<CScriptThing>& walls){ck(eq(n,"InvisibleWall"));for(int i=0;i<run->walls;++i)walls.push_back(CScriptThing(11+i));}
    void EntitySetAsDrawable(CScriptThing w,bool b){ck(!b && w.id==11+run->shown++);}
    void EntitySetAsKillable(CScriptThing t,bool a,bool b){ck(t.id==3 && !a && b);}
    void EntitySetFacingAngleTowardsThing(CScriptThing a,CScriptThing b,bool v){ck(a.id==3 && b.id==4 && !v);}
    void DisplayQuestInfo(bool b){run->ui=b;}
    long AddQuestInfoBar(float h,float z,CRGBColour,CRGBColour,const char* ico,const char* n,float scale){ck(run->ui && h==run->health && z==0 && eq(ico,"HUD_QUEST_ICON_TWINBLADE") && !*n && scale==1);return 17;}
    void UpdateQuestInfoBar(long b,float h,float lo,float hi){ck(b==17 && h==run->health && lo==-1 && hi==-1);++run->hudValues;}
    void DeactivateQuest(const char* n,int a){ck(run->quest && eq(n,"Q_BanditCamp_Barriers") && !a);run->quest=false;}
    void RemoveQuestInfoElement(long b){ck(!run->ui && b==17);}
    void StopOverrideMusic(bool b){ck(!b);}
    void ModifyThingHealth(CScriptThing t,float delta,bool b){ck(t.id==3 && !b);run->health+=(int)delta;}
    void PlayAVIMovie(const char* n){ck(eq(n,"Data\\Video\\3_theresa_flashback_comp.xmv") && run->scenes==3);}
    CScriptThing GetNearestWithScriptName(CScriptThing t,const char* n){ck(t.id==1 && eq(n,"CROWDBANDITS"));return CScriptThing(8);}
    void RemoveThing(CScriptThing t,bool a,bool b){ck(t.id==8 && !a && b);++run->remove;}
    void ResetPlayerCreatureCombatMultiplier(){++run->reset;}
    void GiveHeroExperience(long amount){ck(amount==70);++run->experience;}
    void Pause(float t){ck(t==0.2f);}
    void FadeScreenIn(){}
    void OpenDoor(CScriptThing t){ck(t.id==1);++run->door;}
    void GiveHeroRenownPoints(float f){ck(f==16);++run->renown;}
    void GiveHeroMorality(float f){run->morality=(int)f;}
};
struct CWideScreenMagicPauseEntities{CWideScreenMagicPauseEntities(GameInterface&){ck(run->movie==1);++run->pause;}~CWideScreenMagicPauseEntities(){--run->pause;}};
struct ScriptDef{long BAC_TheresaExperienceGift;float BAC_RenownAward,BAC_TwinBladeKilledMorality,BAC_TwinBladeSavedMorality;};
static ScriptDef def={70,16,-8,9};static ScriptDef* pGlobalScriptDef=&def;
struct MasterData{bool BodyGuardsMustStandAndWait;};
typedef std::map<CCharString,CScriptGameResourceObjectScriptedThingBase> Actors;
static void RunCutsceneMacro(const char* n,Actors& m,int a,int b,bool f,bool last){
    const char* names[]={"CS_BANDITKING_INTRO_BLACK","CS_BANDITKING_INTRO","CS_BANDITKING_THERESA","CS_BANDITKING_THERESA_END"};
    int idx=run->scenes++;ck(idx<4 && eq(n,names[idx]) && !a && !b && !f && last==(idx!=0) && run->pause && m["HERO"].id==4);
    if(idx>=1)ck(m["KING"].id==3);if(idx>=2)ck(m["SISTER"].id==5);
}
namespace NScript{struct CQ_BanditCampBossBattleScript{
    GameInterface& Game;MasterData& MasterScriptData;bool BanditKingFightStarted,BanditKingFightEnded,BanditsNeededForCutscene,TheresaFrescoShown,ItsAllOver,TwinBladeKilled,MissionSucceeded;
    bool IsActiveThreadTerminating(){return ++run->checks==run->stop;}
    void BanditKingMissionProcess();
};}

#define TE_T if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
void NScript::CQ_BanditCampBossBattleScript::BanditKingMissionProcess()
{
    TRetVoid _Fail_Val;
    while (!Game.IsLevelLoaded("BanditCampBoss")) {
        Game.NewScriptFrame();
        TE_T;
    }
    TE_T;
    Game.CancelUsingAbility(HERO_ABILITY_GHOST_SWORD_SPELL);
    Game.CancelUsingAbility(HERO_ABILITY_SUMMON_SPELL);
    Game.SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, false);
    Game.SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, false);
    Game.AutoSaveCheckPoint();
    Game.SetThingAsUsable(Game.GetThingWithScriptName("Gate3Inner"), false);
    Game.SetTeleportingAsActive(false);
    CScriptThing BanditKing;
    Game.OverrideMusic(MUSIC_SET_NULL, false, false);
    {
        BanditKing = Game.CreateCreature("CREATURE_BOSS_BANDIT_KING", Game.GetThingWithScriptName("BanditKingSpawn").GetPos(), "BanditKing", false);
        CScriptGameResourceObjectScriptedThingBase seh_king;
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        Game.SetAllowScreenFadingIfAlreadyFaded(true);
        RunCutsceneMacro("CS_BANDITKING_INTRO_BLACK", mymap, 0, 0, false, false);
        Game.SetAllowScreenFadingIfAlreadyFaded(false);
        mymap["HERO"] = seh_hero;
        mymap["KING"] = seh_king;
        RunCutsceneMacro("CS_BANDITKING_INTRO", mymap, 0, 0, false, true);
        Game.FixMovieSequenceCamera(false);
    }
    long ScaredHealth = (Game.GetHealth(BanditKing)) / 4;
    Game.ActivateQuest("Q_BanditCamp_Barriers");
    std::vector<CScriptThing> AllWalls;
    Game.GetAllThingsWithScriptName("InvisibleWall", AllWalls);
    if (false) {} else for (long i = 0; i < AllWalls.size(); ++i) {
        TE_T;
        Game.EntitySetAsDrawable(AllWalls[i], false);
    }
    TE_T;
    Game.EntitySetAsKillable(BanditKing, false, true);
    BanditKingFightStarted = true;
    MasterScriptData.BodyGuardsMustStandAndWait = true;
    Game.OverrideMusic(MUSIC_SET_BOSS, false, false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_king;
        Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
        CTimer DelayBanditKingTimer;
        DelayBanditKingTimer = 5;
        Game.EntitySetFacingAngleTowardsThing(BanditKing, Game.GetHero(), false);
        while (DelayBanditKingTimer.GetTime() > 0) {
            Game.NewScriptFrame();
            TE_T;
        }
        TE_T;
        seh_king.Release();
    }
    Game.DisplayQuestInfo(true);
    long HealthBarIndex = Game.AddQuestInfoBar(Game.GetHealth(BanditKing), 0.0f, CRGBColour(255, 0, 0, 255), CRGBColour(255, 0, 0, 255), "HUD_QUEST_ICON_TWINBLADE", "", 1.0f);
    while (Game.GetHealth(BanditKing) > ScaredHealth) {
        Game.NewScriptFrame();
        TE_T;
        Game.UpdateQuestInfoBar(HealthBarIndex, Game.GetHealth(BanditKing), -1.0f, -1.0f);
    }
    TE_T;
    Game.DeactivateQuest("Q_BanditCamp_Barriers", 0);
    Game.DisplayQuestInfo(false);
    Game.RemoveQuestInfoElement(HealthBarIndex);
    Game.StopOverrideMusic(false);
    Game.ModifyThingHealth(BanditKing, ScaredHealth - Game.GetHealth(BanditKing), false);
    if (BanditKing.IsAlive()) {
        TE_T;
        BanditKingFightEnded = true;
        MasterScriptData.BodyGuardsMustStandAndWait = false;
        CScriptThing Sister = Game.CreateCreature("CREATURE_SISTER", Game.GetThingWithScriptName("BanditKingSpawn").GetPos(), "HeroSister", false);
        {
            BanditsNeededForCutscene = true;
            CScriptGameResourceObjectScriptedThingBase seh_king;
            CScriptGameResourceObjectScriptedThingBase seh_hero;
            CScriptGameResourceObjectScriptedThingBase seh_sister;
            Game.StartScriptingEntity(BanditKing, seh_king, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(Sister, seh_sister, SCRIPT_AI_PRIORITY_HIGHEST);
            Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
            mymap["KING"] = seh_king;
            mymap["HERO"] = seh_hero;
            mymap["SISTER"] = seh_sister;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.FixMovieSequenceCamera(true);
            RunCutsceneMacro("CS_BANDITKING_THERESA", mymap, 0, 0, false, true);
            Game.PlayAVIMovie("Data\\Video\\3_theresa_flashback_comp.xmv");
            TheresaFrescoShown = true;
            mymap["KING"] = seh_king;
            mymap["HERO"] = seh_hero;
            mymap["SISTER"] = seh_sister;
            RunCutsceneMacro("CS_BANDITKING_THERESA_END", mymap, 0, 0, false, true);
            Game.FixMovieSequenceCamera(false);
            Game.RemoveThing(Game.GetNearestWithScriptName(Game.GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
            Game.RemoveThing(Game.GetNearestWithScriptName(Game.GetThingWithScriptName("Gate3Inner"), "CROWDBANDITS"), false, true);
            Game.ResetPlayerCreatureCombatMultiplier();
            Game.GiveHeroExperience(pGlobalScriptDef->BAC_TheresaExperienceGift);
            BanditsNeededForCutscene = false;
        }
        ItsAllOver = true;
    }
    Game.Pause(0.2f);
    Game.FadeScreenIn();
    Game.OpenDoor(Game.GetThingWithScriptName("Gate3Inner"));
    Game.SetAbilityAvailability(HERO_ABILITY_GHOST_SWORD_SPELL, true);
    Game.SetAbilityAvailability(HERO_ABILITY_SUMMON_SPELL, true);
    while (!Game.IsLevelLoaded("BanditCampResidential")) {
        Game.NewScriptFrame();
        TE_T;
    }
    TE_T;
    if (TwinBladeKilled) {
        TE_T;
        Game.GiveHeroRenownPoints(pGlobalScriptDef->BAC_RenownAward);
        Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeKilledMorality);
    } else {
        TE_T;
        Game.GiveHeroMorality(pGlobalScriptDef->BAC_TwinBladeSavedMorality);
    }
    Game.SetTeleportingAsActive(true);
    MissionSucceeded = true;
}

static int test(bool alive,bool killed,bool wait,int walls,int stop){
    Scenario r={0};run=&r;r.alive=alive;r.wait=wait;r.walls=walls;r.stop=stop;r.health=100;
    GameInterface game;MasterData master={false};NScript::CQ_BanditCampBossBattleScript script={game,master};
    script.TwinBladeKilled=killed;script.BanditKingMissionProcess();
    ck(!r.pause && !r.movie);
    if(!stop){
        ck(script.MissionSucceeded && script.BanditKingFightStarted && script.BanditKingFightEnded==alive && !script.BanditsNeededForCutscene && script.TheresaFrescoShown==alive && script.ItsAllOver==alive && master.BodyGuardsMustStandAndWait!=alive);
        ck(r.ability==0 && r.teleport==0 && r.shown==walls && r.cancel==2 && r.autosave==1 && r.door==1 && !r.ui && !r.quest && r.health==25);
        ck(r.scenes==(alive?4:2) && r.camera==(alive?4:2) && r.remove==(alive?2:0) && r.reset==(int)alive && r.experience==(int)alive && r.morality==(killed?-8:9) && r.renown==(int)killed);
    }else ck(r.checks==stop && !script.MissionSucceeded);
    return r.checks;
}
int main(){for(int m=0;m<16;++m){int n=test((m&1)!=0,(m&2)!=0,(m&4)!=0,(m&8)?3:0,0);for(int s=1;s<=n;++s)test((m&1)!=0,(m&2)!=0,(m&4)!=0,(m&8)?3:0,s);}std::puts("00d109f0_TEST PASS");return 0;}
