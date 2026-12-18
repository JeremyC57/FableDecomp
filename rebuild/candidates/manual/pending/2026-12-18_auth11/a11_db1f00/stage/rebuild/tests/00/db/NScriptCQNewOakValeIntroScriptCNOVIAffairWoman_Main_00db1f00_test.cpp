// Behaviour test of 0x00DB1F00 NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman::Main (Codex pass 32 fixture, read as text).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <vector>

enum EScriptEntityMoveType { ENTITY_MOVE_WALK, ENTITY_MOVE_RUN };
enum { SCRIPT_AI_PRIORITY_HIGHEST=4, GROUP_SELECT_NONE=0, HERO_ABILITY_HEAL_LIFE_SPELL=14 };
namespace NGlobalConsole { bool GDefaultToUsingPhysicsInCutsceneAnimations; }
struct TRetVoid { void Return() {} };
enum Event {Check=1,StepFrame,Pred,Start,Release,Walk,Run,HitLine,BusyLine,Bad,FaceHero,FaceWoman,Kiss,Hug,MoveEnabled,Pushable,Remove,ClearActs,ClearCmds,StartMovie};
static std::vector<int> events;
static void ev(int n) { events.push_back(n); }
static void need(bool condition) { if(!condition) exit(11); }
static bool equal(const char* a,const char* b) { return strcmp(a,b)==0; }
struct State {
    int hit, talk, health, homeMoves, runMoves, retries, lag, task, nearAfter, camera, checks, stop;
    int movies, pauses, handles, predicates, removals;
};
static State st;
struct C3DVector { int id; explicit C3DVector(int n=0):id(n){} };
class CScriptThing {
public:
    int id;
    explicit CScriptThing(int n=1):id(n){}
    C3DVector GetPos() const { return C3DVector(id); }
    C3DVector GetHomePos() const { need(id==1); return C3DVector(6); }
    bool MsgIsHitBy(const char* who) const { need(id==1 && equal(who,"SCRIPT_NAME_HERO")); return st.hit==1; }
    bool MsgIsHitByAnySpecialAbilityFrom(const char* who) const { need(id==1 && equal(who,"SCRIPT_NAME_HERO")); return st.hit==2 || st.hit==3; }
    bool MsgIsHitBySpecialAbilityFrom(int ability,const char* who) const { need(id==1 && equal(who,"SCRIPT_NAME_HERO") && ability==HERO_ABILITY_HEAL_LIFE_SPELL); return st.hit==3; }
    bool MsgIsTalkedToBy(const char* who) const { need(id==1 && equal(who,"SCRIPT_NAME_HERO")); return st.talk!=0; }
};
struct CIsThingConscious {
    int id;
    explicit CIsThingConscious(const CScriptThing& t):id(t.id) { ++st.predicates; }
    ~CIsThingConscious(){--st.predicates;}
};
static bool IsDistanceFromThingToPositionOver(const CScriptThing& t,const C3DVector& pos,float distance) {
    need(t.id==1 && (distance==0.1f || distance==2.0f));
    return pos.id==6?st.homeMoves>0:pos.id==5 && st.runMoves>0;
}
static bool IsDistanceBetweenThingsUnder(const CScriptThing& t,const CScriptThing& w,float d) {
    need(t.id==1 && w.id==3 && d==5.0f);
    if(st.nearAfter) { --st.nearAfter; return false; }
    return true;
}
struct CScriptGameResourceObjectMovieBase {
    CScriptGameResourceObjectMovieBase(){++st.movies;}
    ~CScriptGameResourceObjectMovieBase(){--st.movies;}
};
struct CScriptGameResourceObjectScriptedThingBase {
    bool held;
    CScriptGameResourceObjectScriptedThingBase():held(false){++st.handles;}
    ~CScriptGameResourceObjectScriptedThingBase(){--st.handles;}
    bool IsValid() const{return held;}
    void Release(){need(held);held=false;ev(ReleaseEvent());}
    static int ReleaseEvent(){return ::Release;}
    CScriptThing GetScriptThing() const{need(held);return CScriptThing(1);}
    bool IsPerformingScriptTask(){if(st.task){--st.task;return true;}return false;}
    void MoveToPosition(const C3DVector& p,float r,EScriptEntityMoveType type,bool a,bool b){
        need(held && r==0 && !a && b);
        if(type==ENTITY_MOVE_WALK){need(p.id==6 && st.homeMoves>0);--st.homeMoves;ev(Walk);}
        else{need(p.id==5 && st.runMoves>0);--st.runMoves;ev(Run);}
        st.task=st.lag;
    }
    void Speak(const CScriptThing& hero,const char* text,int method,bool a,bool b,bool c){
        need(held && hero.id==2 && !a && b && !c && method==GROUP_SELECT_NONE && st.movies==1 && st.pauses==1);
        if(equal(text,"TEXT_QST_048_AFFAIRWOMAN_BUSY"))ev(BusyLine);
        else{need(equal(text,"TEXT_QST_048_AFFAIRWOMAN_ON_HIT"));ev(HitLine);}
        st.task=st.lag;
    }
    void ClearAllActions(){need(held);ev(ClearActs);}
    void ClearCommands(){need(held);ev(ClearCmds);}
    void PlayAnimation(const char* name,bool a,bool b,bool c,bool d,bool physics,bool e,bool f){
        need(held && !a && b && !c && d && physics==NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations && !e && !f);
        if(equal(name,"RECEIVE_KISS"))ev(Kiss);else{need(equal(name,"RECEIVE_HUG"));ev(Hug);}
    }
};
struct GameMock {
    void NewScriptFrame(){ev(StepFrame);}
    bool StartScriptingEntity(const CScriptThing& me,CScriptGameResourceObjectScriptedThingBase& handle,int priority){
        need(me.id==1 && priority==SCRIPT_AI_PRIORITY_HIGHEST && !handle.held);ev(Start);
        if(st.retries){--st.retries;return false;}handle.held=true;return true;
    }
    CScriptThing GetThingWithScriptName(const char* name){
        if(equal(name,"NOVI_AffairWife"))return CScriptThing(3);
        if(equal(name,"NOVI_AffairMan"))return CScriptThing(4);
        need(equal(name,"AffairWomanRunOffPoint"));return CScriptThing(5);
    }
    void StartMovieSequence(const char* name,CScriptGameResourceObjectMovieBase&){need(!*name && st.movies==1);ev(StartMovie);}
    float GetHealth(const CScriptThing& t){need(t.id==1);return static_cast<float>(st.health);}
    CScriptThing GetHero(){return CScriptThing(2);}
    void EntitySetFacingAngleTowardsThing(const CScriptThing& man,const CScriptThing& target,bool smooth){
        need(man.id==4 && !smooth && (target.id==1 || target.id==2));ev(target.id==1?FaceWoman:FaceHero);
    }
    void EntitySetAsUseMovementInActions(const CScriptThing& t,bool v){need(t.id==1 && v);ev(MoveEnabled);}
    void SetIsPushableByHero(const CScriptThing& t,bool v){need(t.id==1 && v);ev(Pushable);}
    bool IsCameraPosOnScreen(const C3DVector& p){need(p.id==1);if(st.camera){--st.camera;return true;}return false;}
    void RemoveThing(const CScriptThing& t,bool a,bool b){need(t.id==1 && !a && b);++st.removals;ev(Remove);}
};
struct CWideScreenMagicPauseEntities{
    explicit CWideScreenMagicPauseEntities(GameMock&){need(st.movies==1);++st.pauses;}
    ~CWideScreenMagicPauseEntities(){--st.pauses;}
};
namespace NScript {
struct CQ_NewOakValeIntroScript {
    enum EBadDeeds{BD_VIOLENCE=2};
    bool TalkingToWoman,ReceiveKiss,ReceiveHug;
    void AddBadDeed(EBadDeeds d){need(d==BD_VIOLENCE && TalkingToWoman);ev(Bad);}
    struct CNOVI_AffairWoman {
        GameMock Game;
        CScriptThing Me;
        CQ_NewOakValeIntroScript& ParentClass;
        explicit CNOVI_AffairWoman(CQ_NewOakValeIntroScript& parent):ParentClass(parent){}
        void SetPredicate(const CIsThingConscious& pred){need(pred.id==1 && st.predicates==1);ev(Pred);}
        bool IsActiveThreadTerminating(){ev(Check);return ++st.checks==st.stop;}
        void Main();
    };
};
}

void NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman::Main()
{
    TRetVoid _Fail_Val;
    SetPredicate(CIsThingConscious(Me));
    Game.NewScriptFrame();
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid()) seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
    CScriptThing AffairWife = Game.GetThingWithScriptName("NOVI_AffairWife");
    CScriptThing AffairMan = Game.GetThingWithScriptName("NOVI_AffairMan");
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (IsDistanceFromThingToPositionOver(Me, Me.GetHomePos(), 0.1f)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            float local_range = 0.0f;
            C3DVector local_position = Me.GetHomePos();
            EScriptEntityMoveType local_movetype = ENTITY_MOVE_WALK;
            while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        }
        if (Me.MsgIsHitBy("SCRIPT_NAME_HERO") ||
            (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO"))) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.TalkingToWoman = true;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_048_AFFAIRWOMAN_ON_HIT", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            ParentClass.AddBadDeed(CQ_NewOakValeIntroScript::BD_VIOLENCE);
            ParentClass.TalkingToWoman = false;
        }
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            ParentClass.TalkingToWoman = true;
            seh_me.ClearAllActions();
            seh_me.ClearCommands();
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            Game.EntitySetFacingAngleTowardsThing(AffairMan, Game.GetHero(), false);
            if (seh_me.IsValid()) seh_me.Release();
            while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_048_AFFAIRWOMAN_BUSY", GROUP_SELECT_NONE, false, true, false);
                while (seh_me.IsPerformingScriptTask()) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            Game.EntitySetFacingAngleTowardsThing(AffairMan, Me, false);
            ParentClass.TalkingToWoman = false;
        }
        if (ParentClass.ReceiveKiss && !seh_me.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.PlayAnimation("RECEIVE_KISS", false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            ParentClass.ReceiveKiss = false;
        }
        if (ParentClass.ReceiveHug && !seh_me.IsPerformingScriptTask()) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            seh_me.PlayAnimation("RECEIVE_HUG", false, true, false, true, NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false);
            ParentClass.ReceiveHug = false;
        }
        if (IsDistanceBetweenThingsUnder(Me, AffairWife, 5.0f)) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            CScriptThing RunOffPos = Game.GetThingWithScriptName("AffairWomanRunOffPoint");
            Game.EntitySetAsUseMovementInActions(Me, true);
            Game.SetIsPushableByHero(Me, true);
            {
                float local_range = 0.0f;
                C3DVector local_position = RunOffPos.GetPos();
                EScriptEntityMoveType local_movetype = ENTITY_MOVE_RUN;
                while (IsDistanceFromThingToPositionOver(seh_me.GetScriptThing(), local_position, local_range + 2.0f)) {
                    Game.NewScriptFrame();
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    seh_me.MoveToPosition(local_position, local_range, local_movetype, false, true);
                    while (seh_me.IsPerformingScriptTask()) {
                        Game.NewScriptFrame();
                        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                    }
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                }
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (seh_me.IsValid()) seh_me.Release();
            while (Game.IsCameraPosOnScreen(Me.GetPos())) {
                Game.NewScriptFrame();
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.RemoveThing(Me, false, true);
            return;
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}


static void run(const State& start,int flags,int stop) {
    st=start;st.stop=stop;events.clear();
    NScript::CQ_NewOakValeIntroScript parent={false,(flags&1)!=0,(flags&2)!=0};
    NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman script(parent);script.Main();
    need(!st.movies && !st.pauses && !st.handles && !st.predicates);
    if(!stop)need(!parent.TalkingToWoman && !parent.ReceiveKiss && !parent.ReceiveHug && st.removals==1);
}
static int countEvent(int id){int n=0;for(size_t i=0;i<events.size();++i)if(events[i]==id)++n;return n;}
int main(){
    int cases=0;
    for(int input=0;input<256;++input) {
        State start={0};
        start.hit=input%4;start.talk=(input>>2)&1;start.health=(input>>3)&1;
        start.homeMoves=(input>>4)&1;start.runMoves=1+((input>>5)&1);start.lag=(input>>6)&1;
        start.nearAfter=(input>>7)&1;start.camera=(input>>2)&1;start.retries=(input>>1)&1;
        int flags=input%4;NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations=(input&1)!=0;
        run(start,flags,0); ++cases;
        int repeats=start.nearAfter+1;
        bool hit=(start.hit==1 || start.hit==2);
        need(countEvent(Bad)==(hit?repeats:0) && countEvent(HitLine)==(hit&&start.health?repeats:0));
        need(countEvent(FaceHero)==start.talk*repeats && countEvent(FaceWoman)==start.talk*repeats);
        need(countEvent(BusyLine)==start.health*start.talk*repeats);
        need(countEvent(Kiss)==((flags&1)!=0) && countEvent(Hug)==((flags&2)!=0));
        need(countEvent(Walk)==start.homeMoves && countEvent(Run)==start.runMoves);
        need(events.front()==Pred && events.back()==Remove && countEvent(MoveEnabled)==1 && countEvent(Pushable)==1);
        const std::vector<int> complete=events;
        int check=0;
        for(size_t i=0;i<complete.size();++i) if(complete[i]==Check) {
            run(start,flags,++check); ++cases;
            need(events.size()==i+1 && !st.removals);
            for(size_t j=0;j<=i;++j) need(events[j]==complete[j]);
        }
    }
    printf("%d cases\n00db1f00_TEST PASS\n",cases);
    return 0;
}
