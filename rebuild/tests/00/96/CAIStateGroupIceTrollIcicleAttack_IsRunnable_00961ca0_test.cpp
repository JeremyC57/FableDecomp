// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT) instead of Codex's file name "00961ca0.cpp"; no linker pragma.
// (1) Codex aliased IsRunnable into vtable slot 11 and reached it through a virtual call; the port's IceTest::Run calls it with a
//     qualified (non-virtual) call. The row's own virtual calls (targeting slot 29, base def slot 14) still use the fixture tables.
// (2) The repo test links the test and the row only, so the landed callees Codex linked get test models over the fixture layout
//     (R-HOSTMODEL), following their landed bodies: CBaseIntelligentPointer ctor 0x00A01B10 / dtor 0x00A01C10 / GetPItem 0x00A01B50 /
//     SetPItem 0x00A01B90, CThing::GetPos 0x004C73D0, and CCharString(const char*, long) 0x0099EBF0 / ~CCharString with the live-string
//     count the cases check (Codex's FollowText / LiveFollowStrings came from its string runtime; here they are test functions, as in the
//     landed-bound 0x007E0F20 port). Cases and checks unchanged.
#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CSNOWTROLLDEF
#define FABLE_RETAIL_CAISTATEGROUP_ICETROLLICICLEATTACK_VIRTUAL_MODEL
#define FABLE_RETAIL_ICETROLL_ICICLE_RUNNABLE_PASS32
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
#define FABLE_RETAIL_CINTELLIGENTPOINTER_FORCEINLINE_CTOR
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
#include "engine/CMainGameComponent.h"

#include "engine/ThingAlive.h"
#include "engine/GFSqr.h"
#include "engine/CSnowTrollDef.h"
#include "engine/CAIStateGroup_IceTrollIcicleAttack.h"

#else
#include "00961ca0.cpp"
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static unsigned caseNumber;
static void require(bool value,int code) {if(!value){printf("case %u invariant %d\n",caseNumber,code);exit(code);}}
template<class T> static T& field(void* p,unsigned o) {return *reinterpret_cast<T*>(static_cast<char*>(p)+o);}
// ---- test models of the row's out-of-line callees (see the header comment) ----
const char CCharString::NullChar = 0;
static long liveStrings;
struct TestBasicString { char* PData; unsigned long StringLength; };
CCharString::CCharString(const char* text, long length) : PStringData(0)
{
    size_t n = text ? strlen(text) : 0;
    if (length >= 0 && size_t(length) < n) n = size_t(length);
    if (n) {
        CCharStringData* data = (CCharStringData*)calloc(1, sizeof(CCharStringData));
        TestBasicString* basic = (TestBasicString*)&data->Data;
        basic->PData = (char*)malloc(n + 1); memcpy(basic->PData, text, n); basic->PData[n] = 0;
        basic->StringLength = (unsigned long)n;
        PStringData = data;
    }
    ++liveStrings;
}
CCharString::~CCharString()
{
    if (PStringData) { free(((TestBasicString*)&PStringData->Data)->PData); free(PStringData); }
    --liveStrings;
}
static const char* FollowText(const CCharString* text) { return text->GetAsCharArray(); }
static long LiveFollowStrings() { return liveStrings; }
struct TestLinkRecord { void* object; unsigned refs; };
static TestLinkRecord*& TestLink(const void* p) { return *(TestLinkRecord**)((char*)p + 4); }   // PData +0x04 (private: by offset)
static void TestClear(const void* p) { if (TestLink(p)) { --TestLink(p)->refs; TestLink(p) = 0; } }   // inlined ClearData 0x00A01B20 (no delete: stack records)
CBaseIntelligentPointer::CBaseIntelligentPointer() { TestLink(this) = 0; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { TestClear(this); }
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    if (TestLink(this)) { if (TestLink(this)->object) return (CBaseObject*)TestLink(this)->object; TestClear(this); }
    return 0;
}
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) {
    if (TestLink(this) && TestLink(this)->object == item && item) return;
    TestClear(this);
    if (item) { TestLinkRecord* own = TestLink(item); require(own != 0, 30); TestLink(this) = own; ++own->refs; }
}
const C3DVector& CThing::GetPos() const { return field<C3DVector>(field<void*>(const_cast<CThing*>(this),0x60),12); }
class IceTest : public CAIStateGroup_IceTrollIcicleAttack {
public: bool Run() {return CAIStateGroup_IceTrollIcicleAttack::IsRunnable();}
};
static CThingCreatureBase* targetResult;
static void *targetComponent,*expectedBase,*expectedManager,*rangeDef;
static unsigned targetCalls,lookupCalls,indexCalls;
static bool hasDef;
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
    unsigned accepted=0,rejectedByRange=0,onLimit=0;
    float distances[]={0,1,2,4,8,-1};
    for(unsigned i=0;i<128;++i) for(unsigned j=0;j<6;++j){
        caseNumber=i*6+j;
        unsigned ai[16]={0},brain[64]={0},creature[128]={0},target[128]={0},old[128]={0};
        unsigned physics[16]={0},targetPhysics[16]={0},tracker[32]={0},base[64]={0},snow[64]={0},manager[64]={0};
        void* stateTable[14]={0};
        void* trackerTable[40]={0};trackerTable[29]=reinterpret_cast<void*>(BestTarget);
        void* baseTable[24]={0};baseTable[14]=reinterpret_cast<void*>(FindDef);
        field<void*>(ai,0)=stateTable;field<void*>(ai,4)=brain;field<void*>(brain,0x18)=creature;
        bool hasTargeting=(i&1)!=0,hasTarget=(i&2)!=0,dead=(i&4)!=0;
        hasDef=(i&8)!=0;
        bool same=(i&16)!=0,existing=(i&32)!=0;
        targetComponent=tracker;targetResult=hasTarget ? reinterpret_cast<CThingCreatureBase*>(target):0;
        expectedManager=manager;expectedBase=base;rangeDef=snow;
        field<void*>(tracker,0)=trackerTable;
        ComponentMapEntry key={TCI_TARGETING,reinterpret_cast<CTCBase*>(tracker)};
        field<unsigned>(creature,0x20)=hasTargeting ? 1u<<8 : 0;
        field<ComponentMapEntry*>(creature,0x44)=&key;field<ComponentMapEntry*>(creature,0x48)=&key+1;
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
        bool expected=live && !tooFar;
        require(got==expected,11);
        require(targetCalls==unsigned(hasTargeting) && lookupCalls==unsigned(live) && indexCalls==unsigned(live&&hasDef),12);
        require(field<unsigned>(base,4)==4 && field<unsigned>(snow,4)==6 && LiveFollowStrings()==0,13);
        void* want=got?&targetLink:(existing?(same?&targetLink:&oldLink):0);
        require(field<void*>(ai,0x18)==want,14);
        require(targetLink.refs==3+unsigned(got&&(!existing||!same)),15);
        require(oldLink.refs==2-unsigned(got&&existing&&!same),16);
        accepted+=got;rejectedByRange+=live&&tooFar;onLimit+=live&&hasDef&&limit>0&&dx*dx+dy*dy==limit*limit;
    }
    printf("768 cases, %u accepted, %u rejected by range, %u exact limits\n00961ca0_TEST PASS\n",accepted,rejectedByRange,onLimit);
    return 0;
}