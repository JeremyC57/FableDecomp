#define FABLE_TEST_LINK_SUBJECT
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"

inline void CCodaPlayback::SetSourceProperty20(float) { abort(); }
inline void CCodaPlayback::SetVolume(CPanel*,float) { abort(); }
inline void CCodaPlayback::GetPlayProgress(CPanel*,SPlayProgress*) { abort(); }
inline void CCodaPlayback::ResetLoopCount() { abort(); }
inline void CCodaPlayback::ResetPlayback() { abort(); }
inline void CCodaPlayback::Finish() { abort(); }
inline void CCodaPlayback::SetSourcePropertyFC(float) { abort(); }
inline void CCodaPlayback::SetPosition(const C3DVector&) { abort(); }

#ifndef FABLE_TEST_ELEMENT_PAIR
inline CCodaPlayback::~CCodaPlayback() {}
#endif
int main() {
    union { long align; unsigned char buf[sizeof(CCodaPlayback)+8]; } storage;
    if (sizeof(CCodaPlayback)!=44) abort();
    unsigned char table[4]={0};
    for (unsigned n=1;n<=4096;++n) {
        unsigned char fill=(unsigned char)(n%255+1);
        memset(storage.buf,fill,sizeof(storage));
        unsigned char* data=storage.buf+4;
        CCodaPlayback* p=new(data) CCodaPlayback;
        if (n==1) memcpy(table,data,4);
        if (memcmp(data,table,4) || !memcmp(data,"\0\0\0\0",4)) abort();
#if !0 || defined(FABLE_TEST_ELEMENT_PAIR)
        if (p->PEvent || p->Unrecovered08 || p->m_pSource) abort();
        for (unsigned j=16;j<sizeof(*p);++j) if (data[j]!=fill) abort();
#endif
        memset(data+4,fill,sizeof(*p)-4);
        p->~CCodaPlayback();
        if (memcmp(data,table,4)) abort();
        for (unsigned k=0;k<sizeof(storage);++k)
            if ((k<4 || k>=8) && storage.buf[k]!=fill) abort();
    }
    puts("00c27af0_TEST PASS (4096 elements)");
    return 0;
}
