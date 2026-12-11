#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>

static std::vector<int> trace;
static int live;
enum { SCRIPT_AI_PRIORITY_HIGHEST = 4 };
struct TRetVoid { void Return() {} };
class CScriptThing { public: int id; explicit CScriptThing(int i = -1) : id(i) {} };
class CScriptGameResourceObjectScriptedThingBase { public:
    int id;
    CScriptGameResourceObjectScriptedThingBase() : id(-1) { ++live; }
    CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& v) : id(v.id) { ++live; }
    ~CScriptGameResourceObjectScriptedThingBase() { --live; }
    bool IsValid() const { trace.push_back(6); return id >= 0; }
    void Release() { if (id < 0) std::exit(10); trace.push_back(700+id); id = -1; }
};
struct MockGame {
    int frame, schedule, count, failures;
    MockGame(int mask, int n, int f) : frame(0),schedule(mask),count(n),failures(f) {}
    void NewScriptFrame() { trace.push_back(1); ++frame; }
    bool IsRegionLoaded(const char* name) {
        if (std::strcmp(name, "WitchwoodCavern")) std::exit(11);
        trace.push_back(2); return ((schedule >> (frame % 6)) & 1) != 0;
    }
    int GetHero() { trace.push_back(3); return 37; }
    void GetFollowingEntityList(int hero, std::vector<CScriptThing>& out) {
        if (hero != 37) std::exit(12); trace.push_back(4); out.clear();
        for (int i=0; i<count; ++i) out.push_back(CScriptThing(i));
    }
    bool StartScriptingEntity(const CScriptThing& thing,CScriptGameResourceObjectScriptedThingBase& handle,int priority) {
        if (priority != 4 || handle.id != -1) std::exit(13);
        trace.push_back(800+thing.id); if (failures) { --failures; return false; }
        handle.id=thing.id; return true;
    }
    void prop(int slot,const CScriptThing& thing,bool value) { trace.push_back(1000+slot*10+thing.id*2+value); }
    void EntitySetAlpha(const CScriptThing& t,float alpha,bool instant) {
        if (!instant || (alpha!=0.0f && alpha!=1.0f)) std::exit(14); prop(0,t,alpha==1.0f);
    }
    void SetIsThingForcePushable(const CScriptThing& t,bool value) { prop(1,t,value); }
    void EntitySetAsRespondToHit(const CScriptThing& t,bool value) { prop(2,t,value); }
    void EntitySetAsDamageable(const CScriptThing& t,bool value) { prop(3,t,value); }
    void EntitySetTargetable(const CScriptThing& t,bool value) { prop(4,t,value); }
    void EntitySetAsDisplayingEmoteIcon(const CScriptThing& t,bool value) { prop(5,t,value); }
    void EntitySetAsHiddenOnMiniMap(const CScriptThing& t,bool value) { prop(6,t,value); }
};
namespace NScript {
class CQ_RansomVictimScript { public:
    MockGame& Game;
    bool RescuedVictim;
    int checks, stop;
    CQ_RansomVictimScript(MockGame& g, bool rescued, int s) : Game(g),RescuedVictim(rescued),checks(0),stop(s) {}
    bool IsActiveThreadTerminating() { trace.push_back(5); return ++checks==stop; }
    void DisappearFollowers();
};
}

void NScript::CQ_RansomVictimScript::DisappearFollowers()
{
    TRetVoid _Fail_Val;
    std::vector<CScriptThing> Followers;
    std::vector<CScriptGameResourceObjectScriptedThingBase> FollowerHandles;
    if (false) {} else for (;; Game.NewScriptFrame()) {
        if (IsActiveThreadTerminating()) return _Fail_Val.Return();
        if (Game.IsRegionLoaded("WitchwoodCavern") && !RescuedVictim) {
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            Game.GetFollowingEntityList(Game.GetHero(), Followers);
            long num_followers = Followers.size();
            FollowerHandles.resize(num_followers);
            if (false) {} else for (long i = 0; i < num_followers; i++) {
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
                if (FollowerHandles[i].IsValid()) FollowerHandles[i].Release();
                while (!Game.StartScriptingEntity(Followers[i], FollowerHandles[i], SCRIPT_AI_PRIORITY_HIGHEST)) {
                    Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                Game.EntitySetAlpha(Followers[i], 0.0f, true);
                Game.SetIsThingForcePushable(Followers[i], false);
                Game.EntitySetAsRespondToHit(Followers[i], false);
                Game.EntitySetAsDamageable(Followers[i], false);
                Game.EntitySetTargetable(Followers[i], false);
                Game.EntitySetAsDisplayingEmoteIcon(Followers[i], false);
                Game.EntitySetAsHiddenOnMiniMap(Followers[i], true);
            }
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
            while (!(!Game.IsRegionLoaded("WitchwoodCavern"))) {
                Game.NewScriptFrame();
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            if (false) {} else for (long i = 0; i < num_followers; i++) {
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
                if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
                if (FollowerHandles[i].IsValid()) FollowerHandles[i].Release();
                Game.EntitySetAlpha(Followers[i], 1.0f, true);
                Game.SetIsThingForcePushable(Followers[i], true);
                Game.EntitySetAsRespondToHit(Followers[i], true);
                Game.EntitySetAsDamageable(Followers[i], true);
                Game.EntitySetTargetable(Followers[i], true);
                Game.EntitySetAsDisplayingEmoteIcon(Followers[i], true);
                Game.EntitySetAsHiddenOnMiniMap(Followers[i], false);
            }
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            if (IsActiveThreadTerminating()) return _Fail_Val.Return();
#ifdef _MSC_VER
#pragma inline_depth()
#endif
        }
    }
    if (IsActiveThreadTerminating()) return _Fail_Val.Return();
}

enum Step {Outer,Begin,HideIndex,Start,Hide,HiddenWait,RegionCheck,RestoreIndex,End};
static std::vector<int> model(int mask, int n, int failures, bool rescued, int stop) {
    std::vector<int> wanted;
    int frame=0, i=0, checks=0;
    Step step=Outer;
    while (true) {
        if (step!=Start && step!=RegionCheck) {
            wanted.push_back(5); if (++checks==stop) return wanted;
        }
        switch(step) {
        case Outer:
            wanted.push_back(2);
            if (((mask>>(frame%6))&1) && !rescued) step=Begin;
            else { wanted.push_back(1); ++frame; }
            break;
        case Begin:
            wanted.push_back(3); wanted.push_back(4); i=0;
            step=n?HideIndex:HiddenWait; break;
        case HideIndex:
            wanted.push_back(6); step=Start; break;
        case Start:
            wanted.push_back(800+i);
            if (failures) {
                --failures; wanted.push_back(1); ++frame;
                wanted.push_back(5); if (++checks==stop) return wanted;
            } else step=Hide;
            break;
        case Hide:
            for(int j=0;j<7;++j) wanted.push_back(1000+j*10+i*2+(j==6));
            step=(++i<n)?HideIndex:HiddenWait; break;
        case HiddenWait:
            step=RegionCheck; break;
        case RegionCheck:
            wanted.push_back(2);
            if ((mask>>(frame%6))&1) {
                wanted.push_back(1); ++frame;
                wanted.push_back(5); if (++checks==stop) return wanted;
            } else {
                wanted.push_back(5); if (++checks==stop) return wanted;
                i=0; step=n?RestoreIndex:End;
            }
            break;
        case RestoreIndex:
            wanted.push_back(6); wanted.push_back(700+i);
            for(int j=0;j<7;++j) wanted.push_back(1000+j*10+i*2+(j!=6));
            step=(++i<n)?RestoreIndex:End; break;
        case End:
            wanted.push_back(1); ++frame; step=Outer; break;
        }
    }
}
int main() {
    const int masks[]={0,1,3,7,21,24,32,63};
    int cases=0;
    for(int m=0;m<8;++m) for(int n=0;n<4;++n) for(int fails=0;fails<3;++fails)
    for(int rescued=0;rescued<2;++rescued) for(int stop=1;stop<=30;++stop) {
        const std::vector<int> expected=model(masks[m],n,fails,rescued!=0,stop);
        trace.clear();
        MockGame game(masks[m],n,fails);
        NScript::CQ_RansomVictimScript script(game,rescued!=0,stop);
        script.DisappearFollowers();
        if (live || trace!=expected) {
            std::printf("failed mask %d n %d retries %d rescued %d stop %d\n",masks[m],n,fails,rescued,stop);
            return 1;
        }
        ++cases;
    }
    if (cases!=5760) return 2;
    std::puts("00de4710_TEST PASS");
    return 0;
}