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

#ifndef FABLE_TEST_EVENT_MEMBERS
static unsigned checks;
inline void CSoundEvent::CheckState(long expected) {
    if (expected || Group || Next || PhysicalPlayer || Channel || Dirty || State) abort();
    ++checks;
}
#endif

inline CSoundEvent::~CSoundEvent() {}
int main() {
    CVirtualPlayer player;
#ifndef FABLE_TEST_EVENT_MEMBERS
    CSampleRef sample;
    CQuadHolder holder;
    void (Node::*check)(long)=&Node::CheckState;
    if (!check || sample.Sample || holder.m_mode) return 7;
#endif
    union { unsigned long align; unsigned char data[sizeof(Node) + 8]; } area;
    for (int i=0; i!=256; ++i) {
        memset(area.data,i,sizeof(area.data));
        Node* e = new (area.data+4) Node;
        if (e->State || e->Dirty || e->Group || e->Next || e->Channel || e->PhysicalPlayer) return 1;
        if (e->Sample.Sample || e->Sample.Key1 || e->Sample.Key2 || e->Sample.Key3) return 2;
        if (e->PositionHolder.m_mode || e->PositionHolder.Value.Relative) return 3;
        if (e->TrackFlags != i*257) return 4;
        e->~CSoundEvent();
        for (int j=0;j<4;++j) if (area.data[j]!=i || area.data[4+sizeof(Node)+j]!=i) return 5;
    }
#ifndef FABLE_TEST_EVENT_MEMBERS
    if (checks!=256) return 6;
#endif
    puts("00c21ba0_TEST PASS (256 initial images)");
    return 0;
}
