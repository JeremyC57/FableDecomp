#define FABLE_TEST_LINK_SUBJECT
#include <stdlib.h>
#include <stdio.h>
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#define FABLE_RETAIL_PK_FRALLOC_TREE_NODES_PASS32
#define FABLE_RETAIL_PK_FRALLOC_SOUND_EVENTS_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#include "libpk/CSoundEventGroup.h"
#include "libpk/PKCFrallocStatic.h"

static void check(bool ok) { if(!ok) abort(); }
static CSoundEventManager* owner;
static CSoundPosition* where;
static CSoundEventGroup* active;
static CSoundEvent* items;
static float x,y;
static long stop, calls, current, count;
inline void CVirtualPlayer::SetPitch(float pitch) { abort(); }
inline void CVirtualPlayer::SetGain(CSoundEventManager* manager, float gain) { abort(); }
inline void CVirtualPlayer::GetPosition(CSoundEventManager* manager, SSamplePlaybackPosition* position) { abort(); }
inline void CVirtualPlayer::Release() { abort(); }
inline void CVirtualPlayer::Update() { abort(); }
inline void CVirtualPlayer::Finish() { abort(); }
inline void CVirtualPlayer::SetDistance(float distance) { abort(); }
inline void CVirtualPlayer::SetRecord(CSoundPosition* position) { abort(); }



inline CSampleRef::CSampleRef():Sample(0), Key1(0), Key2(0), Key3(0) {}
inline CSampleRef::~CSampleRef() {}
inline CSoundPosition::CSoundPosition():Relative(false) { Position.X=Position.Y=Position.Z=0; }
inline CQuadHolder::CQuadHolder():m_mode(0) {}


static unsigned built, destroyed;
inline CSoundEvent::CSoundEvent():Group(0),Next(0) {}
inline CSoundEvent::~CSoundEvent() {}
inline CSoundEventGroup::CSoundEventGroup():Index(-1),First(0) {}
inline CSoundEventGroup::~CSoundEventGroup() {}
inline long* CSoundEventGroup::GetIndexSlot() { abort(); return 0; }
inline long* CSoundEvent::GetIndexSlot() { abort(); return 0; }
inline void CSoundEventGroup::ResetLevel(CSoundEventManager* manager) { abort(); }
inline void CSoundEvent::ResetLevel(CSoundEventManager* manager) { abort(); }
inline void CSoundEventGroup::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
inline void CSoundEvent::SetUserGain(CSoundEventManager* manager,float gain) { abort(); }
inline void CSoundEvent::SetPlaybackParameter(CSoundEventManager* manager,float value) {
    check(manager==owner && calls<count);
    check(this==items+((calls && (current&1)) ? count-1 : 0));
    if (current&1) active->First=items+count-1;
    ++calls;
    Next=0;
    check(value==x);
}
inline void CSoundEventGroup::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
inline void CSoundEvent::ResetPlaybackState(CSoundEventManager* manager) { abort(); }
inline void CSoundEventGroup::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
inline void CSoundEvent::Set3DPosition(CSoundEventManager* manager,const CSoundPosition& position) { abort(); }
inline void CSoundEventGroup::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
inline void CSoundEvent::SetPositionParameters(CSoundEventManager* manager,float first,float second) { abort(); }
inline void CSoundEventGroup::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
inline void CSoundEvent::ApplyPan(CSoundEventManager* manager,float pan) { abort(); }
inline bool CSoundEventGroup::GetPositionFlag(CSoundEventManager* manager) { abort(); return 0; }
inline bool CSoundEvent::GetPositionFlag(CSoundEventManager* manager) { abort(); return 0; }
inline float CSoundEventGroup::GetGain(CSoundEventManager* manager, long* remaining) { abort(); return 0; }
inline float CSoundEvent::GetGain(CSoundEventManager* manager, long* remaining) { abort(); return 0; }
inline long CSoundEventGroup::GetPlaybackKind(CSoundEventManager* manager) { abort(); return 0; }
inline long CSoundEvent::GetPlaybackKind(CSoundEventManager* manager) { abort(); return 0; }
inline bool CSoundEventGroup::QueryAudible(CSoundEventManager* manager) { abort(); return false; }
inline bool CSoundEvent::QueryAudible(CSoundEventManager* manager) { abort(); return false; }

int main() {
    CSoundEventGroup group;
    CSoundEvent members[16];
    CSoundPosition position;
    where=&position;
    active=&group;
    items=members;
    for (long n=0;n<4096;++n) {
        current=n;
        owner=n&2 ? reinterpret_cast<CSoundEventManager*>(&group) : 0;
        x=n*0.25f;
        y=-x-0.5f;
        calls=0;
        count=(n/2)%17;
        stop=(n/34)%18;
        group.First=count ? members : 0;
        for (long j=0;j<count;++j) {
            members[j].Index=j;
            members[j].Next=(j+1<count) ? &members[j+1] : 0;
        }
        group.SetPlaybackParameter(owner,x);
        check(calls==count);
    }
    puts("00c29d60_TEST PASS (4096 group cases)");
    return 0;
}
