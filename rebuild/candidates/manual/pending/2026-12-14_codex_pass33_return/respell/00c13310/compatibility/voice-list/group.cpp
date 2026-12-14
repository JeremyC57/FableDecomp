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
static unsigned long checks;
static void checked(bool ok,int line) {
    ++checks;
    if (!ok) { printf("failure at %d\n",line); exit(1); }
}
#define check(condition) checked((condition),__LINE__)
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

static CObject_00c196a0* found;
static const LHA::CET* key;
inline CObject_00c196a0* CObjectMap_00c196a0::Find(const SObjectKey_00c196a0* entry) {
    check(depth==1 && this==manager->Owner->EventMap && entry==reinterpret_cast<const SObjectKey_00c196a0*>(key));
    ++calls;
    return found;
}

struct Registry {
    virtual void s0(){abort();} virtual void s1(){abort();} virtual void s2(){abort();}
    virtual void s3(){abort();} virtual void s4(){abort();} virtual void s5(){abort();}
    virtual void s6(){abort();} virtual void s7(){abort();} virtual void s8(){abort();}
    virtual void Add(CSoundEventGroup* g){check(g==group && g->Index==manager->m_nextId-1); ++calls;}
};

struct Pool {
    virtual void Return(CSoundEventGroup*) {abort();}
    virtual CSoundEventGroup* Take(){ ++calls; return group; }
};

float g_defaultRangeMin=1.f,g_defaultRangeMax=30.f;
static Image<CSoundEvent> nodes[8];
static Image<CDriver> objects[8];
static Source source;
static unsigned active,indexValue,attempts;
static bool byDriver;
static long keyBits;
static LHA::CEventPlayOptions* options;
CSoundEvent* observe(CSoundEventManager* m,CDriver* d,long bits,const CPKVoiceParams* p,long* out) {
    check(m==manager && depth==(byDriver ? 2u : 4u) && !out);
    check(bits==(byDriver ? keyBits : 0));
    unsigned i=indexValue;
    const LHA::CEventPlayOptions& o=*options;
    const CPKVoiceParams& voice=*p;
    unsigned flags=i&1023;
        check(voice.EmitterId==i+7 && voice.UserData==i*9);
        check(voice.Gain==0.75f && voice.Pitch==0.5f && voice.Pan==-0.25f);
        check(voice.Is3D==o.Is3D && voice.Position.Relative==o.HeadRelative);
        check(voice.Position.Position.X==float(i) && voice.Position.Position.Y==-3 && voice.Position.Position.Z==4);
        check(voice.WhichCallbacks==o.WhichCallbacks);
        check(voice.Overrides.WhichParams==flags);
        check(voice.Overrides.WhichGainSendFaders==o.WhichGainSendFaders);
        check(voice.Overrides.WhichPitchSendFaders==o.WhichPitchSendFaders);
        const unsigned char* bytes=reinterpret_cast<const unsigned char*>(&voice.Overrides.Params);
        check(bytes[0]==(flags&1 ? 31 : 127));
        check(bytes[1]==(flags&256 ? 12 : 0));
        check(bytes[2]==(flags&128 ? int(o.Params.Interruptable) : 1));
        check(bytes[3]==(i*61&255));
        unsigned short words[8];
        memcpy(words,bytes+4,sizeof words);
        check(words[0]==(flags&32 ? 65533 : 0));
        check(words[1]==o.Params.GainSendFaders);
        check(words[2]==(flags&2 ? 250 : 100));
        check(words[3]==(flags&16 ? i : 1));
        check(words[4]==(flags&64 ? i+8 : 0));
        check(words[5]==(flags&512 ? (i&2048 ? 32767 : 8191) : 65535));
        check(words[6]==(flags&4 ? 13 : 6));
        check(words[7]==(flags&8 ? 45 : 196));

    unsigned j=0;
    while (j<8 && source.list.objects[j]!=d) ++j;
    check(byDriver ? j==0 : (j<source.list.count && source.list.IsValid(j)));
    ++attempts;
    if (!(active & (1U<<j))) return 0;
    CSoundEvent* node=nodes[j].clear();
    node->Index=20+j;
    return node;
}
int main() {
    Image<CSoundEventManager> a; Image<LHA::CEventPlayOptions> c; Image<CSoundSystem> system;
    Image<CSoundEventGroup> g;
    CObjectMap_00c196a0 lookup; unsigned long token[5]={0};
    manager=a.clear(); options=c.clear(); manager->Owner=system.clear(); manager->Owner->EventMap=&lookup;
    new (&manager->m_events.Groups) Pool;
    new (&manager->m_events.ActiveGroups) Registry;
    key=reinterpret_cast<const LHA::CET*>(token);
    retain(&CObjectMap_00c196a0::Find);
    { PKCProtectionInstance probe(&g_lock_0143bb14); }
    for(unsigned j=0;j<8;++j) source.list.objects[j]=objects[j].clear();
    float values[]={0.f,-0.f,-3.25f,92.125f,0.125f};
    unsigned grouped=0;
    for(unsigned i=0;i<8192;++i){
        indexValue=i;
        LHA::CEventPlayOptions& o=*options;
        unsigned flags=i&1023;
        o.EmitterId=i+7;
        o.UserData=i*9;
        o.Gain=0.75f;
        o.Pitch=0.5f;
        o.Pan=-0.25f;
        o.Is3D=(i&1)!=0;
        o.Pos.X=float(i);o.Pos.Y=-3;o.Pos.Z=4;
        o.HeadRelative=(i&2)!=0;
        o.WhichParams=(unsigned short)flags;
        o.WhichCallbacks=(unsigned short)(i*13);
        o.WhichGainSendFaders=(unsigned short)(i*31);
        o.WhichPitchSendFaders=(unsigned short)(i*41);
        o.Params.Gain=0.25f;
        o.Params.Pitch=2.5f;
        o.Params.PitchVar=0.125f;
        o.Params.MinDist=2.f;
        o.Params.MaxDist=7.f;
        o.Params.Priority=0x10000u+i;
        o.Params.LoopCount=-3;
        o.Params.Group=i+8;
        o.Params.Interruptable=(i&1024)!=0;
        o.Params.Probability=(i&2048) ? 0.5f : 0.125f;
        o.Params.GainSendFaders=(unsigned short)(i*51);
        o.Params.PitchSendFaders=(unsigned short)(i*61);

        byDriver=true;
        float f=values[i%5]; memcpy(&keyBits,&f,sizeof f);
        calls=attempts=0;
        active=i<4096 ? 1 : (i&1);
        bool present=i<4096 || (i&2)!=0;
        int result=manager->CSoundEventManager::PlayEvent(present ? source.list.objects[0] : 0,f,o);
        check(result==(present && active ? 20 : -1));
        check(!depth && entered==left && attempts==unsigned(present) && !calls);
        byDriver=false;
        attempts=0; group=g.clear(); manager->m_nextId=long(i+100);
        found=i&1024 ? 0 : &source; source.list.count=i%9;
        source.list.valid=i&255; active=i>>5;
        unsigned tries=0,success=0,ids[8]; long expected=-1;
        if (found) for(unsigned j=0;j<source.list.count;++j) if (source.list.IsValid(j)) {
            ++tries;
            if ((active>>j)&1) {ids[success++]=j; expected=20+j;}
        }
        if (success>=2) expected=i+100;
        check(manager->CSoundEventManager::PlayEvent(*key,o)==expected);
        check(!depth && entered==left && attempts==tries);
        check(calls==(success>=2 ? 3U : 1U));
        check(manager->m_nextId==long(i+100+(success>=2)));
        CSoundEvent* current=group->First;
        if (success>=2) {
            ++grouped;
            check(group->Index==expected);
            while (success) {
                unsigned id=ids[--success];
                check(current==reinterpret_cast<CSoundEvent*>(nodes[id].bytes));
                check(current->Group==group && current->Index==long(20+id));
                current=current->Next;
            }
        }
        check(!current);
    }
    check(grouped && entered==left);
    printf("PASS 8192 driver and 8192 key calls, %u grouped, %u guards and %lu checks\n",grouped,entered,checks);
    return 0;
}
