#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEASSAULT
#define FABLE_RETAIL_CTCBOSS_ISREADYFORPHASECHANGE
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCREATUREACTION_TELEPORT
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CWorld.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TeleportOut.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CVectorFilter_FurtherFromPointThan.h"
#include "engine/NCreatureHiding.h"
#include "engine/GFRandom.h"
#include "stlport/position_algorithms.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCBoss.h"
#include "engine/CMainGameComponent.h"

#include "engine/ThingAlive.h"
#include "engine/GFSqr.h"
#include "engine/CSnowTrollDef.h"
#include "engine/CAIStateGroup_IceTrollIcicleAssault.h"


#else
#include "00961fb0.cpp"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" const char* FollowText(const CCharString*);
extern "C" long LiveFollowStrings();
extern "C" void IceRunnable();
#pragma comment(linker,"/alternatename:_IceRunnable=?IsRunnable@CAIStateGroup_IceTrollIcicleAssault@@MAE_NXZ")
template<class T> static T& field(void* p,unsigned o) {return *reinterpret_cast<T*>(static_cast<char*>(p)+o);}
static unsigned caseNumber;
static void require(bool value,int code) {if(!value){printf("case %u invariant %d\n",caseNumber,code);exit(code);}}
class IceTest : public CAIStateGroup_IceTrollIcicleAssault {
public: bool Run() {return IsRunnable();}
};
static CThingCreatureBase* targetResult;
static void *targetComponent,*expectedBase,*expectedManager,*rangeDef;
static unsigned targetCalls,lookupCalls,indexCalls;
static bool hasDef,ready;
static const void* expectedBoss;
static unsigned phaseCalls;
bool CTCBoss::IsReadyForPhaseChange() const { require(this==expectedBoss,22); ++phaseCalls; return ready; }
static int info[2]={73,-1};
static CThingCreatureBase* __fastcall BestTarget(void* self,void*) {
    require(self==targetComponent,5); ++targetCalls;return targetResult;
}
static const void* __fastcall FindDef(void* self,void*,const CCharString& name) {
    require(self==expectedBase && !strcmp(FollowText(&name),"CSnowTrollDef"),6);
    ++lookupCalls;return hasDef ? info : 0;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long index) {
    require(this==expectedManager && index==73,7);
    ++indexCalls;
    ++field<unsigned>(rangeDef,4);
    return CDefPointer<CDefClassBase>(static_cast<CDefClassBase*>(rangeDef));
}
struct ComponentMapEntry { ETCInterfaceType type; CTCBase* value; };
struct PointerLink {void* object; unsigned refs;};
int main()
{
    unsigned accepted=0,beyondRange=0,onLimit=0;
    float distances[]={0,1,2,4,8,-1};
    for(unsigned i=0;i<512;++i) for(unsigned j=0;j<6;++j){
        caseNumber=i*6+j;
        unsigned boss[64]={0},ai[16]={0},brain[64]={0},creature[128]={0},target[128]={0},old[128]={0};
        unsigned physics[16]={0},targetPhysics[16]={0},tracker[32]={0},base[64]={0},snow[64]={0},manager[64]={0};
        void* stateTable[14]={0};stateTable[11]=reinterpret_cast<void*>(IceRunnable);
        void* trackerTable[40]={0};trackerTable[29]=reinterpret_cast<void*>(BestTarget);
        void* baseTable[24]={0};baseTable[14]=reinterpret_cast<void*>(FindDef);
        field<void*>(ai,0)=stateTable;field<void*>(ai,4)=brain;field<void*>(brain,0x18)=creature;
        bool hasTargeting=(i&1)!=0,hasTarget=(i&2)!=0,dead=(i&4)!=0;
        hasDef=(i&8)!=0;
        bool same=(i&16)!=0,existing=(i&32)!=0;
        bool hasBoss=(i&128)!=0;ready=(i&256)!=0;expectedBoss=boss;phaseCalls=0;
        targetComponent=tracker;targetResult=hasTarget ? reinterpret_cast<CThingCreatureBase*>(target):0;
        expectedManager=manager;expectedBase=base;rangeDef=snow;
        field<void*>(tracker,0)=trackerTable;
        ComponentMapEntry keys[]={{TCI_TARGETING,reinterpret_cast<CTCBase*>(tracker)},{TCI_BOSS,reinterpret_cast<CTCBase*>(boss)}};
        field<unsigned>(creature,0x20)=hasTargeting ? 1u<<8 : 0;
        field<unsigned>(creature,0x34)=hasBoss ? 1u<<13 : 0;
        field<ComponentMapEntry*>(creature,0x44)=keys;field<ComponentMapEntry*>(creature,0x48)=keys+1+unsigned(hasBoss);
        field<void*>(creature,0x60)=physics;field<void*>(target,0x60)=targetPhysics;
        field<unsigned char>(target,0x91)=dead ? 1:0;
        field<void*>(creature,0x70)=base;field<void*>(base,0)=baseTable;
        field<unsigned>(base,4)=4;field<unsigned>(snow,4)=6;
        field<void*>(base,0x1c)=manager;
        float limit=distances[j];field<float>(snow,0x5c)=limit;
        C3DVector& a=field<C3DVector>(physics,12);a=C3DVector(1,3,100);
        float dx=(i&64)?3.0f:2.0f,dy=(i&64)?4.0f:0.0f;
        field<C3DVector>(targetPhysics,12)=C3DVector(a.X+dx,a.Y+dy,-100);
        PointerLink targetLink={target,3},oldLink={old,2};
        field<void*>(target,4)=&targetLink;field<void*>(old,4)=&oldLink;
        field<void*>(ai,0x18)=existing ? (same?&targetLink:&oldLink) : 0;
        targetCalls=lookupCalls=indexCalls=0;
        bool got=reinterpret_cast<IceTest*>(ai)->Run();
        bool live=hasTargeting && hasTarget && !dead;
        bool tooFar=hasDef && limit>0 && dx*dx+dy*dy>limit*limit;
        bool phase=live&&hasBoss&&ready;
        bool expected=live&&(phase||tooFar);
        require(got==expected,11);
        require(targetCalls==unsigned(hasTargeting) && lookupCalls==unsigned(live&&!phase) && indexCalls==unsigned(live&&!phase&&hasDef) && phaseCalls==unsigned(live&&hasBoss),12);
        require(field<unsigned>(base,4)==4 && field<unsigned>(snow,4)==6 && LiveFollowStrings()==0,13);
        void* want=got?&targetLink:(existing?(same?&targetLink:&oldLink):0);
        require(field<void*>(ai,0x18)==want,14);
        require(targetLink.refs==3+unsigned(got&&(!existing||!same)),15);
        require(oldLink.refs==2-unsigned(got&&existing&&!same),16);
        accepted+=got;beyondRange+=live&&tooFar;onLimit+=live&&hasDef&&limit>0&&dx*dx+dy*dy==limit*limit;
    }
    printf("3072 cases, %u accepted, %u beyond range, %u exact limits\n00961fb0_TEST PASS\n",accepted,beyondRange,onLimit);
    return 0;
}
