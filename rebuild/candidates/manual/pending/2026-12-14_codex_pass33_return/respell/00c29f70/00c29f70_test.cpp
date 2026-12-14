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

struct Registry {
    virtual void s0(){abort();} virtual void s1(){abort();} virtual void s2(){abort();}
    virtual void s3(){abort();} virtual void s4(){abort();} virtual void s5(){abort();}
    virtual void s6(){abort();} virtual void s7(){abort();} virtual void s8(){abort();}
    virtual void Add(CSoundEventGroup* g){check(g==group && g->Index==manager->m_nextId-1); ++calls;}
};

inline void CSoundEventGroup::AddMember(CSoundEvent* node){
    check(this==group && node==event && calls==1); ++calls;
}
int main(){
    Image<CSoundEventManager> a; Image<CSoundEventGroup> g; Image<CSoundEvent> e;
    manager=a.clear(); new (&manager->m_events.ActiveGroups) Registry;
    retain(&CSoundEventGroup::AddMember);
    for(int i=0;i<8192;++i) {
        group=g.clear(); event=e.clear(); manager->m_nextId=i+1; calls=0;
        group->Initialise(manager,i,event);
        check(calls==2 && group->Index==i);
    }
    puts("00c29f70_TEST PASS 8192 cases"); return 0;
}
