#include <stdio.h>
#include <string.h>
#ifdef FABLE_TEST_LINK_SUBJECT
// Leaf: ?JumpToSafety@CAIStateGroup_WhisperRetreat@@IAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERRETREAT_UPDATE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_ONEPOINTLOS

#define FABLE_RETAIL_EPIC_SPELL_ROOT_PASS31
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_WhisperSommersaultForward.h"
#include "engine/CCreatureAction_WhisperSommersaultBackward.h"
#include "engine/CAIStateGroup_WhisperRetreat.h"

#else
#include "0096ac20.cpp"
#endif
class StateProbe : public CAIStateGroup_WhisperRetreat {
public:
    void run() { JumpToSafety(); }
};
template<class T> struct Image {
    unsigned words[(sizeof(T)+3)/4];
    T* ptr() { return reinterpret_cast<T*>(words); }
};
template<class T> static T& member(void* data, unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<char*>(data)+offset);
}
static Image<StateProbe> state;
static Image<CAIBrain> brain;
static Image<CThingAICreature> whisper, target;
static Image<CTCPhysicsBase> physics;
static Image<CTCCreatureNavigation> nav;
static std::pair<ETCInterfaceType,CTCBase*> component;
static unsigned errors, cases, positionReads, lookups, facingReads, navCalls, constructs, performs, destroys;
static unsigned table[97];
static bool lineOfSight, expectForward;
static const void* active;
static C3DVector origin(9.0f,-6.0f,3.0f), targetPos, facing, expectedPos;
unsigned long GFastOneOverSqrtTable[128];
static void check(bool ok) { if (!ok) ++errors; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    ++lookups;
    return reinterpret_cast<CBaseObject*>(PData);
}
const C3DVector& CThing::GetPos() const {
    ++positionReads;
    check(this==whisper.ptr() || this==target.ptr());
    return this==whisper.ptr() ? origin : targetPos;
}
class FacingProbe {
public:
    C3DVector get() const {
        ++facingReads;
        check(static_cast<const void*>(this)==physics.ptr());
        return facing;
    }
};
bool CTCCreatureNavigation::IsPosNavLineOfSightTo(const C3DVector& land) const {
    ++navCalls;
    check(this==nav.ptr());
    check(land.X==expectedPos.X && land.Y==expectedPos.Y && land.Z==expectedPos.Z);
    return lineOfSight;
}
static void* construct(void* action, CThingCreatureBase& who, CThingCreatureBase& enemy,bool forward) {
    ++constructs;
    check(!active && forward==expectForward && &who==whisper.ptr() && &enemy==target.ptr());
    active=action;
    return action;
}
// These test-only ABI adapters observe the original out-of-line engine constructor/destructor boundaries.
extern "C" void* __fastcall ObserveForward(void* action,void*,CThingCreatureBase& who,CThingCreatureBase& enemy) {
    return construct(action,who,enemy,true);
}
extern "C" void* __fastcall ObserveBackward(void* action,void*,CThingCreatureBase& who,CThingCreatureBase& enemy) {
    return construct(action,who,enemy,false);
}
extern "C" void __fastcall ObserveDestroy(void* action,void*) {
    ++destroys;
    check(action==active && performs==1);
    active=0;
}
#pragma comment(linker,"/alternatename:??0CCreatureAction_WhisperSommersaultForward@@QAE@AAVCThingCreatureBase@@0@Z=@ObserveForward@16")
#pragma comment(linker,"/alternatename:??0CCreatureAction_WhisperSommersaultBackward@@QAE@AAVCThingCreatureBase@@0@Z=@ObserveBackward@16")
#pragma comment(linker,"/alternatename:??1CCombatActionBase@@UAE@XZ=@ObserveDestroy@8")
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase& action,bool wait) {
    ++performs;
    check(this==state.ptr() && !wait && &action==active);
    return static_cast<EAIActionReturn>(0);
}
static void run(unsigned axis,int delta,int heading,bool sight,bool range) {
    ++cases;
    positionReads=lookups=facingReads=navCalls=constructs=performs=destroys=0;
    active=0;
    targetPos=origin;
    facing.Initialise(0,0,0);
    expectedPos=origin;
    float* positions[]={&targetPos.X,&targetPos.Y,&targetPos.Z};
    float* headings[]={&facing.X,&facing.Y,&facing.Z};
    float* landing[]={&expectedPos.X,&expectedPos.Y,&expectedPos.Z};
    *positions[axis]-=delta;
    *headings[axis]=static_cast<float>(heading);
    // With the fixture table's 0x80 mantissa and these axial powers of two,
    // one Newton step produces a normalized component of +/-0.9140625.
    *landing[axis]+= delta>0 ? 3.65625f : delta<0 ? -3.65625f : 0.0f;
    lineOfSight=sight;
    expectForward=sight==(delta*heading>0);
    member<bool>(state.ptr(),0x24)=range;
    state.ptr()->run();
    const unsigned calls=range?0:1;
    check(positionReads==3*calls && lookups==2*calls && navCalls==calls && facingReads==calls);
    check(constructs==calls && performs==calls && destroys==calls && !active);
}
int main() {
    for (unsigned i=0;i<128;++i) GFastOneOverSqrtTable[i]=0x80;
    C3DVector (FacingProbe::*getter)() const=&FacingProbe::get;
    memcpy(&table[70],&getter,sizeof(unsigned));
    member<unsigned*>(physics.ptr(),0)=table;
    member<CTCPhysicsBase*>(whisper.ptr(),0x60)=physics.ptr();
    member<CAIBrain*>(state.ptr(),4)=brain.ptr();
    member<CThingAICreature*>(brain.ptr(),0x18)=whisper.ptr();
    member<CThingAICreature*>(state.ptr(),0x18)=target.ptr();
    component.first=TCI_NAVIGATION;
    component.second=nav.ptr();
    member<unsigned>(whisper.ptr(),0x20)=1u<<TCI_NAVIGATION;
    member<void*>(whisper.ptr(),0x44)=&component;
    member<void*>(whisper.ptr(),0x48)=&component+1;
    const int values[]={-4,-2,-1,0,1,2,4};
    for(unsigned axis=0;axis<3;++axis) for(unsigned v=0;v<7;++v)
        for(int heading=-1;heading<=1;++heading) for(int sight=0;sight<2;++sight)
            for(int range=0;range<2;++range) run(axis,values[v],heading,sight!=0,range!=0);
    printf("%u cases, %u errors\n",cases,errors);
    if(errors || cases!=252) return 1;
    puts("0096ac20_TEST PASS");
    return 0;
}
