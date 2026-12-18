#include <map>
#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct TRetVoid {void Return(){}};
enum EScriptEntityMoveType {ENTITY_MOVE_RUN=1};
enum {SCRIPT_AI_PRIORITY_HIGHEST=4,HERO_ABILITY_HEAL_LIFE_SPELL=14,MUSIC_SET_ARENA_FIGHT=34};
enum Op {Check=1,Frame,Acquire,ReleaseOp,Look,Sheathe,Movie,CamOn,Short,Long,CamOff,End,Music,Attack,ResetTimer,Clear,Move};
static std::vector<int> events;
static void ev(int op){events.push_back(op);}
static void need(bool ok){if(!ok)exit(9);}
struct State {
    int frame, checks, cancel, kind, hits, wait, walk, retries, task, lag, movies, pauses, handles, timers, started;
};
static State st;
struct C3DVector{int id; explicit C3DVector(int i=0):id(i){}};
struct CCharString {
    const char* s;
    CCharString(const char* z=""):s(z){}
    bool operator<(const CCharString& rhs)const{return strcmp(s,rhs.s)<0;}
};
struct CScriptThing {
    int id; explicit CScriptThing(int i=1):id(i){}
    C3DVector GetHomePos() const {need(id==1);return C3DVector(6);}
    bool MsgIsHitBy(const char* who) const {
        need(id==1 && !strcmp(who,"SCRIPT_NAME_HERO"));
        if(st.kind==1 && st.hits){--st.hits;return true;}return false;
    }
    bool MsgIsHitByAnySpecialAbilityFrom(const char* who) const{
        need(id==1 && !strcmp(who,"SCRIPT_NAME_HERO"));return (st.kind==2||st.kind==3)&&st.hits;
    }
    bool MsgIsHitBySpecialAbilityFrom(int spell,const char* who) const {
        need(id==1 && !strcmp(who,"SCRIPT_NAME_HERO") && spell==HERO_ABILITY_HEAL_LIFE_SPELL);
        if(st.hits)--st.hits;return st.kind==3;
    }
};
struct CScriptGameResourceObjectMovieBase {
    CScriptGameResourceObjectMovieBase(){++st.movies;} ~CScriptGameResourceObjectMovieBase(){--st.movies;}
};
struct CScriptGameResourceObjectScriptedThingBase {
    int id;
    CScriptGameResourceObjectScriptedThingBase():id(0){++st.handles;}
    CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& h):id(h.id){++st.handles;}
    ~CScriptGameResourceObjectScriptedThingBase(){--st.handles;}
    bool IsValid()const{return id!=0;} void Release(){need(IsValid());id=0;ev(ReleaseOp);}
    CScriptThing GetScriptThing()const{need(id==1);return CScriptThing(id);}
    void MoveToPosition(const C3DVector& p,float range,EScriptEntityMoveType type,bool a,bool b){
        need(id==1 && p.id==6 && range==0 && type==ENTITY_MOVE_RUN && !a && b && st.walk>0);
        --st.walk;st.task=st.lag;ev(Move);
    }
    bool IsPerformingScriptTask(){if(st.task){--st.task;return true;}return false;}
};
static bool IsDistanceFromThingToPositionOver(const CScriptThing& t,const C3DVector& v,float distance){
    need(t.id==1 && v.id==6 && distance==2);return st.walk>0;
}
struct CTimer {
    int remaining;
    CTimer():remaining(0){++st.timers;}~CTimer(){--st.timers;}
    CTimer& operator=(long n){need(n==20);remaining=st.wait+1;ev(ResetTimer);return *this;}
    bool operator>(long n){need(n==0);return remaining-->0;}
};
struct GameMock {
    CScriptThing GetHero(){return CScriptThing(2);}
    void NewScriptFrame(){ev(Frame);++st.frame;}
    bool StartScriptingEntity(const CScriptThing& who,CScriptGameResourceObjectScriptedThingBase& out,int priority){
        need(priority==SCRIPT_AI_PRIORITY_HIGHEST && !out.IsValid());ev(Acquire);
        if(who.id==1 && st.retries){--st.retries;return false;}out.id=who.id;return true;
    }
    void EntityForceToLookAtNothing(const CScriptThing& me){need(me.id==1);ev(Look);}
    void EntitySheatheWeapons(const CScriptThing& me,bool show){need(me.id==1&&!show);ev(Sheathe);}
    void StartMovieSequence(const char* text,CScriptGameResourceObjectMovieBase&){need(!*text&&st.movies==1);ev(Movie);}
    void FixMovieSequenceCamera(bool v){need(st.movies==1 && st.pauses==1);ev(v?CamOn:CamOff);}
    void OverrideMusic(int music,bool a,bool b){need(music==MUSIC_SET_ARENA_FIGHT&&!a&&!b&&st.movies==0);st.started=1;ev(Music);}
    void GiveThingBestEnemyTarget(const CScriptThing& me,const CScriptThing& h){need(me.id==1&&h.id==2);ev(Attack);}
    void ClearThingBestEnemyTarget(const CScriptThing& me){need(me.id==1);ev(Clear);}
};
struct CWideScreenMagicPauseEntities {
    explicit CWideScreenMagicPauseEntities(GameMock&){++st.pauses;}
    ~CWideScreenMagicPauseEntities(){--st.pauses;}
};
static void RunCutsceneMacro(const char* name,std::map<CCharString,CScriptGameResourceObjectScriptedThingBase>& cast,int a,int b,bool c,bool resume){
    need(!a&&!b&&!c&&cast.size()==2&&cast["HERO"].id==2&&cast["GUARD"].id==1&&st.pauses==1&&st.movies==1);
    if(!strcmp(name,"CS_PRISON_RACE_INTRO_SHORT")){need(resume);ev(Short);}
    else if(!strcmp(name,"CS_PRISON_RACE_INTRO")){need(resume);ev(Long);}
    else {need(!strcmp(name,"CS_PRISON_RACE_INTRO_END")&&!resume);ev(End);}
}
namespace NScript {
struct CQ_PrisonRaceScript {
    bool RaceStarted;
    struct CPrisonRaceStartingGuard {
        struct Master {int PrisonRaceNumber;} master;
        Master* PMasterData;
        GameMock Game; CScriptThing Me; CQ_PrisonRaceScript& ParentClass;
        CPrisonRaceStartingGuard(CQ_PrisonRaceScript& p,int n):PMasterData(&master),ParentClass(p){master.PrisonRaceNumber=n;}
        bool IsActiveThreadTerminating(){
            ev(Check);++st.checks;return st.cancel?st.cancel==st.checks:(st.started&&st.frame>=12);
        }
        void Main();
    };
};
}

void NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard::Main()
{
    TRetVoid _Fail_Val;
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
    Game.EntityForceToLookAtNothing(Me);
    Game.EntitySheatheWeapons(Me, false);
    {
        CScriptGameResourceObjectScriptedThingBase seh_hero;
        Game.StartScriptingEntity(Game.GetHero(), seh_hero, SCRIPT_AI_PRIORITY_HIGHEST);
        std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> mymap;
        mymap["HERO"] = seh_hero;
        mymap["GUARD"] = seh_me;
        CScriptGameResourceObjectMovieBase speech_movie;
        Game.StartMovieSequence("", speech_movie);
        CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
        Game.FixMovieSequenceCamera(true);
        if (PMasterData->PrisonRaceNumber >= 1) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_INTRO_SHORT", mymap, 0, 0, false, true);
        }
        else {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            RunCutsceneMacro("CS_PRISON_RACE_INTRO", mymap, 0, 0, false, true);
        }
        Game.FixMovieSequenceCamera(false);
        RunCutsceneMacro("CS_PRISON_RACE_INTRO_END", mymap, 0, 0, false, false);
        ParentClass.RaceStarted = true;
    }
    Game.OverrideMusic(MUSIC_SET_ARENA_FIGHT, false, false);
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
            (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            if (seh_me.IsValid())
                seh_me.Release();
            Game.GiveThingBestEnemyTarget(Me, Game.GetHero());
            CTimer attack_timer;
            attack_timer = 20;
            while (attack_timer > 0) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
                    (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                    attack_timer = 20;
                }
            }
            Game.ClearThingBestEnemyTarget(Me);
            if (seh_me.IsValid())
                seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
            float local_range = 0.0f;
            C3DVector local_position = Me.GetHomePos();
            EScriptEntityMoveType local_movetype = ENTITY_MOVE_RUN;
            while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
                seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating())
                        return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating())
                    return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating())
                return _Fail_Val.Return();
        }
    }
}

static void run(const State& initial,int number,int stop){
    st=initial;st.cancel=stop;events.clear(); NScript::CQ_PrisonRaceScript p={false};
    NScript::CQ_PrisonRaceScript::CPrisonRaceStartingGuard script(p,number);script.Main();
    need(!st.movies&&!st.handles&&!st.pauses&&!st.timers);
    if(!stop)need(p.RaceStarted);
}
static int countOp(int q){int n=0;for(size_t i=0;i<events.size();++i)if(events[i]==q)++n;return n;}
int main(){
    int cases=0;
    for(int v=0;v<256;++v){
        State s={0};s.kind=v%4;s.hits=1+((v>>2)&1);s.retries=(v>>3)&1;s.walk=(v>>4)&1;s.wait=(v>>5)&1;s.lag=(v>>6)&1;
        int number=((v>>7)&1)?-1:1;run(s,number,0);++cases;
        need(countOp(Short)==(number>0)&&countOp(Long)==(number<0)&&countOp(End)==1&&countOp(Music)==1);
        bool attack=s.kind==1||s.kind==2;
        need(countOp(Attack)==(attack?1:0)&&countOp(Clear)==(attack?1:0)&&countOp(ResetTimer)==(attack?s.hits:0));
        need(countOp(Move)==(attack?s.walk:0) && events.back()==Check);
        std::vector<int> base=events;int count=0;
        for(size_t i=0;i<base.size();++i) if(base[i]==Check){
            run(s,number,++count);++cases;need(events.size()==i+1);
            for(size_t j=0;j<=i;++j)need(events[j]==base[j]);
        }
    }
    printf("%d cases\n00ddd430_TEST PASS\n",cases);return 0;
}
