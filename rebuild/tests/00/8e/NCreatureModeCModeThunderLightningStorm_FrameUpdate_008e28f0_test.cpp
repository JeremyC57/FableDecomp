// C32X test port (repo contract): linked mode (FABLE_TEST_LINK_SUBJECT) instead of Codex's file name "008e28f0.cpp"; no linker pragma.
// (1) Codex aliased the protected static ?ConstantFPS@CMainGameComponent@@1JA to a fixture global. The port defines the static and
//     reaches it through an explicit instantiation (which may name a protected member), the same trick as the landed 0x007AA880 test.
// (2) Codex aliased FrameUpdate into vtable slot 3 so main's virtual call reached it. The port calls it non-virtually
//     (qualified call); the row itself never calls slot 3, so the slot stays empty. Cases and checks unchanged.
// (3) The repo test links the test and the row only, so the two landed callees Codex linked from definer objects get test models
//     over the fixture layout (R-HOSTMODEL): CTCCreatureModeManager::CModeBase::FrameUpdate 0x0073AC50 (count FramesBeforeRemovingSelf
//     +0x14 down; at zero remove the mode through the parent's mode manager, presence bit 17 / first entry at +0x44) and
//     CBaseIntelligentPointer::GetPItem 0x00A01B50 (link record +4: the object, else the inlined ClearData).
#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CSpecialAbilitiesThunderLightningStormDef.h"
#include "engine/NCreatureMode_CModeThunderLightningStorm.h"
#include "engine/ThingAlive.h"
#include "engine/CMainGameComponent.h"
#include "engine/NCreatureMode.h"

#else
#include "008e28f0.cpp"
#endif
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

using namespace NCreatureMode;
long CMainGameComponent::ConstantFPS=0;
struct FpsTag { friend long* FixtureFPS(FpsTag); };
template<long* P> struct FpsAccess { friend long* FixtureFPS(FpsTag) { return P; } };
template struct FpsAccess<&CMainGameComponent::ConstantFPS>;
#define fixtureFPS (*FixtureFPS(FpsTag()))
template<class T> static T& field(void* p, unsigned off) {
    return *reinterpret_cast<T*>(static_cast<char*>(p)+off);
}
static unsigned id, n;
static void *subject,*manager;
static char trace[16];
static void check(bool ok,int why) {
    if (!ok) {printf("case %u, check %d, trace %s\n",id,why,trace);exit(1);}
}
static void record(void* actual,char op) {
    check(actual==subject && n<sizeof(trace)-1,1);
    trace[n++]=op;trace[n]=0;
}
void CModeThunderLightningStorm::CreateSkyBeam() {record(this,'S');}
void CModeThunderLightningStorm::CreateHandGlow() {record(this,'H');}
void CModeThunderLightningStorm::CreateLightningBeams() {record(this,'C');}
void CModeThunderLightningStorm::UpdateDamage() {record(this,'D');}
void CModeThunderLightningStorm::UpdateLightningBeams() {record(this,'U');}
void CTCCreatureModeManager::RemoveMode(unsigned long mode) {
    check(this==manager && mode==MODE_THUNDER_LIGHTNING_STORM,2);record(subject,'R');
}
static unsigned long __fastcall ModeType(void* self,void*) {
    record(self,'T'); return MODE_THUNDER_LIGHTNING_STORM;
}
struct Link {void* object; unsigned refs;};
struct Component {ETCInterfaceType type;CTCBase* p;};
// Test models of the landed callees (see the header comment).
void CTCCreatureModeManager::CModeBase::FrameUpdate() {
    long& frames=field<long>(this,0x14);
    if (frames>0) --frames;
    if (frames==0) {
        void* parent=field<void*>(this,4);
        CTCCreatureModeManager* modes=0;
        if (field<unsigned>(parent,0x24)&(1u<<17)) modes=reinterpret_cast<CTCCreatureModeManager*>(field<Component*>(parent,0x44)->p);
        modes->RemoveMode(GetType());
    }
}
CBaseObject* CBaseIntelligentPointer::GetPItem() const {
    Link*& data=field<Link*>(const_cast<CBaseIntelligentPointer*>(this),4);
    if (data) {
        if (data->object) return static_cast<CBaseObject*>(data->object);
        --data->refs; data=0;   // the inlined ClearData 0x00A01B20 (the fixture record is on the stack, so no delete)
    }
    return 0;
}
int main() {
    unsigned skyCreates=0,glows=0,starts=0,removals=0,interpolations=0;
    for (unsigned state=0;state<128;++state) for(int tick=-2;tick<=18;++tick) for(int rate=0;rate<3;++rate) {
        static const long fpsList[]={2,4,8};
        long fps=fpsList[rate];
        unsigned mode[64]={0},def[32]={0},parent[128]={0},man[64]={0},sky[64]={0},glow[64]={0};
        void* slots[8]={0};slots[1]=(void*)ModeType;
        subject=mode;manager=man;
        field<void*>(mode,0)=slots;field<void*>(mode,4)=parent;field<void*>(mode,0xa4)=def;
        field<long>(mode,0x14)=(state&1)?1:2;
        field<long>(mode,0xb8)=tick;
        field<bool>(mode,0xb4)=(state&2)!=0;
        bool skyPointer=state&4, glowPointer=state&8, skyDead=state&16, glowDead=state&32;
        bool reverse=state&64;
        Link skyLink={sky,4},glowLink={glow,7};
        field<void*>(mode,0x90)=skyPointer?&skyLink:0;field<void*>(mode,0xa0)=glowPointer?&glowLink:0;
        field<unsigned char>(sky,0x91)=skyDead;field<unsigned char>(glow,0x91)=glowDead;
        Component tc={TCI_ENTITY_MODE_MANAGER,reinterpret_cast<CTCBase*>(man)};
        field<unsigned>(parent,0x24)=1u<<17;
        field<void*>(parent,0x44)=&tc;field<void*>(parent,0x48)=&tc+1;
        float skyStart=reverse?2.f:.5f,mainStart=reverse?.5f:1.f,total=reverse?2.5f:3.f;
        float startRadius=reverse?8.f:0.5f,endRadius=reverse?-2.f:4.5f;
        float startSpeed=reverse?2.f:-3.f,endSpeed=reverse?-4.f:1.f;
        field<float>(def,0x40)=startRadius;field<float>(def,0x44)=endRadius;
        field<float>(def,0x48)=skyStart;field<float>(def,0x4c)=mainStart;
        field<float>(def,0x50)=startSpeed;field<float>(def,0x54)=endSpeed;field<float>(def,0x58)=total;
        field<float>(mode,0xbc)=1.25f;field<float>(mode,0xc0)=6.75f;
        fixtureFPS=fps;
        float now=float(tick+1)/fps;
        double fraction=(double(now)-mainStart)/(total-mainStart);
        double rotation=1.25,radius=6.75;
        char expected[16]={0};unsigned j=0;
        if(state&1) {expected[j++]='T';expected[j++]='R';}
        if(now>=mainStart) {rotation+=(startSpeed+(endSpeed-startSpeed)*fraction)/fps;radius=startRadius+(endRadius-startRadius)*fraction;++interpolations;}
        if(now>=skyStart && (!skyPointer||skyDead)) {expected[j++]='S';++skyCreates;}
        if(now>=skyStart && (!glowPointer||glowDead)) {expected[j++]='H';++glows;}
        if(now>=mainStart) {if(!(state&2)){expected[j++]='C';++starts;}expected[j++]='D';}
        expected[j++]='U';if(now>total) {expected[j++]='R';++removals;}
        n=0;trace[0]=0;
        reinterpret_cast<CModeThunderLightningStorm*>(mode)->CModeThunderLightningStorm::FrameUpdate();
        check(!strcmp(trace,expected),3);
        check(field<long>(mode,0xb8)==tick+1 && field<long>(mode,0x14)==((state&1)?0:1),4);
        check(fabs(field<float>(mode,0xbc)-rotation)<0.00001 && fabs(field<float>(mode,0xc0)-radius)<0.00001,5);
        check(skyLink.refs==4 && glowLink.refs==7,6);
        ++id;
    }
    printf("%u cases, %u radius updates, %u sky beams, %u hand glows, %u main beams, %u expired\n008e28f0_TEST PASS\n",
           id,interpolations,skyCreates,glows,starts,removals);
    return 0;
}