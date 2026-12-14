#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

inline long* CSoundEventGroup::GetIndexSlot() { abort(); return 0; }
inline void CSoundEventGroup::ResetLevel(CSoundEventManager* manager) { abort(); }
inline void CSoundEventGroup::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
inline void CSoundEventGroup::SetPlaybackParameter(CSoundEventManager* manager,float value) { abort(); }
inline void CSoundEventGroup::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
inline void CSoundEventGroup::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
inline void CSoundEventGroup::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
inline void CSoundEventGroup::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
inline bool CSoundEventGroup::GetPositionFlag(CSoundEventManager* manager) { abort(); return 0; }
inline float CSoundEventGroup::GetGain(CSoundEventManager* manager, long* remaining) { abort(); return 0; }
inline long CSoundEventGroup::GetPlaybackKind(CSoundEventManager* manager) { abort(); return 0; }
inline bool CSoundEventGroup::QueryAudible(CSoundEventManager*) { abort(); return false; }

#ifndef FABLE_TEST_ELEMENT_PAIR
inline CSoundEventGroup::~CSoundEventGroup() {}
#endif
int main() {
    union { long align; unsigned char buf[sizeof(CSoundEventGroup)+8]; } storage;
    if (sizeof(CSoundEventGroup)!=12) abort();
    unsigned char table[4]={0};
    for (unsigned n=1;n<=4096;++n) {
        unsigned char fill=(unsigned char)(n%255+1);
        memset(storage.buf,fill,sizeof(storage));
        unsigned char* data=storage.buf+4;
        CSoundEventGroup* p=new(data) CSoundEventGroup;
        if (n==1) memcpy(table,data,4);
        if (memcmp(data,table,4) || !memcmp(data,"\0\0\0\0",4)) abort();
#if !0 || defined(FABLE_TEST_ELEMENT_PAIR)
        if (p->Index!=-1 || p->First) abort();
        for (unsigned j=12;j<sizeof(*p);++j) if (data[j]!=fill) abort();
#endif
        memset(data+4,fill,sizeof(*p)-4);
        p->~CSoundEventGroup();
        if (memcmp(data,table,4)) abort();
        for (unsigned k=0;k<sizeof(storage);++k)
            if ((k<4 || k>=8) && storage.buf[k]!=fill) abort();
    }
    puts("00c29f50_TEST PASS (4096 elements)");
    return 0;
}
