// 008de7a0 behavior test. The production FrameUpdate and IsTimeToQuit follow verbatim.
// Recorded calls check action choice, countdowns, trap ownership and effect placement.
#include <algorithm>
#include <vector>
#include <iterator>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int scenario;
static void check(bool result,int line) {
    if (!result) { printf("case %d failed at line %d\n",scenario,line); exit(1); }
}
#define CHECK(X) check((X),__LINE__)
struct C3DVector {
    float X,Y,Z;
    C3DVector():X(-999),Y(-999),Z(-999) {}
    C3DVector(float x,float y,float z):X(x),Y(y),Z(z) {}
    bool operator==(const C3DVector& o)const { return X==o.X && Y==o.Y && Z==o.Z; }
};
struct CSnowTrollDef {
    float SecondsForIcicleAssault,SecondsLeadIntoIcicles,SecondsBetweenIcicles,SecondsBetweenWarningFXAndTrigger,SecondsForTrapToRemain,DistanceExclusionAroundIcicles;
    long IcicleAssaultWarningFXIndex,IcicleAssaultTrapIndex;
};
static std::vector<int> events;
enum Event {Base=1,Loop,Exit,ChooseRandom,ChooseBest,Warning,Spawn,Orient,Immune,Trigger,KillFx,Open,SetType,Reset};
static void record(int e) { events.push_back(e); }
static int count(int e) { return (int)std::count(events.begin(),events.end(),e); }
enum ETrapType { TRAP_TYPE_TRIGGER_AND_DIE=4 };
class CThing;
static CThing* desiredOwner;
struct CTCTrapBase {
    bool open;
    bool IsOpen() const {record(Open);return open;}
    void SetThingAsImmune(CThing& owner) {CHECK(&owner==desiredOwner);record(Immune);}
    void ManualTrigger(){record(Trigger);}
    void ManualReset(){record(Reset);}
    void SetTrapType(ETrapType type){CHECK(type==4);record(SetType);}
};
class CThing {
public:
    CThing():alive(true),flags(0),player(0),trap(0){}
    bool alive;unsigned long flags;long player;CTCTrapBase* trap;
    unsigned long GetTypeFlags()const{return flags;}
    unsigned long GetPlayerNumber()const{return (unsigned long)player;}
    bool GetTC(CTCTrapBase** out){if(!trap)return false;*out=trap;return true;}
    void Kill(bool immediate){CHECK(immediate && alive);alive=false;record(KillFx);}
};
template<class T> struct CIntelligentPointer {
    T* p;
    CIntelligentPointer(T* v=0):p(v){}
    T& operator*()const{CHECK(p);return *p;}
    T* operator->()const{CHECK(p);return p;}
};
template<class T> bool IS_THING_ALIVE(const CIntelligentPointer<T>& p){return p.p && p.p->alive;}
template<class T> bool IS_THING_ALIVE(T* p){return p && p->alive;}
struct CThingCreatureBase;
struct CCreatureAction_IceTrollIcicleAssaultLoop {CCreatureAction_IceTrollIcicleAssaultLoop(CThingCreatureBase& owner){CHECK((void*)&owner==(void*)desiredOwner);}};
struct CCreatureAction_IceTrollIcicleAssaultOutOf {CCreatureAction_IceTrollIcicleAssaultOutOf(CThingCreatureBase& owner){CHECK((void*)&owner==(void*)desiredOwner);}};
struct CThingCreatureBase: CThing {
    void SetCurrentAction(const CCreatureAction_IceTrollIcicleAssaultLoop&){record(Loop);}
    void SetCurrentAction(const CCreatureAction_IceTrollIcicleAssaultOutOf&){record(Exit);}
};
template<class B,class D> D* GFDebugDynamicCast(B* p,D*){return static_cast<D*>(p);}
template<class T,class L> void GFLimitLower(T& a,const L& b){if(a<b)a=b;}
struct CMainGameComponent {static long fps;static long GetConstantFPS(){return fps;}};
long CMainGameComponent::fps;
struct CWorld {unsigned long seed;unsigned long* GetWorldSeed(){return &seed;}};
struct CModeBase {
    CThingCreatureBase parent;CWorld world;
    void FrameUpdate(){record(Base);}
    CThing& GetParentThing(){return parent;}
    CWorld& GetWorld(){return world;}
};
static CWorld* desiredWorld;
static unsigned long randomRange;
static unsigned long GFRandom(unsigned long range,unsigned long* seed) {
    CHECK(seed==&desiredWorld->seed && range!=0);randomRange=range;record(ChooseRandom);return range-1;
}
static const CThing* targetObject;
static float expectedPrediction,expectedLimit;
static bool bestAvailable;
struct CGetBestIciclePointForTarget {
    float best; C3DVector pos;
    CGetBestIciclePointForTarget(const CThing& t,float frames):best(-1){CHECK(&t==targetObject && frames==expectedPrediction);}
    void operator()(const C3DVector& v){if(v.X>best){best=v.X;pos=v;}}
    bool GetBestPosition(C3DVector& out)const {record(ChooseBest);if(!bestAvailable)return false;out=pos;return true;}
};
static CThing* warningObject;
static C3DVector warningPos,spawnPos;
static bool readWarningPos;
struct CTCDParticleEmitter {
    static CThing* Create(long id,const C3DVector& p,bool attached){CHECK(id==17 && !attached);if(readWarningPos)warningPos=p;record(Warning);return warningObject;}
};
static CThing* nextTrap;
class CThingObject {
public:
    static CThing* Create(long id,const C3DVector& p,long player,const void* basis,unsigned long flags,const char* name) {
        CHECK(id==29 && player==desiredOwner->player && !basis && flags==0 && !strcmp(name,""));
        spawnPos=p;record(Spawn);return nextTrap;
    }
};
namespace NExplosiveTrailHelpers {
void RandomiseThingOrientationAroundDirection(CThing& t,const C3DVector& direction) {
    CHECK(&t==nextTrap && direction==C3DVector(1,0,0));record(Orient);
}
}
namespace NCreatureMode {
class CModeIceTrollGroundSmashIcicleAssault:public CModeBase {
public:
    class CIcicleData {
    public:
        CIntelligentPointer<CThing> PEffect,PTrap;long EffectTimer,TrapTimer;C3DVector Position;
        CIcicleData():EffectTimer(0),TrapTimer(-1) {}
    };
    CIntelligentPointer<CThing> PTarget;long Timer;CSnowTrollDef* PDef;
    std::vector<CIcicleData> Icicles;std::vector<C3DVector> ViablePoints;
    bool IsTimeToQuit()const;void FrameUpdate();
};
}
typedef NCreatureMode::CModeIceTrollGroundSmashIcicleAssault IceMode;
class CIsUsableIciclePoint {
public:
    CIsUsableIciclePoint(const std::vector<IceMode::CIcicleData>& icicles,float limit):records(&icicles){CHECK(limit==expectedLimit);}
    bool operator()(const C3DVector& p)const{CHECK(records);return p.X>=0;}
private:
    const std::vector<IceMode::CIcicleData>* records;
};


namespace NCreatureMode {
inline bool CModeIceTrollGroundSmashIcicleAssault::IsTimeToQuit() const
{
    return Timer > CMainGameComponent::GetConstantFPS() * PDef->SecondsForIcicleAssault && Icicles.empty();
}

void CModeIceTrollGroundSmashIcicleAssault::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (!IsTimeToQuit()) {
        if (GetParentThing().GetTypeFlags() & 8) {
            CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
            creature.SetCurrentAction(CCreatureAction_IceTrollIcicleAssaultLoop(creature));
        }
    }
    long lead_in_frames = (long)(CMainGameComponent::GetConstantFPS() * PDef->SecondsLeadIntoIcicles);
    if (Timer < lead_in_frames) {
        ++Timer;
        return;
    }
    if (Timer > CMainGameComponent::GetConstantFPS() * PDef->SecondsForIcicleAssault) {
        if (Icicles.empty()) {
            if (GetParentThing().GetTypeFlags() & 8) {
                CThingCreatureBase& creature = *GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
                creature.SetCurrentAction(CCreatureAction_IceTrollIcicleAssaultOutOf(creature));
            }
            return;
        }
    } else if (!ViablePoints.empty()) {
        long mod_timer = Timer - lead_in_frames;
        GFLimitLower(mod_timer, 0);
        long create_period = (long)(CMainGameComponent::GetConstantFPS() * PDef->SecondsBetweenIcicles);
        if (mod_timer % create_period == 0) {
            float seconds_warning = PDef->SecondsBetweenWarningFXAndTrigger;
            std::vector<C3DVector>::iterator it_end = std::partition(ViablePoints.begin(), ViablePoints.end(),
                CIsUsableIciclePoint(Icicles, PDef->DistanceExclusionAroundIcicles));
            if (it_end != ViablePoints.begin()) {
                C3DVector create_pos;
                if (!IS_THING_ALIVE(PTarget)) {
                    long max_index = std::distance(ViablePoints.begin(), it_end);
                    create_pos = ViablePoints[GFRandom(max_index, GetWorld().GetWorldSeed())];
                } else {
                    float prediction_seconds = seconds_warning;
                    long predict_frames = (long)(CMainGameComponent::GetConstantFPS() * prediction_seconds);
                    C3DVector best_pos;
                    if (std::for_each(ViablePoints.begin(), it_end,
                            CGetBestIciclePointForTarget(*PTarget, (float)predict_frames)).GetBestPosition(best_pos))
                        create_pos = best_pos;
                }
                CThing* pfx = CTCDParticleEmitter::Create(PDef->IcicleAssaultWarningFXIndex, create_pos, false);
                if (IS_THING_ALIVE(pfx)) {
                    CIcicleData dat;
                    dat.PEffect = pfx;
                    dat.EffectTimer = (long)(CMainGameComponent::GetConstantFPS() * seconds_warning);
                    dat.Position = create_pos;
                    Icicles.push_back(dat);
                }
            }
        }
    }
    for (std::vector<CIcicleData>::iterator it = Icicles.begin(); it != Icicles.end();) {
        CIcicleData& dat = *it;
        long effect_timer = dat.EffectTimer--;
        if (effect_timer > 0) {
            ++it;
        } else if (effect_timer == 0) {
            CThing* ptrap = CThingObject::Create(PDef->IcicleAssaultTrapIndex, dat.Position, GetParentThing().GetPlayerNumber(), 0, 0, "");
            if (IS_THING_ALIVE(ptrap)) {
                NExplosiveTrailHelpers::RandomiseThingOrientationAroundDirection(*ptrap, C3DVector(1.0f, 0.0f, 0.0f));
                CTCTrapBase* ptc_trap;
                if (ptrap->GetTC(&ptc_trap)) {
                    ptc_trap->SetThingAsImmune(GetParentThing());
                    ptc_trap->ManualTrigger();
                }
                dat.PTrap = ptrap;
                dat.TrapTimer = (long)(CMainGameComponent::GetConstantFPS() * PDef->SecondsForTrapToRemain);
            }
            if (IS_THING_ALIVE(dat.PEffect))
                dat.PEffect->Kill(true);
            ++it;
        } else {
            CTCTrapBase* ptc_trap;
            dat.PTrap->GetTC(&ptc_trap);
            if (dat.TrapTimer > 0) {
                if (ptc_trap->IsOpen())
                    --dat.TrapTimer;
                ++it;
            } else if (dat.TrapTimer == 0) {
                ptc_trap->SetTrapType(TRAP_TYPE_TRIGGER_AND_DIE);
                ptc_trap->ManualReset();
                it = Icicles.erase(it);
            }
        }
    }
    ++Timer;
}
}
struct Setup {
    IceMode mode;CSnowTrollDef def;CThing target,effect,trapThing,oldEffect;CTCTrapBase tc;
    Setup(long fps,long timer,bool creature) {
        events.clear();randomRange=0;desiredOwner=&mode.parent;desiredWorld=&mode.world;
        mode.world.seed=13;mode.Timer=timer;mode.parent.flags=creature?8:4;mode.parent.player=-1;
        CMainGameComponent::fps=fps;mode.PDef=&def;
        def.SecondsLeadIntoIcicles=1.0f;def.SecondsForIcicleAssault=3.0f;
        def.SecondsBetweenIcicles=1.0f;def.SecondsBetweenWarningFXAndTrigger=1.5f;
        def.SecondsForTrapToRemain=2.25f;def.DistanceExclusionAroundIcicles=4.0f;
        def.IcicleAssaultWarningFXIndex=17;def.IcicleAssaultTrapIndex=29;
        targetObject=&target;warningObject=&effect;nextTrap=&trapThing;tc.open=true;trapThing.trap=&tc;
        expectedPrediction=(float)(long)(fps*1.5f);expectedLimit=4.0f;bestAvailable=true;readWarningPos=true;
        warningPos=spawnPos=C3DVector(-321,-321,-321);
    }
};
static void scheduling(long fps,long timer,bool creature,int points,int target,int fx,bool best) {
    ++scenario;Setup s(fps,timer,creature);IceMode& m=s.mode;
    s.target.alive=target==2;m.PTarget=target?&s.target:0;bestAvailable=best;readWarningPos=target!=2 || best;
    if(points>0)m.ViablePoints.push_back(C3DVector(-1,2,3));
    if(points>1)m.ViablePoints.push_back(C3DVector(4,5,6));
    if(points>2)m.ViablePoints.push_back(C3DVector(7,8,9));
    warningObject=fx?&s.effect:0;s.effect.alive=fx==2;
    m.FrameUpdate();
    bool quit=timer>3*fps; bool generate=timer>=fps && !quit && (timer-fps)%fps==0 && points>=2;
    CHECK(!events.empty() && events.front()==Base && count(Base)==1);
    CHECK(count(Loop)==(creature && !quit));CHECK(count(Exit)==(creature && quit));
    CHECK(m.Timer==timer+(quit?0:1));CHECK(count(Warning)==(int)generate);
    CHECK(count(ChooseRandom)==(generate && target!=2));CHECK(count(ChooseBest)==(generate && target==2));
    if(generate && target!=2)CHECK(randomRange==(unsigned long)(points-1));
    CHECK(m.Icicles.size()==(generate && fx==2?1u:0u));
    if(generate && readWarningPos) {
        C3DVector expected=points==2?C3DVector(4,5,6):C3DVector(7,8,9);
        if(target!=2) {
            for(int i=0;i<points-1;++i)CHECK(m.ViablePoints[i].X>=0);
            CHECK(m.ViablePoints[points-1].X<0);expected=m.ViablePoints[points-2];
        }
        CHECK(warningPos==expected);
    }
    if(!m.Icicles.empty()) {
        CHECK(m.Icicles[0].PEffect.p==&s.effect && m.Icicles[0].PTrap.p==0);
        CHECK(m.Icicles[0].EffectTimer==(long)expectedPrediction-1 && m.Icicles[0].TrapTimer==-1);
        if(readWarningPos)CHECK(m.Icicles[0].Position==warningPos);
    }
    CHECK(count(Spawn)==0 && count(Reset)==0);
}
static void ages(long timer,int stage,int life,int component,int effectLife,bool open) {
    ++scenario;Setup s(4,timer,true);IceMode& m=s.mode;IceMode::CIcicleData data;
    data.Position=C3DVector(3,6,9);data.EffectTimer=stage;data.TrapTimer=stage<0?(life==0?0:2):-1;
    data.PEffect=effectLife?&s.oldEffect:0;s.oldEffect.alive=effectLife==2;
    data.PTrap=stage<0?&s.trapThing:0;s.tc.open=open;
    if(stage==0){nextTrap=life?&s.trapThing:0;s.trapThing.alive=life==2;s.trapThing.trap=component?&s.tc:0;}
    m.Icicles.push_back(data);m.FrameUpdate();
    CHECK(count(Base)==1 && count(Loop)==1 && count(Exit)==0 && m.Timer==timer+1);
    bool aged=timer>=4,spawn=aged && stage==0,live=spawn && life==2,reset=aged && stage<0 && data.TrapTimer==0;
    CHECK(count(Spawn)==(int)spawn && count(Orient)==(int)live);
    CHECK(count(Immune)==(live && component) && count(Trigger)==(live && component));
    CHECK(count(KillFx)==(spawn && effectLife==2));CHECK(s.oldEffect.alive==(effectLife==2 && !spawn));
    CHECK(count(Reset)==(int)reset && count(SetType)==(int)reset);
    CHECK(count(Open)==(aged && stage<0 && data.TrapTimer>0));CHECK(m.Icicles.size()==(reset?0u:1u));
    if(spawn)CHECK(spawnPos==data.Position);
    if(live && component) {
        CHECK(std::find(events.begin(),events.end(),Orient)<std::find(events.begin(),events.end(),Immune));
        CHECK(std::find(events.begin(),events.end(),Immune)<std::find(events.begin(),events.end(),Trigger));
    }
    if(reset){CHECK(events[events.size()-2]==SetType && events.back()==Reset);}
    else {
        const IceMode::CIcicleData& z=m.Icicles[0];CHECK(z.Position==data.Position && z.EffectTimer==stage-(aged?1:0));
        CHECK(z.PTrap.p==(live?nextTrap:data.PTrap.p));CHECK(z.TrapTimer==(live?9:data.TrapTimer-(aged && stage<0 && data.TrapTimer>0 && open?1:0)));
    }
}
static void consecutive() {
    ++scenario;Setup s(4,13,true);IceMode& m=s.mode;
    for(int i=0;i<4;++i) {
        IceMode::CIcicleData d;d.EffectTimer=i==3?2:-1;d.TrapTimer=i==2?2:0;d.PTrap=&s.trapThing;d.Position=C3DVector((float)i,0,0);m.Icicles.push_back(d);
    }
    m.FrameUpdate();CHECK(count(Reset)==2 && count(Open)==1 && m.Icicles.size()==2);
    CHECK(m.Icicles[0].Position.X==2 && m.Icicles[0].TrapTimer==1);
    CHECK(m.Icicles[1].Position.X==3 && m.Icicles[1].EffectTimer==1);
}
int main() {
    for(int fps=2;fps<=4;fps+=2)for(int timer=0;timer<=3*fps+1;++timer)
        for(int creature=0;creature<2;++creature)for(int points=0;points<4;++points)
        for(int target=0;target<3;++target)for(int fx=0;fx<3;++fx)for(int best=0;best<2;++best)
            scheduling(fps,timer,creature!=0,points,target,fx,best!=0);
    const int timers[]={3,4,12,13},stages[]={-2,-1,0,1,3};
    for(int i=0;i<4;++i)for(int j=0;j<5;++j)for(int life=0;life<3;++life)
        for(int component=0;component<2;++component)for(int effect=0;effect<3;++effect)for(int open=0;open<2;++open)
            ages(timers[i],stages[j],life,component,effect,open!=0);
    consecutive();CHECK(scenario==3889);
    puts("008de7a0_TEST PASS");return 0;
}
