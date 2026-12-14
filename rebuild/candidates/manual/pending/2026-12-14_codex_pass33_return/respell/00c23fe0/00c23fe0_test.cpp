#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
typedef PKCFrallocStatic<CCodaPlayback> Pool;
typedef CCodaPlayback Node;

static unsigned built, destroyed;
#ifndef FABLE_TEST_ARRAY_ELEMENTS
inline void CCodaPlayback::SetSourceProperty20(float) { abort(); }
inline void CCodaPlayback::SetVolume(CPanel*,float) { abort(); }
inline void CCodaPlayback::GetPlayProgress(CPanel*,SPlayProgress*) { abort(); }
inline void CCodaPlayback::ResetLoopCount() { abort(); }
inline void CCodaPlayback::ResetPlayback() { abort(); }
inline void CCodaPlayback::Finish() { abort(); }
inline void CCodaPlayback::SetSourcePropertyFC(float) { abort(); }
inline void CCodaPlayback::SetPosition(const C3DVector&) { abort(); }
inline CCodaPlayback::CCodaPlayback() { ++built; }
inline CCodaPlayback::~CCodaPlayback() { ++destroyed; }
#endif
#ifndef FABLE_TEST_EVENT_POOL
template<> inline Node* Pool::Take() { abort(); return 0; }
template<> inline void Pool::Return(Node*) { abort(); }
template<> inline Pool::PKCFrallocStatic(unsigned long n)
    :m_count(n), AvailableCount(n), WriteIndex(0), m_pData(n ? new Node[n] : 0), FreeList(n ? new Node*[n] : 0) {}
#endif
static void* released[2];
static unsigned releases;
void __cdecl operator delete[](void* memory) throw() {
    if (releases>=2) abort();
    released[releases++]=memory;
    free(memory);
}
int main(){
    for (unsigned n=0; n<=256; ++n) {
        built=destroyed=releases=0;
        void* pointers;
        void* events;
        {
            Pool p(n);
            pointers=p.FreeList;
            events=n ? reinterpret_cast<unsigned char*>(p.m_pData)-sizeof(unsigned) : 0;
        }
        if (destroyed!=n) return 1;
        if (n && (releases!=2 || released[0]!=pointers || released[1]!=events)) return 2;
        if (!n && (releases>1 || (releases && released[0]))) return 3;
    }
    puts("00c23fe0_TEST PASS (257 sizes)");
    return 0;
}
