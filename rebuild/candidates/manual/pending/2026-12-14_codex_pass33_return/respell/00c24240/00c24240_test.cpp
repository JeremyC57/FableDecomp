#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
typedef PKCFrallocStatic<CSoundEventGroup> Pool;
typedef CSoundEventGroup Node;

static unsigned built, destroyed;
#ifndef FABLE_TEST_ARRAY_ELEMENTS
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
inline CSoundEventGroup::CSoundEventGroup() { ++built; }
inline CSoundEventGroup::~CSoundEventGroup() { ++destroyed; }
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
    puts("00c24240_TEST PASS (257 sizes)");
    return 0;
}
