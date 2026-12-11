#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MinionFaceHero.h"

#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/GFWorldDistance.h"

#else
#include "00935580.cpp"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

unsigned long GFastOneOverSqrtTable[128];
float GFastCosTable[1026],GFastArcCosTable[1028],g_ASinTable[1028];
void FABLE_FASTCALL GFInitMaths();
long CMainGameComponent::ConstantFPS = 3;
extern "C" {long FixtureFrame = 0;}
#pragma comment(linker,"/alternatename:?Frame@CWorld@@0JA=_FixtureFrame")
extern "C" void FaceHero();
extern "C" void FacingVector();
#pragma comment(linker,"/alternatename:_FaceHero=?IsRunnable@CAIStateGroup_MinionFaceHero@@UAE_NXZ")
#pragma comment(linker,"/alternatename:_FacingVector=?GetFacingVector@CTCPhysicsBase@@UBE?AVC3DVector@@XZ")
template<class T> static T& field(void* p, unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+off);
}
static unsigned caseID,faceCalls;
static const void* expectedPhysics;
static C3DVector direction;
static void check(bool v,int code) {if (!v) {printf("case %u invariant %d\n",caseID,code);exit(code);}}
C3DVector CTCPhysicsBase::GetFacingVector() const {
    check(this==expectedPhysics,12);++faceCalls;return direction;
}
struct Link { void* object; unsigned refs; };
struct Component {ETCInterfaceType key; CTCBase* value;};
int main() {
    GFInitMaths();
    unsigned accepted=0,evaluated=0;
    const double pi=3.14159265358979323846;
    for (unsigned i=0;i<256;++i) for (unsigned j=0;j<20;++j) {
        caseID=i*20+j;
        unsigned state[32]={0},brain[32]={0},manager[32]={0},player[128]={0};
        unsigned hero[128]={0},minion[128]={0},other[128]={0},tracker[64]={0},old[128]={0};
        unsigned heroPhysics[64]={0},minionPhysics[64]={0};
        void* stateTable[14]={0};stateTable[11]=reinterpret_cast<void*>(FaceHero);
        void* physicsTable[72]={0};physicsTable[70]=reinterpret_cast<void*>(FacingVector);
        void* players[]={player};
        bool exists=i&1,dead=i&2,hasTC=i&4,tracked=i&8,isPlayer=i&16,line=i&32,extended=i&64,same=i&128;
        bool recent=j%5==1,edge=j%5==2,roll=j%5==3;
        unsigned prev=(j%5==0)?0:(roll?0xfffffff0u:20);
        FixtureFrame=prev+(recent?104:(edge?105:106));
        float dx=j%4==0?3.0f:1.0f,dy=j%4==2?1.0f:0.0f,dz=j%7==0?3.0f:0.0f;
        double t=j*pi/7.0;direction=C3DVector(static_cast<float>(cos(t)),static_cast<float>(sin(t)),9.0f);
        field<void*>(state,0)=stateTable;field<void*>(state,4)=brain;
        field<unsigned>(state,0x1c)=prev;
        field<void*>(brain,0x18)=minion;field<void*>(brain,0x20)=manager;
        field<void*>(manager,0xc)=players;field<void*>(manager,0x10)=players+1;
        field<long>(manager,0x1c)=7;field<long>(player,0x28)=7;
        Link playerLink={hero,5},seenLink={other,4},oldLink={old,3};
        field<void*>(hero,4)=&playerLink;field<void*>(old,4)=&oldLink;field<void*>(other,4)=&seenLink;
        field<void*>(player,0x30)=exists?&playerLink:0;field<void*>(state,0x18)=same?&playerLink:&oldLink;
        field<unsigned char>(hero,0x91)=dead;field<unsigned char>(other,0x10)=isPlayer?2:1;
        field<void*>(hero,0x60)=heroPhysics;field<void*>(minion,0x60)=minionPhysics;
        field<C3DVector>(heroPhysics,12)=C3DVector(1,2,3);
        field<C3DVector>(minionPhysics,12)=C3DVector(1+dx,2+dy,3+dz);
        field<void*>(heroPhysics,0)=physicsTable;expectedPhysics=heroPhysics;
        Component tc={TCI_PERCEIVE_THING,reinterpret_cast<CTCBase*>(tracker)};
        field<void*>(minion,0x44)=&tc;field<void*>(minion,0x48)=&tc+1;
        field<unsigned>(minion,0x24)=hasTC?(1u<<20):0;
        field<void*>(tracker,0x10)=tracked?&seenLink:0;
        field<bool>(tracker,0x2d)=line;field<bool>(tracker,0x2e)=extended;
        CTCPerceiveThing* perception=reinterpret_cast<CTCPerceiveThing*>(tracker);
        check(perception->IsPlayerLineOfSight()==(tracked && isPlayer && line),6);
        check(perception->IsPlayerExtendedLineOfSight()==(tracked && isPlayer && extended),7);
        bool sight=exists&&!dead&&hasTC&&tracked&&isPlayer&&line;
        bool facing=sight&&(!prev||unsigned(FixtureFrame)-prev>105)&&dx*dx+dy*dy+dz*dz<2.2f*2.2f;
        double dot=(cos(t)*dx+sin(t)*dy)/sqrt(dx*dx+dy*dy);
        bool expected=facing&&dot>0.4;faceCalls=0;
        bool got=reinterpret_cast<CAIStateGroup_MinionFaceHero*>(state)->IsRunnable();
        check(got==expected && faceCalls==unsigned(facing),1);
        check(field<void*>(state,0x18)==(same||expected?&playerLink:&oldLink),2);
        check(playerLink.refs==5+unsigned(expected&&!same) && oldLink.refs==3-unsigned(expected&&!same),3);
        check(seenLink.refs==4 && field<unsigned>(state,0x1c)==prev,4);
        evaluated+=facing;accepted+=expected;
    }
    check(accepted && evaluated>accepted,5);
    printf("5120 cases, %u facing evaluations, %u accepted\n00935580_TEST PASS\n",evaluated,accepted);
    return 0;
}
