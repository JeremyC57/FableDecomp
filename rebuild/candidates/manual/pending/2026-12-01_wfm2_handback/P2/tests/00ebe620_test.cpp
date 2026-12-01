#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "engine/EHeroAbility.h"
#define FABLE_RETAIL_PHASE1_ARCHER_PASS26
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
static void check(bool ok){if(!ok)exit(2);}
struct Setup{int mask,hp,stop,wait,claim;bool valid,intro;} cfg;
struct Run{char trace[4096];int used,polls,claims,movies,pauses,busy,handles;
 void log(char c){check(used+1<int(sizeof(trace)));trace[used++]=c;trace[used]=0;}
 bool quit(){log('?');return ++polls>=cfg.stop;}
};
static Run actual,want;
struct CScriptThing{
 int id;
 CScriptThing(int n=0):id(n){}
 bool MsgIsTalkedToBy(const char*n)const{check(!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('t');return(cfg.mask&1)!=0;}
 bool MsgIsHitBy(const char*n)const{check(!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('h');return(cfg.mask&2)!=0;}
 bool MsgIsHitByAnySpecialAbilityFrom(const char*n)const{check(!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('a');return(cfg.mask&4)!=0;}
 bool MsgIsHitBySpecialAbilityFrom(EHeroAbility e,const char*n)const{check(e==14&&!strcmp(n,"SCRIPT_NAME_HERO"));actual.log('x');return(cfg.mask&8)!=0;}
};
struct TRetVoid{void Return(){actual.log('F');}};
static int predicateDepth;
struct CPredicateBase { virtual ~CPredicateBase() {} };
struct CIsThingAlive : CPredicateBase {
 CIsThingAlive(const CScriptThing& thing){check(thing.id==1 && predicateDepth==0);++predicateDepth;}
 ~CIsThingAlive(){check(predicateDepth==1);--predicateDepth;}
};
struct CScriptGameResourceObjectMovieBase{
 CScriptGameResourceObjectMovieBase(){actual.log('m');++actual.movies;}
 ~CScriptGameResourceObjectMovieBase(){check(!actual.pauses);--actual.movies;actual.log('M');}
};
struct CScriptGameResourceObjectScriptedThingBase{
 CScriptThing actor;
 CScriptGameResourceObjectScriptedThingBase():actor(1){++actual.handles;actual.log('b');}
 ~CScriptGameResourceObjectScriptedThingBase(){--actual.handles;actual.log('B');}
 bool IsValid()const{actual.log('v');return cfg.valid;}
 void Release(){actual.log('r');}
 const CScriptThing& GetScriptThing()const{return actor;}
 void Speak(const CScriptThing& hero,const char* line,ETextGroupSelectionMethod method,bool a,bool b,bool c){
  check(hero.id==2&&method==0&&!a&&b&&!c&&actual.pauses==1);char code=0;
  if(!strcmp(line,"TEXT_QST_B20_WOMAN_ON_TALK"))code='I';
  if(!strcmp(line,"TEXT_QST_B20_WOMAN_REMINDER"))code='R';
  if(!strcmp(line,"TEXT_QST_B20_WOMAN_ON_HIT"))code='H';
  check(code!=0);actual.log(code);actual.busy=cfg.wait;
 }
 bool IsPerformingScriptTask(){actual.log('q');return actual.busy-->0;}
};
struct Interface{
 CScriptThing hero;
 Interface():hero(2){}
 void NewScriptFrame(){check(predicateDepth==0);actual.log('.');}
 bool StartScriptingEntity(const CScriptThing&t,CScriptGameResourceObjectScriptedThingBase&,EScriptAIPriority p){check(t.id==1&&p==4);actual.log('c');return actual.claims++>=cfg.claim;}
 void EntitySetAsKillable(const CScriptThing&t,bool a,bool b){check(t.id==1&&!a&&!b);actual.log('k');}
 void EntitySetAsToAddToComboMultiplierWhenHit(const CScriptThing&t,bool a){check(t.id==1&&!a);actual.log('j');}
 void SetThingHasInformation(const CScriptThing&t,bool a,bool b,bool c){check(t.id==1&&!a&&!b&&!c);actual.log('i');}
 void StartMovieSequence(const char*n,CScriptGameResourceObjectMovieBase&){check(!*n&&actual.movies==1);actual.log('s');}
 float GetHealth(const CScriptThing&t){check(t.id==1);actual.log('g');return float(cfg.hp);}
 CScriptThing GetHero()const{return hero;}
 void EntitySetThingAsAllyOfThing(const CScriptThing&a,const CScriptThing&b){check(a.id+b.id==3);actual.log(a.id==1?'u':'U');}
};
struct CWideScreenMagicPauseEntities{
 CWideScreenMagicPauseEntities(Interface&){check(actual.movies==1);++actual.pauses;actual.log('p');}
 ~CWideScreenMagicPauseEntities(){--actual.pauses;actual.log('P');}
};
namespace NScript{struct CV_OracleScript{struct CVO_Woman{
 CScriptThing Me;Interface& Game;bool SaidIntro; explicit CVO_Woman(Interface& game):Game(game){}
 void SetPredicate(const CPredicateBase&){check(predicateDepth==1);actual.log('S');}
 bool IsActiveThreadTerminating(){return actual.quit();}
 void Main();
};};}
inline void NScript::CV_OracleScript::CVO_Woman::Main()
{
    TRetVoid _Fail_Val;
    {
        // Inferred: guard scopes the anonymous predicate through SetPredicate.
        const CPredicateBase& guard = CIsThingAlive(Me);
        SetPredicate(guard);
        // Inline-budget: destroy the predicate out of line before the next frame.
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
    }
#ifdef _MSC_VER
#pragma inline_depth()
#endif

    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    }
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    Game.EntitySetAsKillable(Me, false, false);
    Game.EntitySetAsToAddToComboMultiplierWhenHit(Me, false);
    Game.SetThingHasInformation(Me, false, false, false);
    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
    do {
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (!SaidIntro) {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_B20_WOMAN_ON_TALK", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                }
                SaidIntro = true;
            } else {
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                    seh_me.Speak(Game.GetHero(), "TEXT_QST_B20_WOMAN_REMINDER", GROUP_SELECT_NONE, false, true, false);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                    }
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                }
            }
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }

#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            CScriptGameResourceObjectMovieBase speech_movie;
#ifdef _MSC_VER
#pragma inline_depth()
#endif

            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_B20_WOMAN_ON_HIT", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
                }
                if (IsActiveThreadTerminating()) { _Fail_Val.Return(); return; }
            }
            Game.EntitySetThingAsAllyOfThing(Me, Game.GetHero());
            Game.EntitySetThingAsAllyOfThing(Game.GetHero(), Me);
        }
        Game.NewScriptFrame();
    } while (!IsActiveThreadTerminating());
}

static void emit(const char*s){while(*s)want.log(*s++);}
static bool terminate(const char*cleanup){if(!want.quit())return false;emit("F");emit(cleanup);return true;}
static bool speech(char q){
 emit("g");if(cfg.hp<=0)return false;want.log(q);
 for(int i=0;i<cfg.wait;++i){emit("q.");if(terminate("PMB"))return true;}
 emit("q");return terminate("PMB");
}
static void simulate(bool& intro){
 emit("S.");if(terminate(""))return;
 emit("bv");if(cfg.valid)emit("r");
 for(int k=0;k<cfg.claim;++k){emit("c.");if(terminate("B"))return;}
 emit("c");if(terminate("B"))return;emit("kji");if(terminate("B"))return;
 for(;;){
  emit("t");if(cfg.mask&1){
   if(terminate("B"))return;emit("msp");if(terminate("PMB"))return;
   if(speech(intro?'R':'I'))return;intro=true;emit("PM");
  }
  emit("h");bool hit=(cfg.mask&2)!=0;
  if(!hit){emit("a");if(cfg.mask&4){emit("x");hit=!(cfg.mask&8);}}
  if(hit){if(terminate("B"))return;emit("msp");if(speech('H'))return;emit("uUPM");}
  emit(".");if(want.quit()){emit("B");return;}
 }
}
int main(){
 Interface game;
 for(cfg.mask=0;cfg.mask<16;++cfg.mask)for(cfg.hp=-1;cfg.hp<=1;++cfg.hp)
 for(cfg.wait=0;cfg.wait<=2;++cfg.wait)for(cfg.claim=0;cfg.claim<=2;++cfg.claim)
 for(int flags=0;flags<4;++flags)for(cfg.stop=1;cfg.stop<=32;++cfg.stop){
  memset(&actual,0,sizeof(actual));memset(&want,0,sizeof(want));cfg.valid=(flags&1)!=0;cfg.intro=(flags&2)!=0;
  NScript::CV_OracleScript::CVO_Woman woman(game);woman.Me.id=1;woman.SaidIntro=cfg.intro;
  bool intro=cfg.intro;simulate(intro);woman.Main();
  check(!strcmp(want.trace,actual.trace)&&!actual.movies&&!actual.pauses&&!actual.handles&&predicateDepth==0&&intro==woman.SaidIntro);
 }
 puts("00ebe620_TEST PASS");return 0;
}
