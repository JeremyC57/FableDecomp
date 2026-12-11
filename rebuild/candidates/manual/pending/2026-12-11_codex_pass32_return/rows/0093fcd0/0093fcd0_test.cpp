#ifndef FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#include <vector>

enum ETCInterfaceType { TCI_PERCEIVE_THING, TCI_NAVIGATION };
enum EAIActionReturn { AI_ACTION_NULL, AI_ACTION_TERMINATE_PROCESS, AI_ACTION_FINISHED, AI_ACTION_FAILED, AI_ACTION_IN_PROGRESS };
enum EAIActionRepeat { ACTION_REPEAT_UNTIL_FINISHED=1, ACTION_REPEAT_CALLBACK=2 };
enum EMovementType { AI_MOVEMENT_RUNNING=5 };

class C3DVector {
public:
    float X, Y, Z;
    C3DVector(float x=0, float y=0, float z=0) : X(x), Y(y), Z(z) { }
    C3DVector operator+(const C3DVector& b) const { return C3DVector(X+b.X,Y+b.Y,Z+b.Z); }
    C3DVector operator-(const C3DVector& b) const { return C3DVector(X-b.X,Y-b.Y,Z-b.Z); }
    void RotateXY(float) { }
};

class CThing;
class CTCPerceiveThing {
public:
    const CThing* target; bool heard, seen, smelt;
    CTCPerceiveThing() : target(0), heard(false), seen(false), smelt(false) { }
    const CThing* GetPerceivedThing() const { return target; }
    bool IsThingHeard() const { return heard; }
    bool IsThingPerceived() const { return seen || smelt; }
    bool IsThingLineOfSight() const { return seen; }
    bool IsThingSmelt() const { return smelt; }
};

class CTCCreatureNavigation {
public:
    mutable unsigned searches;
    CTCCreatureNavigation() : searches(0) { }
    bool GetNearbyWanderPosition(const C3DVector& from, float range, C3DVector& to, bool blocked) const
    {
        assert(from.X==10 && range==4 && !blocked);
        ++searches;
        to = C3DVector(25,0,0);
        return true;
    }
};

class CThing {
public:
    bool dead, weapon;
    CTCPerceiveThing perception;
    CTCCreatureNavigation navigation;
    CThing() : dead(false), weapon(true) { }
    bool PeekTC(const CTCPerceiveThing** ptr) const { *ptr=&perception; return true; }
    bool GetTC(CTCCreatureNavigation** ptr) { *ptr=&navigation; return true; }
};
bool IS_THING_ALIVE(const CThing* thing) { return thing && !thing->dead; }

class CVillageTaskSecuritySweep {
public:
    C3DVector GetPositionToGoTo() { return C3DVector(10,0,0); }
    C3DVector GetPositionToLookTowards() { return C3DVector(10,5,0); }
    float GetRadiusAroundThePositionToStay() { return 4; }
    float GetAngleToLookTowards() { return 2; }
};

template<class T> class CIntelligentPointer {
public:
    T* data;
    CIntelligentPointer(T* ptr=0) : data(ptr) { }
    T* Get() const { return data; }
    T* operator->() const { return data; }
    T& operator*() const { return *data; }
    bool operator==(int value) const { assert(value==0); return data==0; }
};

class CTCVillage {
public:
    unsigned calls; bool accepted;
    CTCVillage() : calls(0), accepted(true) { }
    bool SetSecuritySweepTaskAsAcceptedByThing(CVillageTaskSecuritySweep&, const CThing&)
    { ++calls; return accepted; }
};

class CTCVillageMember {
public:
    CTCVillage village;
    CTCVillage* GetPVillage() { return &village; }
};

class CTCCarrying {
public:
    static bool IsThingCarryingWeapon(const CThing& thing) { return thing.weapon; }
};

class CCreatureAction_UnsheatheWeapons {
public:
    explicit CCreatureAction_UnsheatheWeapons(CThing& thing) { assert(!thing.weapon); }
};

class CMainGameComponent {
public:
    static long GetConstantFPS() { return 30; }
};

class CWorld {
public:
    static unsigned long GetFrame() { return 100; }
};

unsigned long GFRandom(unsigned long range, unsigned long* seed) { return (*seed)++ % range; }
float GFFloatRandom(float range, unsigned long*) { return range*0.25f; }

class CAIStateGroup_VillageTaskSecuritySweep {
public:
    CIntelligentPointer<CVillageTaskSecuritySweep> PTask;
    CTCVillageMember* PTCVillageMember;
    CThing creature;
    unsigned look, unsheathe, moves, exits, wander;
    unsigned long seed;
    bool stop_on_look, first_move_in_progress, fail_first_move, lose_task;
    explicit CAIStateGroup_VillageTaskSecuritySweep(CTCVillageMember& member)
        : PTCVillageMember(&member), look(0), unsheathe(0), moves(0), exits(0), wander(0),
          seed(0), stop_on_look(false), first_move_in_progress(false), fail_first_move(false),
          lose_task(false) { }
    CThing& GetCreature() { return creature; }
    unsigned long* GetPWorldSeed() { return &seed; }
    void Terminate() { ++exits; }
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureAction_UnsheatheWeapons&, bool wait)
    { assert(!wait); ++unsheathe; return AI_ACTION_FINISHED; }
    EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> target,
                                       long frames, float speed)
    {
        assert(repeat==ACTION_REPEAT_UNTIL_FINISHED && target.Get() && frames==35 && speed>0);
        ++look;
        return stop_on_look ? AI_ACTION_TERMINATE_PROCESS : AI_ACTION_FINISHED;
    }
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat, C3DVector, long, float)
    { ++look; return AI_ACTION_TERMINATE_PROCESS; }
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat repeat, C3DVector pos, bool& calculated,
        EMovementType movement, bool nearby, bool use_path, const CThing* avoid, bool moving, float speed)
    {
        assert(movement==AI_MOVEMENT_RUNNING && nearby && use_path && !avoid && moving && speed==0);
        if (repeat==ACTION_REPEAT_UNTIL_FINISHED) {
            assert(pos.X==25);
            calculated = false;
            ++wander;
            return AI_ACTION_TERMINATE_PROCESS;
        }
        assert(pos.X==10 && calculated==(moves!=0));
        calculated=true;
        ++moves;
        if (lose_task) PTask.data=0;
        if (fail_first_move) return AI_ACTION_FAILED;
        return moves==1 && first_move_in_progress ? AI_ACTION_IN_PROGRESS : AI_ACTION_FINISHED;
    }
    void Update();
};

#define FABLE_SECURITY_SWEEP_FIXTURE
#define FABLE_RETAIL_ASSERT_ARM(condition) ((void)0)
#include "0093fcd0.cpp"

int main()
{
    CTCVillageMember member;
    CVillageTaskSecuritySweep task;
    CAIStateGroup_VillageTaskSecuritySweep missing(member);
    missing.Update();
    assert(missing.exits==1 && member.village.calls==0);

    member.village.accepted=false;
    CAIStateGroup_VillageTaskSecuritySweep rejected(member);
    rejected.PTask.data=&task;
    rejected.Update();
    assert(rejected.exits==1 && rejected.moves==0 && member.village.calls==1);

    member.village.accepted=true;
    CThing extra;
    CAIStateGroup_VillageTaskSecuritySweep blocked(member);
    blocked.PTask.data=&task;
    blocked.creature.perception.target=&extra;
    blocked.creature.perception.heard=true;
    blocked.stop_on_look=true;
    blocked.Update();
    assert(blocked.exits==1 && blocked.look==1 && blocked.moves==0);

    CAIStateGroup_VillageTaskSecuritySweep lost(member);
    lost.PTask.data=&task;
    lost.first_move_in_progress=true;
    lost.lose_task=true;
    lost.Update();
    assert(lost.exits==1 && lost.moves==1 && lost.wander==0);

    CAIStateGroup_VillageTaskSecuritySweep success(member);
    success.PTask.data=&task;
    success.first_move_in_progress=true;
    success.creature.weapon=false;
    success.Update();
    assert(success.exits==1 && success.moves==2 && success.wander==1 && success.unsheathe==1);
    assert(success.seed==1 && success.creature.navigation.searches==1);
    std::puts("0093fcd0_TEST PASS");
}

#else
#include <assert.h>
#include <stdio.h>
#include <string.h>

enum ETCInterfaceType { TCI_NAVIGATION=7, TCI_PERCEIVE_THING=52 };
enum EAIActionReturn { None, Stop, Finished, Failed, InProgress };
enum EAIActionRepeat { Until=1, Callback=2 };
enum EMovementType { Running=5 };
class C3DVector { public: float X,Y,Z; C3DVector(float x=0,float y=0,float z=0):X(x),Y(y),Z(z) {}
    C3DVector(const C3DVector& other):X(other.X),Y(other.Y),Z(other.Z) {} void RotateXY(float); };
class CBaseObject {};
class CThing {};
class CThingCreatureBase: public CThing {};
class CTCBase {};
class CTCVillageMember { public: class CTCVillage* GetPVillage() const; };
class CVillageTaskSecuritySweep {};
class CTCVillage { public: bool SetSecuritySweepTaskAsAcceptedByThing(CVillageTaskSecuritySweep&,const CThing&); };
class CTCPerceiveThing { public: const CThing* GetPerceivedThing() const; bool IsThingPerceived() const; };
class CTCCreatureNavigation { public: bool GetNearbyWanderPosition(const C3DVector&,float,C3DVector&,bool) const; };
class CTCCarrying { public: static bool __fastcall IsThingCarryingWeapon(const CThing&); };
class CBaseIntelligentPointer { public: CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const; void SetPItem(CBaseObject*); CBaseObject* item; };
template<class T> class CIntelligentPointer:public CBaseIntelligentPointer {};
class CCreatureActionBase {};
class CCombatActionBase:public CCreatureActionBase { public: virtual ~CCombatActionBase(); };
class CCreatureAction_UnsheatheWeapons:public CCombatActionBase { public: CCreatureAction_UnsheatheWeapons(CThingCreatureBase&); };
class CMainGameComponent { protected: static long ConstantFPS; };long CMainGameComponent::ConstantFPS=30;
class CWorld { public: static long __fastcall GetFrame(); };
class CAIStateGroupBase {
public: void Terminate();
protected: unsigned long* GetPWorldSeed() const;
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase&,bool);
    EAIActionReturn AIAction_LookAtThing(EAIActionRepeat,CIntelligentPointer<const CThing>,long,float);
    EAIActionReturn AIAction_MoveToPos(EAIActionRepeat,C3DVector,bool&,EMovementType,bool,bool,const CThing*,bool,float);
    EAIActionReturn AIAction_LookAtPos(EAIActionRepeat,C3DVector,long,float);
};
class CAIStateGroup_VillageTaskSecuritySweep:public CAIStateGroupBase { public: virtual void Update(); };
static unsigned long group[16],brain[32],actor[64],task[16],target[64],perception[32],navigation[64],village,member,components[2][2];
static unsigned accepted,unsheathes,looks,moves,wanders,searches,stops,mask;
static unsigned long seed;
static CThing* owner() { return reinterpret_cast<CThing*>(actor); }
static unsigned long word(const void* p) { return reinterpret_cast<unsigned long>(p); }
CBaseIntelligentPointer::CBaseIntelligentPointer():item(0) {}
CBaseIntelligentPointer::~CBaseIntelligentPointer() {}
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* p) { item=p; }
CTCVillage* CTCVillageMember::GetPVillage() const { assert(word(this)==word(&member));return reinterpret_cast<CTCVillage*>(&village); }
bool CTCVillage::SetSecuritySweepTaskAsAcceptedByThing(CVillageTaskSecuritySweep& t,const CThing& a) {
    assert(word(&t)==word(task) && &a==owner());++accepted;return (mask&2)!=0;
}
bool __fastcall CTCCarrying::IsThingCarryingWeapon(const CThing& a) { assert(&a==owner()); return (mask&4)!=0; }
CCreatureAction_UnsheatheWeapons::CCreatureAction_UnsheatheWeapons(CThingCreatureBase& a) { assert(&a==owner());++unsheathes; }
CCombatActionBase::~CCombatActionBase() {}
const CThing* CTCPerceiveThing::GetPerceivedThing() const { assert(word(this)==word(perception));return mask&8?reinterpret_cast<CThing*>(target):0; }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase&,bool wait) { assert(!wait && unsheathes==1);return Finished; }
EAIActionReturn CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat repeat,CIntelligentPointer<const CThing> p,long frames,float speed) {
    assert(repeat==Until && frames==35 && speed==0.0027777f && word(p.item)==(mask&8?word(target):0));++looks;return (mask&128)?Stop:Finished;
}
void CAIStateGroupBase::Terminate() { ++stops; }
unsigned long* CAIStateGroupBase::GetPWorldSeed() const { return &seed; }
long __fastcall GFROR13(unsigned long n) { return (n>>13)|(n<<19); }
float __fastcall GFFloatRandom(float,unsigned long*) { assert(false);return 0; }
void C3DVector::RotateXY(float) { assert(false); }
long __fastcall CWorld::GetFrame() { assert(false);return 0; }
EAIActionReturn CAIStateGroupBase::AIAction_LookAtPos(EAIActionRepeat,C3DVector,long,float) { assert(false);return Stop; }
bool CTCCreatureNavigation::GetNearbyWanderPosition(const C3DVector& p,float radius,C3DVector& out,bool flag) const {
    assert(word(this)==word(navigation) && !flag && p.X==10 && p.Y==-2 && p.Z==17 && radius==2.5f);
    ++searches;if(!(mask&1024) && searches==1) return false;
    out=C3DVector(23,1,-5); return true;
}
EAIActionReturn CAIStateGroupBase::AIAction_MoveToPos(EAIActionRepeat repeat,C3DVector p,bool& route,EMovementType type,bool a,bool b,const CThing* avoid,bool c,float speed) {
    assert(type==Running && a && b && !avoid && c && speed==0);
    if(repeat==Until) { assert(p.X==23 && p.Y==1 && p.Z==-5);route=false;++wanders;return Stop; }
    assert(repeat==Callback && route==(moves!=0) && p.X==10 && p.Y==-2 && p.Z==17);
    ++moves;route=true;
    if((mask&256) && moves==1) { if(mask&2048) group[7]=0;return InProgress; }
    return mask&512?Failed:Finished;
}
int main() {
    group[1]=word(brain);brain[6]=word(actor);group[5]=word(&member);
    float* values=reinterpret_cast<float*>(task); values[4]=10;values[5]=-2;values[6]=17;values[7]=2.5f;
    actor[0x20/4]=1U<<TCI_NAVIGATION;actor[0x24/4]=1U<<20;
    components[0][0]=TCI_NAVIGATION;components[0][1]=word(navigation);components[1][0]=TCI_PERCEIVE_THING;components[1][1]=word(perception);
    actor[0x44/4]=word(components);actor[0x48/4]=word(components+2);
    for(mask=0;mask<8192;++mask) {
        group[7]=(mask&1)?word(task):0;target[0x90/4]=(mask&4096)?0x100:0;
        unsigned char* flags=reinterpret_cast<unsigned char*>(perception);flags[0x32]=(mask&16)!=0;flags[0x2d]=(mask&32)!=0;flags[0x31]=(mask&64)!=0;
        assert(reinterpret_cast<const CTCPerceiveThing*>(perception)->IsThingPerceived() == ((mask & (32 | 64)) != 0));
        accepted=unsheathes=looks=moves=wanders=searches=stops=0;seed=mask+19;
        reinterpret_cast<CAIStateGroup_VillageTaskSecuritySweep*>(group)->CAIStateGroup_VillageTaskSecuritySweep::Update();
        bool active=(mask&3)==3;
        bool sees=active && (((mask&8) && !(mask&4096) && (mask&16)) || (mask&32) || (mask&64));
        bool travels=active && !(sees && (mask&128));bool lost=travels && (mask&256) && (mask&2048);
        bool reaches=travels && !lost && !(mask&512);
        assert(stops==1 && accepted==static_cast<unsigned>((mask&1)!=0) && unsheathes==static_cast<unsigned>(active && !(mask&4)) && looks==static_cast<unsigned>(sees));
        assert(moves==(travels?1+((mask&256)!=0 && !lost):0));
        assert(wanders==static_cast<unsigned>(reaches) && searches==(reaches?1+(!(mask&1024)):0));
    }
    puts("0093fcd0_TEST PASS");return 0;
}

#endif
