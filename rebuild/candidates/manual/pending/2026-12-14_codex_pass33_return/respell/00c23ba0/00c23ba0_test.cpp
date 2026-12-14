#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <setjmp.h>
#include <new>
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"
#include "engine/CString.h"
typedef PKCFrallocStatic<CSoundEvent> Pool;
typedef CSoundEvent Node;

inline long* CSoundEvent::GetIndexSlot() { abort(); return 0; }
inline void CSoundEvent::ResetLevel(CSoundEventManager* manager) { abort(); }
inline void CSoundEvent::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
inline void CSoundEvent::SetPlaybackParameter(CSoundEventManager* manager,float value) { abort(); }
inline void CSoundEvent::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
inline void CSoundEvent::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
inline void CSoundEvent::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
inline void CSoundEvent::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
inline bool CSoundEvent::GetPositionFlag(CSoundEventManager* manager) { abort(); return 0; }
inline float CSoundEvent::GetGain(CSoundEventManager* manager, long* remaining) { abort(); return 0; }
inline long CSoundEvent::GetPlaybackKind(CSoundEventManager* manager) { abort(); return 0; }
inline bool CSoundEvent::QueryAudible(CSoundEventManager* manager) { abort(); return 0; }
inline void CVirtualPlayer::SetPitch(float pitch) { abort(); }
inline void CVirtualPlayer::SetGain(CSoundEventManager* manager, float gain) { abort(); }
inline void CVirtualPlayer::GetPosition(CSoundEventManager* manager, SSamplePlaybackPosition* position) { abort(); }
inline void CVirtualPlayer::Release() { abort(); }
inline void CVirtualPlayer::Update() { abort(); }
inline void CVirtualPlayer::Finish() { abort(); }
inline void CVirtualPlayer::SetDistance(float distance) { abort(); }
inline void CVirtualPlayer::SetRecord(CSoundPosition* position) { abort(); }

#ifndef FABLE_TEST_EVENT_MEMBERS
inline CSampleRef::CSampleRef():Sample(0), Key1(0), Key2(0), Key3(0) {}
inline CSampleRef::~CSampleRef() {}
inline CSoundPosition::CSoundPosition():Relative(false) { Position.X=Position.Y=Position.Z=0; }
inline CQuadHolder::CQuadHolder():m_mode(0) {}
#endif

static unsigned built, destroyed;
#ifndef FABLE_TEST_EVENT_POOL
inline CSoundEvent::CSoundEvent():Group(0), Next(0), PhysicalPlayer(0), Channel(0), Dirty(0), State(0) { ++built; }
#endif
inline CSoundEvent::~CSoundEvent() { ++destroyed; }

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
    puts("00c23ba0_TEST PASS (257 sizes)");
    return 0;
}
