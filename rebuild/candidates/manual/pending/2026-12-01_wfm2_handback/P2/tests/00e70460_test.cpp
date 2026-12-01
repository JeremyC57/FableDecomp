#define FABLE_RETAIL_BE_EVIL_MORALITY_PASS29
#include "engine/EMorality.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/EHeroAbility.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
static void check(bool ok){if(!ok)exit(2);}
struct Setup{int mask,hp,stop,wait,claim,drop,range;bool valid;} cfg;
struct Run{char trace[4096];int used,polls,claims,movies,pauses,busy,handles,nearCalls,farCalls,morals,opened,predicateBuilds,predicateDrops,predicateClones;
 void log(char c){check(used+1<int(sizeof(trace)));trace[used++]=c;trace[used]=0;}
 bool quit(){log('?');return ++polls>=cfg.stop;}
};
static Run actual,want;
static int liveHealthArguments;
static unsigned long healthArgumentCreates;
static unsigned long healthArgumentDrops;
struct CScriptThing{
 int id;
 bool healthArgument;
 CScriptThing(int n=0,bool forHealth=false):id(n),healthArgument(forHealth){
  if(healthArgument){++liveHealthArguments;++healthArgumentCreates;}
 }
 CScriptThing(const CScriptThing& other):id(other.id),healthArgument(other.healthArgument){
  if(healthArgument){++liveHealthArguments;++healthArgumentCreates;}
 }
 ~CScriptThing(){
  if(healthArgument){check(liveHealthArguments>0);--liveHealthArguments;++healthArgumentDrops;}
 }
 bool MsgIsTalkedToBy(const char*n)const{check(!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('t');return(cfg.mask&1)!=0;}
 bool MsgIsHitBy(const char*n)const{check(!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('h');return(cfg.mask&2)!=0;}
 bool MsgIsHitByAnySpecialAbilityFrom(const char*n)const{check(!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('a');return(cfg.mask&4)!=0;}
 bool MsgIsHitBySpecialAbilityFrom(EHeroAbility e,const char*n)const{check(e==14&&!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('x');return(cfg.mask&8)!=0;}
};
struct TRetVoid{void Return(){actual.log('F');}};
struct CPredicateBase {
 virtual bool operator()() const = 0;
 virtual CPredicateBase* Clone() const = 0;
 virtual ~CPredicateBase() {}
};
struct CIsThingAlive : CPredicateBase {
 explicit CIsThingAlive(const CScriptThing& thing):Thing(thing) { ++actual.predicateBuilds; }
 virtual ~CIsThingAlive() { ++actual.predicateDrops; }
 virtual bool operator()() const { return Thing.id==1; }
 virtual CPredicateBase* Clone() const {
  ++actual.predicateClones;
  return new CIsThingAlive(Thing);
 }
private:
 CScriptThing Thing;
};
static CPredicateBase* activePredicate;
struct CScriptGameResourceObjectMovieBase{
 CScriptGameResourceObjectMovieBase(){actual.log('m');++actual.movies;}
 ~CScriptGameResourceObjectMovieBase(){check(liveHealthArguments==0);check(!actual.pauses);--actual.movies;actual.log('M');}
};
struct CScriptGameResourceObjectScriptedThingBase{
 CScriptThing actor;
 CScriptGameResourceObjectScriptedThingBase():actor(1){++actual.handles;actual.log('b');}
 ~CScriptGameResourceObjectScriptedThingBase(){--actual.handles;actual.log('B');}
 bool IsValid()const{actual.log('v');return cfg.valid;}
 void Release(){actual.log('r');}
 CScriptThing GetScriptThing()const{check(liveHealthArguments==0);return CScriptThing(actor.id,true);}
 void Speak(const CScriptThing& hero,const char* line,ETextGroupSelectionMethod method,bool a,bool b,bool c){
  check(liveHealthArguments==0);check(hero.id==2&&method==0&&!a&&b&&!c&&actual.pauses==1);char code=0;
  if(!strcmp(line,"TEXT_QST_088_BE_EVIL_INTRO"))code='I';
  if(!strcmp(line,"TEXT_QST_088_BE_EVIL_OPENING"))code='R';
  if(!strcmp(line,"TEXT_QST_088_BE_EVIL_ALREADY_EVIL_OPENING"))code='H';
  check(code!=0);actual.log(code);actual.busy=cfg.wait;
 }
 bool IsPerformingScriptTask(){actual.log('q');return actual.busy-->0;}
};
struct Interface{
 CScriptThing hero;
 Interface():hero(2){}
 void NewScriptFrame(){
  check(actual.predicateBuilds==2 && actual.predicateDrops==1 && activePredicate && (*activePredicate)());
  actual.log('.');
 }
 bool StartScriptingEntity(const CScriptThing&t,CScriptGameResourceObjectScriptedThingBase&,EScriptAIPriority p){check(t.id==1&&p==4);actual.log('c');return actual.claims++>=cfg.claim;}
 void EntitySetAsKillable(const CScriptThing&t,bool a,bool b){check(t.id==1&&!a&&!b);actual.log('k');}
 void EntitySetAsToAddToComboMultiplierWhenHit(const CScriptThing&t,bool a){check(t.id==1&&!a);actual.log('j');}
 void SetThingPersistent(const CScriptThing&t,bool value){check(t.id==1 && value);actual.log('p');}
 void EntitySetAsDamageable(const CScriptThing&t,bool value){check(t.id==1 && !value);actual.log('d');}
 CScriptThing GetNearestWithDefName(const CScriptThing&t,const char*n){
  check(t.id==1 && !strcmp(n,"REGION_EXIT_POINT"));actual.log('N');return CScriptThing(3);}
 void SetRegionExitAsActive(const CScriptThing&t,bool value){check(t.id==3);actual.log(value?'1':'0');if(value)++actual.opened;}
 float GetHeroMorality(){actual.log('u');return actual.morals++ ? 8.0f-float(cfg.drop):8.0f;}
 EMorality GetHeroMoralityCategory(){actual.log('c');return static_cast<EMorality>((cfg.mask&2)?0:3);}
 void SetThingHasInformation(const CScriptThing&t,bool a,bool b,bool c){check(t.id==1&&!a&&!b&&!c);actual.log('i');}
 void StartMovieSequence(const char*n,CScriptGameResourceObjectMovieBase&){check(!*n&&actual.movies==1);actual.log('s');}
 float GetHealth(const CScriptThing&t){check(t.id==1 && t.healthArgument && liveHealthArguments>0);actual.log('g');return float(cfg.hp);}
 CScriptThing& GetHero(){check(liveHealthArguments==0);return hero;}
 void EntitySetThingAsAllyOfThing(const CScriptThing&a,const CScriptThing&b){check(a.id+b.id==3);actual.log(a.id==1?'u':'U');}
};
struct CWideScreenMagicPauseEntities{
 CWideScreenMagicPauseEntities(Interface&){check(actual.movies==1);++actual.pauses;actual.log('p');}
 ~CWideScreenMagicPauseEntities(){--actual.pauses;actual.log('P');}
};
struct Definition { int DemonDoor_BeEvil_TriggerDistance; float DemonDoor_BeEvil_EvilnessNeeded; };
static Definition def={16,2.0f};static Definition* pGlobalScriptDef=&def;
static bool IsDistanceBetweenThingsUnder(const CScriptThing&a,const CScriptThing&b,float r){
 check(a.id==1 && b.id==2 && r==16.0f);actual.log('<');return actual.nearCalls++>=cfg.range;
}
static bool IsDistanceBetweenThingsOver(const CScriptThing&a,const CScriptThing&b,float r){
 check(a.id==1 && b.id==2 && r==16.0f);actual.log('>');return (cfg.mask&4) && (actual.farCalls++%2==0);
}
namespace NScript {struct CV_DemonDoorsScript {
 void FadeOutFaceAndOpenDoor(const CScriptThing& t,const char* n){ check(t.id==1 && !strcmp(n,"DD_BeEvil") && actual.pauses==1);actual.log('D'); }
 struct CDF_BeEvil {
  Interface& Game; CScriptThing Me; CV_DemonDoorsScript& ParentClass; bool EvilEnough;
  CDF_BeEvil(CV_DemonDoorsScript& parent, Interface& game):Game(game),ParentClass(parent),EvilEnough(true){}
  void Main();bool IsActiveThreadTerminating(){return actual.quit();}
  void SetPredicate(const CPredicateBase& predicate){
   check(!activePredicate && predicate() && actual.predicateBuilds==1 && actual.predicateDrops==0);
   activePredicate=predicate.Clone();
   check(activePredicate && activePredicate!=&predicate && (*activePredicate)());
   actual.log('S');
  }
 };
};}
inline void NScript::CV_DemonDoorsScript::CDF_BeEvil::Main()
{
    TRetVoid _Fail_Val;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    {
        // Inferred: guard names the original anonymous predicate only for this expression.
        // The native constructor is inlined and the ordinary destructor is called immediately after SetPredicate.
        const CPredicateBase& guard = CIsThingAlive(Me);
        SetPredicate(guard);
        // Inline-budget: split the scope exit from construction. The plain expression expands teardown,
        // while applying zero depth to the whole statement removes 16 bytes of inlined construction.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
            // Inline-budget: this early return calls the scripted resource destructor.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
    }
    if (IsActiveThreadTerminating()) {
            _Fail_Val.Return();
            // Inline-budget: this early return calls the scripted resource destructor.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            return;
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
    Game.SetThingPersistent(Me, true);
    Game.EntitySetAsDamageable(Me, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game.EntitySetAsKillable(Me, false, false);
    CScriptThing region_exit = Game.GetNearestWithDefName(Me, "REGION_EXIT_POINT");
    Game.SetRegionExitAsActive(region_exit, false);
    EvilEnough = false;
    for (; true; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        while (!IsDistanceBetweenThingsUnder(Me, Game.GetHero(), (float)pGlobalScriptDef->DemonDoor_BeEvil_TriggerDistance)) {
            Game.NewScriptFrame();
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        float initial_morality = Game.GetHeroMorality();
        for (; true; Game.NewScriptFrame()) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            bool at_max_morality = Game.GetHeroMoralityCategory() == MORALITY_SUPER_EVIL;
            if (at_max_morality || initial_morality - Game.GetHeroMorality() >= pGlobalScriptDef->DemonDoor_BeEvil_EvilnessNeeded) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                EvilEnough = true;
            }
            if (IsDistanceBetweenThingsOver(Me, Game.GetHero(), (float)pGlobalScriptDef->DemonDoor_BeEvil_TriggerDistance))
                break;
            if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                if (EvilEnough) {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (!at_max_morality) {
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_OPENING", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    } else {
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                            seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_ALREADY_EVIL_OPENING", GROUP_SELECT_NONE, false, true, false);
                            while (seh_me.IsPerformingScriptTask()) {
                                Game.NewScriptFrame();
                                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                            }
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                    }
                    ParentClass.FadeOutFaceAndOpenDoor(Me, "DD_BeEvil");
                    Game.SetRegionExitAsActive(region_exit, true);
                    return;
                } else {
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    CScriptGameResourceObjectMovieBase speech_movie;
                    Game.StartMovieSequence("", speech_movie);
                    CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
                    if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                        seh_me.Speak(Game.GetHero(), "TEXT_QST_088_BE_EVIL_INTRO", GROUP_SELECT_NONE, false, true, false);
                        while (seh_me.IsPerformingScriptTask()) {
                            Game.NewScriptFrame();
                            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                        }
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                }
            }
        }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }

}


static void record(const char* p){while(*p)want.log(*p++);}
static bool stop(const char* cleanup){
 if(!want.quit())return false;
 want.log('F');record(cleanup);return true;
}
static bool reference(bool evil){
 record("bS.");if(stop("B"))return evil;
 record("v");if(cfg.valid)record("r");
 for(int i=0;i<cfg.claim;++i){record("c.");if(stop("B"))return evil;}
 record("c");if(stop("B"))return evil;record("pdjkN0");evil=false;
 for(;;){
  if(stop("B"))return evil;
  for(;;){record("<");if(want.nearCalls++>=cfg.range)break;record(".");if(stop("B"))return evil;}
  if(stop("B"))return evil;
  record("u");const int initial=want.morals++?8-cfg.drop:8;
  for(;;){
   if(stop("B"))return evil;
   record("c");
   const bool maximum=(cfg.mask&2)!=0;
   if(!maximum){record("u");++want.morals;}
   if(maximum || initial-(8-cfg.drop)>=2){if(stop("B"))return evil;evil=true;}
   record(">");if((cfg.mask&4) && (want.farCalls++%2==0))break;
   record("t");
   if(cfg.mask&1){
    if(stop("B") || stop("B"))return evil;
    record("msp");
    if(evil && stop("PMB"))return evil;
    record("g");
    if(cfg.hp>0){
     want.log(evil?(maximum?'H':'R'):'I');
     for(int k=0;k<cfg.wait;++k){record("q.");if(stop("PMB"))return evil;}
     record("q");if(stop("PMB"))return evil;
    }
    if(evil){record("D1PMB");++want.opened;return true;}record("PM");
   }
   record(".");
  }
  if(stop("B") || stop("B"))return evil;
  record(".");
 }
}
int main(){
 {
  CScriptThing missing(0);
  CIsThingAlive filter(missing);
  CPredicateBase* copy=filter.Clone();
  check(!filter() && !(*copy)());
  missing.id=1;
  check(!filter() && !(*copy)());
  delete copy;
 }
 Interface game; NScript::CV_DemonDoorsScript parent;
 for(cfg.mask=0;cfg.mask<8;++cfg.mask)for(cfg.hp=-1;cfg.hp<=1;++cfg.hp)
 for(cfg.wait=0;cfg.wait<=2;++cfg.wait)for(cfg.claim=0;cfg.claim<=1;++cfg.claim)
 for(cfg.range=0;cfg.range<=1;++cfg.range)for(cfg.drop=1;cfg.drop<=3;++cfg.drop)
 for(int valid=0;valid<2;++valid)for(cfg.stop=1;cfg.stop<=32;++cfg.stop){
  memset(&actual,0,sizeof(actual));memset(&want,0,sizeof(want));cfg.valid=valid!=0;
  NScript::CV_DemonDoorsScript::CDF_BeEvil door(parent,game);door.Me.id=1;
  const bool expected=reference(door.EvilEnough);door.Main();
  if(strcmp(want.trace,actual.trace)){fprintf(stderr,"%s\n%s\n",want.trace,actual.trace);return 2;}
  check(activePredicate && (*activePredicate)() && actual.predicateClones==1 && actual.predicateDrops==1);
  door.Me.id=0;
  check((*activePredicate)());
  delete activePredicate;
  activePredicate=0;
  check(actual.predicateDrops==2 && liveHealthArguments==0 && healthArgumentCreates==healthArgumentDrops);
  check(expected==door.EvilEnough && actual.opened==want.opened && !actual.handles && !actual.movies && !actual.pauses);
 }
 check(healthArgumentCreates>0 && healthArgumentCreates==healthArgumentDrops);
 puts("00e70460_TEST PASS");return 0;
}
