// Behaviour test of 0x00D9C680 NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::Main (Codex pass 32 fixture, read as text:
//   2,346 cases over the timers, hits, animations, conversation and every cancellation point).
#include <cassert>
#include <cstdio>
#include <cstring>
#include <vector>

struct Settings {
    int intro, outro, hit, talk, distance, health, retries, wait, anim, timer, cancel;
    bool physics;
    Settings() : intro(2), outro(8), hit(0), talk(-1), distance(0), health(1),
        retries(0), wait(1), anim(0), timer(0), cancel(-1), physics(true) {}
};
struct Run {
    Settings cfg;
    int frame, checks, attempts, task, chats, movies, factions, facings, markers, releases;
    int animations, asides, heroAdds, timers, assignments, flagTouches;
    std::vector<int> calls, live;
    Run(const Settings& x) : cfg(x), frame(0), checks(0), attempts(0), task(0), chats(0), movies(0),
        factions(0), facings(0), markers(0), releases(0), animations(0), asides(0), heroAdds(0),
        timers(0), assignments(0), flagTouches(0) {}
    void action(int id) { calls.push_back(id * 100 + frame); }
    void acquire(int id) { live.push_back(id); }
    void drop(int id) { assert(!live.empty() && live.back()==id); live.pop_back(); }
};
static Run* run;
static bool same(const char* a,const char* b) { return std::strcmp(a,b)==0; }
enum { SCRIPT_AI_PRIORITY_HIGHEST=4, HERO_ABILITY_HEAL_LIFE_SPELL=14, GROUP_SELECT_NONE=0 };
namespace NGlobalConsole { bool GDefaultToUsingPhysicsInCutsceneAnimations; }
class TRetVoid {public:void Return() {}};
class CScriptThing {
public:
    int id;
    explicit CScriptThing(int n=1):id(n){}
    bool MsgIsHitBy(const char* n) const {assert(id==1&&same(n,"SCRIPT_NAME_HERO"));return run->cfg.hit==1;}
    bool MsgIsHitByAnySpecialAbilityFrom(const char* n) const {assert(id==1&&same(n,"SCRIPT_NAME_HERO"));return run->cfg.hit>=2;}
    bool MsgIsHitBySpecialAbilityFrom(int a,const char* n) const {assert(a==HERO_ABILITY_HEAL_LIFE_SPELL&&same(n,"SCRIPT_NAME_HERO"));return run->cfg.hit==3;}
    bool MsgIsTalkedToBy(const char* n) const {assert(same(n,"SCRIPT_NAME_HERO"));return run->frame==run->cfg.talk;}
};
class CTimer {
    int serial, until;
public:
    CTimer() : serial(run->timers++), until(run->frame + run->cfg.timer) {assert(serial<2);run->acquire(10+serial);}
    ~CTimer(){run->drop(10+serial);assert(--run->timers==serial);}
    CTimer& operator=(long t){assert((serial==0&&t==15)||(serial==1&&t==2));until=run->frame+t;++run->assignments;return *this;}
    long GetTime()const{return until>run->frame?until-run->frame:0;}
};
static const char* const animationNames[]={
    "ST_OPINION_DISAPPROVAL_POINTING_AWAY_GET_OUT",
    "ST_OPINION_DISAPPROVAL_SHAKE_FIST",
    "ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE"
};
class CScriptGameResourceObjectScriptedThingBase {
    bool active;
public:
    CScriptGameResourceObjectScriptedThingBase():active(false){run->acquire(1);}
    ~CScriptGameResourceObjectScriptedThingBase(){run->drop(1);}
    bool IsValid()const{return active;}
    void start(){assert(!active);active=true;}
    void Release(){assert(active);active=false;++run->releases;run->action(9);}
    CScriptThing GetScriptThing()const{assert(active);return CScriptThing(1);}
    void Speak(const CScriptThing& h,const char* line,int method,bool a,bool b,bool c){
        assert(active&&h.id==2&&same(line,"TEXT_QST_035_FARMER_CHAT")&&method==0&&!a&&b&&!c);
        assert(run->cfg.health>0);++run->chats;run->task=run->cfg.wait;run->action(5);
    }
    bool IsPerformingScriptTask()const{return run->task-- > 0;}
    void PlayAnimation(const char* n,bool a,bool b,bool c,bool d,bool e,bool f,bool g){
        assert(active&&!a&&!b&&!c&&d&&e==run->cfg.physics&&!f&&!g);
        assert(same(n,animationNames[run->cfg.anim]));++run->animations;run->action(6);
    }
};
class CScriptGameResourceObjectMovieBase {
public: CScriptGameResourceObjectMovieBase(){run->acquire(3);} ~CScriptGameResourceObjectMovieBase(){run->drop(3);}
};
struct Parent { bool CS_IntroDone,CS_OutroBegin,WhisperOrFarmerHit;
    Parent():CS_IntroDone(run->cfg.intro<=0),CS_OutroBegin(false),WhisperOrFarmerHit(false){} };
class CGameScriptInterfaceBase {
    Parent& owner; CScriptThing hero;
public:
    explicit CGameScriptInterfaceBase(Parent& p):owner(p),hero(2){}
    void NewScriptFrame(){++run->frame;assert(run->frame<65);owner.CS_IntroDone=run->frame>=run->cfg.intro;owner.CS_OutroBegin=run->frame>=run->cfg.outro;run->action(1);}
    void EntitySetInFaction(const CScriptThing& t,const char* s){
        assert(t.id==1&&same(s,"FACTION_HERO")&&(run->cfg.hit==1||run->cfg.hit==2));++run->factions;run->action(2);
    }
    bool StartScriptingEntity(const CScriptThing& t,CScriptGameResourceObjectScriptedThingBase& h,int pri){
        assert(t.id==1&&pri==4);if(run->attempts++<run->cfg.retries)return false;h.start();return true;
    }
    void MiniMapRemoveMarker(const CScriptThing& t){assert(t.id==1);++run->markers;run->action(3);}
    void StartMovieSequence(const char* name,CScriptGameResourceObjectMovieBase&){assert(!*name);++run->movies;run->action(4);}
    float GetHealth(const CScriptThing& t){assert(t.id==1);return (float)run->cfg.health;}
    const CScriptThing& GetHero(){return hero;}
    void EntitySetFacingAngleTowardsThing(const CScriptThing& a,const CScriptThing& b,bool c){assert(a.id==1&&b.id==2&&!c);++run->facings;run->action(7);}
    long AddNewConversation(const CScriptThing& a,bool b,bool c){assert(a.id==1&&!b&&!c);return 73;}
    void AddPersonToConversation(long n,const CScriptThing& h){assert(n==73&&h.id==2);++run->heroAdds;}
    void AddLineToConversation(long n,const char* s,bool b,const CScriptThing& a,const CScriptThing& h){assert(n==73&&same(s,"TEXT_QST_035_FARMER_ASIDE")&&!b&&a.id==1&&h.id==2);++run->asides;run->action(8);}
};
struct CWideScreenMagicPauseEntities {
    explicit CWideScreenMagicPauseEntities(CGameScriptInterfaceBase&){run->acquire(4);}
    ~CWideScreenMagicPauseEntities(){run->drop(4);}
};
static bool IsDistanceBetweenThingsUnder(const CScriptThing& hero,const CScriptThing& me,float range){
    assert(hero.id==2&&me.id==1&&range==5.5f);return (float)run->cfg.distance < range;
}
static int farmerRand(){return run->cfg.anim;}
#define rand farmerRand
namespace NScript {struct CQ_HobbeToothContestScript {struct COrchardFarmFarmer {
    CScriptThing Me; Parent& ParentClass; CGameScriptInterfaceBase& Game;
    COrchardFarmFarmer(Parent& p,CGameScriptInterfaceBase& g):Me(1),ParentClass(p),Game(g){}
    bool IsActiveThreadTerminating()const{return run->checks++==run->cfg.cancel;}
    void Main();
};};}
#define FARMER_CANCEL if (IsActiveThreadTerminating()) return _Fail_Val.Return()
#define FARMER_HIT (Me.MsgIsHitBy("SCRIPT_NAME_HERO") || \
     (Me.MsgIsHitByAnySpecialAbilityFrom("SCRIPT_NAME_HERO") && \
      !Me.MsgIsHitBySpecialAbilityFrom(HERO_ABILITY_HEAL_LIFE_SPELL, "SCRIPT_NAME_HERO")))
#define FARMER_ANIMATION(name) seh_me.PlayAnimation(name, false, false, false, true, \
                         NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations, false, false)

void NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer::Main()
{
    TRetVoid _Fail_Val;
    while (!ParentClass.CS_IntroDone) {
        Game.NewScriptFrame();
        FARMER_CANCEL;
        if (FARMER_HIT) {
            FARMER_CANCEL;
            ParentClass.WhisperOrFarmerHit = true;
            Game.EntitySetInFaction(Me, "FACTION_HERO");
        }
    }
    FARMER_CANCEL;
    CScriptGameResourceObjectScriptedThingBase seh_me;
    if (seh_me.IsValid())
        seh_me.Release();
    while (!Game.StartScriptingEntity(Me, seh_me, SCRIPT_AI_PRIORITY_HIGHEST)) {
        Game.NewScriptFrame();
        FARMER_CANCEL;
    }
    FARMER_CANCEL;
    Game.MiniMapRemoveMarker(Me);
    CTimer FarmerTimer;
    bool FarmerChat = false;
    while (!ParentClass.CS_OutroBegin) {
        Game.NewScriptFrame();
        FARMER_CANCEL;
        if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
            FARMER_CANCEL;
            FarmerChat = true;
        }
        if (FarmerChat) {
            FARMER_CANCEL;
            FarmerChat = false;
            CScriptGameResourceObjectMovieBase speech_movie;
            Game.StartMovieSequence("", speech_movie);
            CWideScreenMagicPauseEntities PauseMyEntitiesPlease(Game);
            if (Game.GetHealth(seh_me.GetScriptThing()) > 0.0f) {
                seh_me.Speak(Game.GetHero(), "TEXT_QST_035_FARMER_CHAT", GROUP_SELECT_NONE, false, true, false);
                while (!(!seh_me.IsPerformingScriptTask())) {
                    Game.NewScriptFrame();
                    FARMER_CANCEL;
                }
                FARMER_CANCEL;
            }
        }
        if (FARMER_HIT) {
            FARMER_CANCEL;
            Game.EntitySetInFaction(Me, "FACTION_HERO");
        }
        if (FarmerTimer.GetTime() <= 0 && IsDistanceBetweenThingsUnder(Game.GetHero(), Me, 5.5f)) {
            FARMER_CANCEL;
            Game.EntitySetFacingAngleTowardsThing(Me, Game.GetHero(), false);
            CTimer QuickTimer;
            QuickTimer = 2;
            while (!FarmerChat && QuickTimer.GetTime() > 0) {
                Game.NewScriptFrame();
                FARMER_CANCEL;
                if (Me.MsgIsTalkedToBy("SCRIPT_NAME_HERO")) {
                    FARMER_CANCEL;
                    FarmerChat = true;
                }
            }
            FARMER_CANCEL;
            if (!FarmerChat) {
                FARMER_CANCEL;
                switch (rand() % 3) {
                case 0: FARMER_ANIMATION("ST_OPINION_DISAPPROVAL_POINTING_AWAY_GET_OUT"); break;
                case 1: FARMER_ANIMATION("ST_OPINION_DISAPPROVAL_SHAKE_FIST"); break;
                case 2: FARMER_ANIMATION("ST_OPINION_DISAPPROVAL_DISMISSING_HAND_SWIPE"); break;
                }
                FarmerTimer = 15;
                long Conversation = Game.AddNewConversation(Me, false, false);
                Game.AddPersonToConversation(Conversation, Game.GetHero());
                Game.AddLineToConversation(Conversation, "TEXT_QST_035_FARMER_ASIDE", false, Me, Game.GetHero());
            }
        }
    }
    FARMER_CANCEL;
    if (seh_me.IsValid())
        seh_me.Release();
}
static Run exercise(Settings cfg) {
    Run result(cfg);run=&result;NGlobalConsole::GDefaultToUsingPhysicsInCutsceneAnimations=cfg.physics;
    Parent parent; CGameScriptInterfaceBase game(parent);
    NScript::CQ_HobbeToothContestScript::COrchardFarmFarmer farmer(parent,game);
    farmer.Main();
    result.flagTouches=parent.WhisperOrFarmerHit ? 1 : 0;
    assert(result.live.empty()&&result.timers==0&&result.heroAdds==result.asides&&result.asides==result.animations);
    run=0;return result;
}
int main() {
    int cases=0;
    for(int kind=0;kind<4;++kind)for(int delay=0;delay<3;++delay)for(int mode=0;mode<8;++mode){
        Settings cfg;cfg.intro=2;cfg.outro=12;cfg.hit=kind;cfg.retries=delay;
        cfg.distance=mode<4?4:7;cfg.talk=mode%4==0?-1:mode%4==1?3+delay:mode%4==2?4+delay:5+delay;
        cfg.health=mode%3==0?0:1;cfg.anim=(mode+delay)%3;cfg.physics=delay%2==0;
        cfg.timer=mode==7?20:0;cfg.wait=mode%3;
        Run full=exercise(cfg);++cases;
        assert(full.markers==1&&full.releases==1&&full.attempts==delay+1);
        assert(full.flagTouches==(kind==1||kind==2));assert((full.factions>0)==(kind==1||kind==2));
        if(cfg.distance>=6)assert(full.facings==0&&full.asides==0);
        if(cfg.talk<0)assert(full.movies==0&&full.chats==0);
        if(!cfg.health)assert(full.chats==0);
        if(cfg.distance<6&&cfg.talk<0)assert(full.asides==1&&full.facings==1);
        for(int stop=0;stop<full.checks;++stop){
            cfg.cancel=stop;Run ended=exercise(cfg);++cases;
            assert(ended.checks==stop+1&&ended.calls.size()<=full.calls.size());
            for(unsigned i=0;i<ended.calls.size();++i)assert(ended.calls[i]==full.calls[i]);
        }
    }
    std::printf("%d cases\n00d9c680_TEST PASS\n",cases);
    return 0;
}
