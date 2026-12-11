#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACKUNLESSTARGETISFLEEING_VIRTUAL_MODEL
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_GFFASTONEOVERSQRT_PORTABLE_BITS_PASS26
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_HOVER_ENEMY_FLEEING_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_HOVERATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUP_HOVERMOVEMENTBASE_MOVETOPOSANDFACEPOS
#define FABLE_RETAIL_CTCPHYSICSBASE_LASTPOSITION
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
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
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CAIStateGroup_HoverAttack.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"

#include "engine/CTCAIScratchpad.h"
#else
#include "0091e270.cpp"
#endif
#include "engine/CAIStateGroup_HoverAttackUnlessTargetIsFleeing.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
unsigned long GFastOneOverSqrtTable[128];
float GFastCosTable[1026],GFastArcCosTable[1028],g_ASinTable[1028];
void FABLE_FASTCALL GFInitMaths();
extern "C" void RunnableLeafEntry();
extern "C" void FacingEntry();
#pragma comment(linker,"/alternatename:_RunnableLeafEntry=?IsRunnableLeaf@CAIStateGroup_HoverAttackUnlessTargetIsFleeing@@MAE_NXZ")
#pragma comment(linker,"/alternatename:_FacingEntry=?GetFacingVector@CTCPhysicsBase@@UBE?AVC3DVector@@XZ")
struct ExposedState : CAIStateGroup_HoverAttackUnlessTargetIsFleeing {
    using CAIStateGroup_HoverAttack::IsEnemyRunningAway;
    using CAIStateGroup_HoverAttackUnlessTargetIsFleeing::IsRunnableLeaf;
};
template<class T> static T& field(void* p, unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+off);
}
static unsigned n, calls;
static C3DVector facing;
static const void* expectedPhysics;
static void check(bool yes,int code) {
    if (!yes) {printf("case %u check %d\n",n,code);exit(code);}
}
C3DVector CTCPhysicsBase::GetFacingVector() const {
    check(this==expectedPhysics,10);++calls;return facing;
}
struct Link {void* object; unsigned refs;};
struct Component {ETCInterfaceType type; CTCBase* p;};
int main() {
    GFInitMaths();
    unsigned accepted=0,faced=0,boundary=0;
    for(unsigned flags=0;flags<32;++flags) for(int dx=-2;dx<=2;++dx) for(int dy=0;dy<=2;++dy)
    for(int movement=-1;movement<2;++movement) for(int orientation=-1;orientation<2;++orientation) {
        unsigned state[32]={0},brain[32]={0},creature[160]={0},enemy[160]={0},other[160]={0};
        unsigned physics[128]={0},ownPhysics[128]={0},perception[128]={0},scratch[256]={0};
        void* vt[23]={0};vt[15]=(void*)RunnableLeafEntry;field<void*>(state,0)=vt;
        void* pt[72]={0};pt[70]=(void*)FacingEntry;field<void*>(physics,0)=pt;expectedPhysics=physics;
        field<void*>(state,4)=brain;field<void*>(brain,0x18)=creature;
        Link enemyLink={enemy,4},otherLink={other,4};
        field<void*>(state,0x18)=&enemyLink;
        bool hasPerception=(flags&1)!=0,match=(flags&2)!=0,hasScratch=(flags&4)!=0;
        field<void*>(perception,0x10)=match?&enemyLink:((flags&8)?&otherLink:0);
        float range=(flags&16)?2.f:1.f;
        field<float>(perception,0x4c)=range;
        reinterpret_cast<CTCAIScratchpad*>(scratch)->CombatNearbyEnemyFleeingBreakOffRange=(flags&8)?1000.f:0.f;
        Component tc[2]={{TCI_PERCEIVE_THING,reinterpret_cast<CTCBase*>(perception)},
                         {TCI_AI_SCRATCHPAD,reinterpret_cast<CTCBase*>(scratch)}};
        if (tc[1].type<tc[0].type){Component tmp=tc[0];tc[0]=tc[1];tc[1]=tmp;}
        field<void*>(creature,0x44)=tc;field<void*>(creature,0x48)=tc+2;
        if(hasPerception) field<unsigned>(creature,0x20+4*(TCI_PERCEIVE_THING/32))|=1u<<(TCI_PERCEIVE_THING%32);
        if(hasScratch) field<unsigned>(creature,0x20+4*(TCI_AI_SCRATCHPAD/32))|=1u<<(TCI_AI_SCRATCHPAD%32);
        field<void*>(creature,0x60)=ownPhysics;field<void*>(enemy,0x60)=physics;
        const int dz=flags&8?1:0;
        C3DVector target(5.f+dx,2.f+dy,3.f+dz);
        field<C3DVector>(ownPhysics,12)=C3DVector(5,2,3);
        field<C3DVector>(physics,12)=target;
        field<C3DVector>(physics,24)=C3DVector(target.X-movement,target.Y,target.Z);
        facing=C3DVector(float(orientation),float(orientation),float(-orientation));
        bool toward=hasPerception && match && movement*dx>0;
        bool aligned=toward && orientation*(dx+dy-dz)>0;
        bool result=aligned && dx*dx+dy*dy+dz*dz>range*range;
        calls=0;
        ExposedState* test=reinterpret_cast<ExposedState*>(state);
        check(test->IsEnemyRunningAway()==result,1);
        check(test->IsRunnableLeaf()==!result,2);
        check(calls==2*unsigned(toward) && enemyLink.refs==4 && otherLink.refs==4,3);
        accepted+=result;faced+=toward;boundary+=aligned && dx*dx+dy*dy+dz*dz==range*range;
        ++n;
    }
    check(accepted && faced>accepted && boundary,4);
    printf("%u cases, %u facing checks per entry, %u fleeing, %u on radius\n0091e270_TEST PASS\n",n,faced,accepted,boundary);
    return 0;
}
