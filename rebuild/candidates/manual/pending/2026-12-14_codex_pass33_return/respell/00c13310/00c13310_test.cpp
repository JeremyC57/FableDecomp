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
extern PKCCriticalSection g_lock_0143bb14;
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
PKCCriticalSection g_lock_0143bb14;
static unsigned depth,entered,left;
inline PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock)
    : m_pSection(lock),m_tick(++depth) {
    check(lock==&g_lock_0143bb14);
    ++entered;
}
inline PKCProtectionInstance::~PKCProtectionInstance() {
    check(m_tick==depth && m_pSection==&g_lock_0143bb14);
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

struct Drivers : CSoundDriverList {
    void Slot0(){abort();} void Slot1(){abort();} void Slot2(){abort();} void Slot3(){abort();} void Slot6(){abort();}
    unsigned long count,valid;
    CDriver* objects[8];
    long IsValid(unsigned long index){ check(index<count); return (valid>>index)&1; }
    unsigned long GetCount(){return count;}
    CDriver* GetItem(unsigned long index){check(IsValid(index)!=0); return objects[index];}
};
struct Source : CObject_00c196a0 {
    void Slot0(){abort();} void Slot1(){abort();} void Slot2(){abort();} void Slot3(){abort();} void Slot4(){abort();}
    Drivers list;
    CSoundDriverList* GetList(){return &list;}
};

static Source source;
inline long CSoundEventManager::PlaySoundList(CObject_00c196a0* owner,const CPKVoiceParams* p) {
    check(depth==1 && stage==4 && this==manager && owner==&source && p==loaded && p->EmitterId==settings->EmitterId);
    ++stage;
    return long(p->EmitterId)-32;
}
int main() {
    { PKCProtectionInstance testLock(&g_lock_0143bb14); check(depth==1); }
    check(!depth && entered==left);
    Image<CSoundEventManager> a; Image<LHA::CEventPlayOptions> c;
    manager=a.clear(); settings=c.clear();
    stage=0; depth=1;
    { CSoundPlayParameterOverride initial; CSoundPosition point; check(stage==3); }
    depth=0;
    void (CPKVoiceParams::*loadOptions)(const LHA::CEventPlayOptions&)=&CPKVoiceParams::Load;
    retain(loadOptions);
    long (CSoundEventManager::*method)(CObject_00c196a0*,const CPKVoiceParams*)=&CSoundEventManager::PlaySoundList;
    retain(method);
    for (int i=0;i<8192;++i) {
        stage=0; settings->EmitterId=i;
        check(manager->PlaySoundList(&source,*settings)==i-32);
        check(stage==5 && !depth && entered==left);
    }
    puts("00c13310_TEST PASS 8192 cases"); return 0;
}
