#define FABLE_RETAIL_EVENT_LIST_PLAY_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_PLAYEVENT
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_AMBIENT_EVENT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_CUSTOM_DRIVERS_PASS32
#define FABLE_RETAIL_PLAY_PARAMETER_OVERRIDE_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CPKVOICEPARAMS_FIELDS_P50
#define FABLE_RETAIL_CPKVOICEPARAMS_LOAD_P50
#include "libpk/CPKVoiceParams.h"
#include "libpk/CCustomDriver.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCProtectionInstance.h"
#include <string.h>
extern PKCCriticalSection g_soundSystemLock;
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_events)==0x2c);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,ActiveGroups)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet,Groups)==0x318);
FABLE_STATIC_ASSERT(offsetof(CSoundEventManager,m_nextId)==0x88c);

#include <stdio.h>
#include <stdlib.h>
#include <new>
static void check(bool ok) { if (!ok) abort(); }
template<class T> static void retain(T p) { check(p!=0); }
template<class T> union Image {
    double align;
    unsigned char bytes[sizeof(T)];
    T* clear() { memset(bytes,0,sizeof bytes); return reinterpret_cast<T*>(bytes); }
};
static CSoundEventManager* manager;
static CSoundEventGroup* group;
static CSoundEvent* event;
static unsigned calls;

inline PKCCriticalSection::PKCCriticalSection() {}
inline PKCCriticalSection::~PKCCriticalSection() {}
PKCCriticalSection g_soundSystemLock;
static unsigned depth,entered,left;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock)
    : m_pSection(lock),m_tick(++depth) {
    check(lock==&g_soundSystemLock);
    ++entered;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    check(m_tick==depth && m_pSection==&g_soundSystemLock);
    --depth;
    ++left;
}

static LHA::CEventPlayOptions* settings;
static CPKVoiceParams* loaded;
static unsigned stage;
inline CSoundPlayParameters::CSoundPlayParameters() { check(depth==1 && !stage); ++stage; }
inline CSoundPlayParameterOverride::CSoundPlayParameterOverride()
    : WhichParams(0), WhichGainSendFaders(0), WhichPitchSendFaders(0) {
    check(stage==1); ++stage;
}
inline CSoundPosition::CSoundPosition() : Relative(false) { check(stage==2); ++stage; }
inline void CPKVoiceParams::Load(const LHA::CEventPlayOptions& source) {
    check(depth==1 && stage==3 && &source==settings);
    check(!Overrides.WhichParams && !EmitterId && !UserData && Gain==1 && Pitch==1 && !Is3D);
    check(!Pan && !WhichCallbacks && !Unrecovered48 && !Unrecovered4c);
    ++stage;
    loaded=this;
    EmitterId=source.EmitterId;
}

static CDriver* driver;
static long keyBits;
static bool start;
inline CSoundEvent* CSoundEventManager::StartEvent(CDriver* d,long bits,const CPKVoiceParams* p,long* id) {
    check(depth==1 && this==manager && d==driver && bits==keyBits && !id);
    check(stage==4 && p==loaded && p->EmitterId==settings->EmitterId);
    ++stage;
    return start ? event : 0;
}

int main() {
    { PKCProtectionInstance testLock(&g_soundSystemLock); check(depth==1); }
    check(!depth && entered==left);
    Image<CSoundEventManager> a; Image<CDriver> b; Image<LHA::CEventPlayOptions> c; Image<CSoundEvent> e;
    manager=a.clear(); driver=b.clear(); settings=c.clear(); event=e.clear();
    float args[]={0.f,-0.f,1.f,-3.25f,92.125f,0.125f};
    stage=0; depth=1;
    { CSoundPlayParameterOverride initial; CSoundPosition point; check(stage==3); }
    depth=0;
    void (CPKVoiceParams::*loadOptions)(const LHA::CEventPlayOptions&)=&CPKVoiceParams::Load;
    retain(loadOptions);
    retain(&CSoundEventManager::StartEvent);
    for (int i=0;i<8192;++i) {
        stage=0;
        float f=args[i%6]; memcpy(&keyBits,&f,sizeof f);
        settings->EmitterId=i+7; event->Index=i+92; start=(i&1)!=0;
        int result=manager->CSoundEventManager::PlayEvent(i&2 ? driver : 0,f,*settings);
        check(result==((i&2)&&start ? i+92 : -1));
        check(!depth && entered==left && stage==unsigned(i&2 ? 5 : 0));
    }
    puts("00c12d50_TEST PASS 8192 cases"); return 0;
}
