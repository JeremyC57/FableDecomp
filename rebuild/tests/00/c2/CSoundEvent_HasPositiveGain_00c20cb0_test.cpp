#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#include "rebuild_abi.h"
#define FABLE_RETAIL_LIBPK_TRACKED_POSITION_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundEventGroup.h"
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#define FABLE_RETAIL_EVENT_PARAMS_CALLBACK_PASS32
#include "libpk/CSoundEventManager.h"
// The fixture supplies aligned retail-sized event and manager images. These rows
// use direct member calls and never dispatch through the two images' own vptrs.
union EventImage { unsigned long align; unsigned char bytes[sizeof(CSoundEvent)]; };
union ManagerImage { unsigned long align; unsigned char bytes[sizeof(CSoundEventManager)]; };
class Probe : public LHA::CEventParamsCallback {
public:
    void GetParams(unsigned int id, float* gain, float* pitch, LHA::CVector* pos, float* pan);
};

static float oldGain, oldPitch, oldPan, dx;
static unsigned int expectedId, flags, mode, mutation, observed, errors, checks, setterOrder, setters;
static CSoundEvent* current;
static void check(bool ok) { ++checks; if (!ok) ++errors; }
static void logSetter(unsigned int n) { setterOrder = setterOrder * 5 + n; ++setters; }
void Probe::GetParams(unsigned int id, float* gain, float* pitch, LHA::CVector* pos, float* pan) {
    ++observed;
    check(expectedId == id);
    check((gain != 0) == ((flags & 1) != 0));
    check((pitch != 0) == ((flags & 2) != 0));
    check((pos != 0) == (mode != 0 && (flags & 4) != 0));
    check((pan != 0) == (mode == 0 && (flags & 4) != 0));
    if (gain) { check(*gain == oldGain); if (mutation & 1) *gain += 2; }
    if (pitch) { check(*pitch == oldPitch); if (mutation & 2) *pitch -= 3; }
    if (pos) {
        check(pos->X == dx && pos->Y == dx + 1 && pos->Z == dx + 2);
        if (mutation & 4) { pos->X += 3; pos->Y -= 4; pos->Z += 5; }
        if (mutation & 8) current->PositionHolder.Value.Relative = !current->PositionHolder.Value.Relative;
    }
    if (pan) { check(*pan == oldPan); if (mutation & 4) *pan += 4; }
}
inline CSoundPosition CQuadHolder::GetValue() const { return Value; }
inline void CSoundEvent::SetUserGain(float val) { logSetter(1); PositionHolder.m_userGain = val; }
inline void CSoundEvent::SetUserPitch(float val) { logSetter(2); PositionHolder.m_userPitch = val; }
inline void CSoundEvent::Set3DPosition(const CSoundPosition& pos) { logSetter(3); PositionHolder.Value = pos; }
inline void CSoundEvent::Set2DPosition(float val) { logSetter(4); PositionHolder.m_pan = val; }
static int tracking() {
    Probe callback;
    EventImage eventImage;
    ManagerImage managerImage;
    CSoundEvent* event = reinterpret_cast<CSoundEvent*>(eventImage.bytes);
    CSoundEventManager* manager = reinterpret_cast<CSoundEventManager*>(managerImage.bytes);
    current = event;
    // Exercise every setter fixture on a separate reset image before checking the callback paths.
    memset(&eventImage, 0, sizeof(eventImage));
    CSoundPosition pos = event->PositionHolder.GetValue();
    event->SetUserGain(2);
    event->SetUserPitch(3);
    event->Set3DPosition(pos);
    event->Set2DPosition(-1);
    if (setters != 4 || setterOrder != 194 || event->PositionHolder.m_pan != -1) return 2;
    int cases = 0;
    for (unsigned int sample = 0; sample < 4096; ++sample) {
        memset(&eventImage, 0xa5, sizeof(eventImage));
        memset(&managerImage, 0x5a, sizeof(managerImage));
        expectedId = 0xf0000000u + sample;
        flags = (sample & 7) | ((sample & 0x100) ? 0x8000 : 0);
        mode = (sample & 8) ? (sample & 0x400 ? 0xffffffff : 1) : 0;
        mutation = (sample >> 4) & 15;
        bool haveCallback = (sample & 0x200) != 0;
        bool initialRelative = (sample & 0x800) != 0;
        observed = setterOrder = setters = 0;
        event->TrackFlags = (unsigned short)flags;
        event->Sample.Key3 = (long)expectedId;
        event->State = (unsigned short)(sample % 10);
        event->PositionHolder.m_mode = mode;
        event->PositionHolder.m_userGain = oldGain = sample * 0.5f;
        event->PositionHolder.m_userPitch = oldPitch = 15.0f - sample * 0.25f;
        event->PositionHolder.m_pan = oldPan = sample * 0.125f - 40;
        dx = 0.25f * sample;
        event->PositionHolder.Value.Position.X = dx;
        event->PositionHolder.Value.Position.Y = dx + 1;
        event->PositionHolder.Value.Position.Z = dx + 2;
        event->PositionHolder.Value.Relative = initialRelative;
        manager->EventParamsCallback = haveCallback ? &callback : 0;
        event->UpdateTrackedParameters(manager);
        bool active = flags != 0 && haveCallback;
        bool g = active && (flags & mutation & 1);
        bool p = active && (flags & mutation & 2);
        bool pos = active && mode && (flags & 4);
        bool pan = active && !mode && (flags & mutation & 4);
        unsigned int order = 0;
        if (g) order = 1;
        if (p) order = order * 5 + 2;
        if (pos) order = order * 5 + 3;
        if (pan) order = order * 5 + 4;
        check(observed == (unsigned int)active);
        check(order == setterOrder);
        check(setters == (unsigned int)(g + p + pos + pan));
        check(event->PositionHolder.m_userGain == oldGain + (g ? 2 : 0));
        check(event->PositionHolder.m_userPitch == oldPitch - (p ? 3 : 0));
        check(event->PositionHolder.m_pan == oldPan + (pan ? 4 : 0));
        bool change = pos && (mutation & 4);
        CSoundPosition actual = event->PositionHolder.GetValue();
        check(actual.Position.X == dx + (change ? 3 : 0));
        check(actual.Position.Y == dx + 1 - (change ? 4 : 0));
        check(actual.Position.Z == dx + 2 + (change ? 5 : 0));
        check(actual.Relative == (pos && (mutation & 8) ? !initialRelative : initialRelative));
        ++cases;
    }
    if (errors) { printf("failed %u/%u\n", errors, checks); return 1; }
    printf("Tracking %d cases, %u checks\n", cases, checks);
    return 0;
}
static int states() {
    EventImage image, before;
    CSoundEvent* event = reinterpret_cast<CSoundEvent*>(image.bytes);
    const long expectedStates[] = { -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 65535, -2147483647L, 2147483647L };
    unsigned int cases = 0;
    for (unsigned long state = 0; state <= 65535; ++state) {
        memset(&image, (unsigned char)(state * 37u + 11u), sizeof(image));
        event->State = (unsigned short)state;
        before = image;
        for (unsigned int j = 0; j < sizeof(expectedStates) / sizeof(*expectedStates); ++j) {
            event->CheckState(expectedStates[j]);
            if (memcmp(&image, &before, sizeof(image))) return 1;
            ++cases;
        }
    }
    printf("%u cases, all state words and complete images checked\n", cases);
    return 0;
}

// Controllers for calls outside the 30 production members.
// No controller supplies a production member from owners.cpp.
static unsigned int actions;
static void action(unsigned int n) { actions = 16 * actions + n; }
inline long* CSoundEvent::GetIndexSlot() { return &Index; }
inline float CSoundEvent::GetPosition(CSoundEventManager*,long*) { action(1); return 0; }
inline long CSoundEvent::GetPlaybackKind(CSoundEventManager*) { action(1); return 0; }
// IsPlaying 0x00C20C10 is a window row outside the unit: slot 11 (QueryPlaying 0x00C20FE0) forwards to it.
static bool audible;
static CSoundEventManager* audibleManager;
inline bool CSoundEvent::IsPlaying(CSoundEventManager* manager) { check(this==current); audibleManager=manager; action(2); return audible; }
inline CSampleRef::~CSampleRef() { action(1); }
inline void CSampleRef::Release() { action(2); }
inline void CSoundEvent::Play(CSoundEventManager*) { action(3); }
inline void CSoundEvent::StopWaitingForData(CSoundEventManager*) { action(4); }
inline void CSoundEvent::SetPositionParameters(float x,float y) { check(x==2 && y==3); action(5); }
inline float CQuadHolder::GetGain(const CSoundEventManager*) const { return m_userGain; }
inline float CQuadHolder::GetPitch(const CSoundEventManager*) const { return m_userPitch; }
inline float CQuadHolder::GetPan() const { return m_pan; }
inline void CSoundEventSet::ReturnEvent(CSoundEvent* e) { check(e==current); action(6); }
inline void CSoundEventGroup::RemoveEvent(CSoundEventManager*,CSoundEvent* e) { check(e==current); action(7); }
inline void CSoundEvent::ReturnToIdle(CSoundEventManager*) { State=1; action(8); }
inline void CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager*,CStreamBuffer* c) { check(!c); action(9); }
inline CStreamBuffer* CSoundEvent::StopPhysical(CSoundEventManager*) { action(10); return 0; }
inline void CSoundEvent::WaitForMemory(CSoundEventManager*) { action(11); }
inline CStreamBuffer* CSoundEvent::StopWaitingForPhysicalPlayer(CSoundEventManager*) { action(12); return 0; }
inline void CSoundEvent::PlayPhysical(CSoundEventManager*,CStreamBuffer* c,CPhysicalPlayer* p) { check(!c && !p); action(13); }
inline void CSoundEvent::SetPriority(CSoundEventManager*,long priority) { check(priority==1); action(14); }
inline void CSoundEvent::PlayVirtual(CSoundEventManager*) { action(15); }
template<class T> static void requireMember(T p) { check(p!=0); }
struct ListProbe {
    virtual void unused0() { abort(); }
    virtual void unused1() { abort(); }
    virtual void unused2() { abort(); }
    virtual void unused3() { abort(); }
    virtual void unused4() { abort(); }
    virtual void unused5() { abort(); }
    virtual void unused6() { abort(); }
    virtual void unused7() { abort(); }
    virtual void Remove(CSoundEvent* e) { check(e==current); action(id); }
    int id;
};
static void attach(void* slot, int id) {
    ListProbe* probe=new(slot) ListProbe;
    probe->id=id;
}
static int siblings() {
    unsigned int base=checks;
    EventImage image;
    ManagerImage manager;
    CSoundEvent* e=current=reinterpret_cast<CSoundEvent*>(image.bytes);
    CSoundEventManager* m=reinterpret_cast<CSoundEventManager*>(manager.bytes);
    memset(&image,0,sizeof(image));
    memset(&manager,0,sizeof(manager));
    requireMember(&CQuadHolder::GetPitch);
    requireMember(&CQuadHolder::GetPan);
    requireMember(&CSoundEvent::PlayVirtual);
    requireMember(&CSoundEvent::Play);
    requireMember(&CSoundEvent::StopWaitingForData);
    requireMember(&CSoundEvent::StopPhysical);
    requireMember(&CSoundEvent::WaitForMemory);
    requireMember(&CSoundEvent::WaitForPhysicalPlayer);
    requireMember(&CSoundEvent::StopWaitingForPhysicalPlayer);
    requireMember(&CSoundEvent::PlayPhysical);
    requireMember(&CSoundEvent::ReturnToIdle);
    requireMember(&CSoundEvent::SetPriority);
    requireMember(&CSoundEventSet::ReturnEvent);
    requireMember(&CSoundEventGroup::RemoveEvent);
    requireMember(&CSampleRef::Release);
    requireMember(&CQuadHolder::GetGain);
    requireMember(&CSoundEvent::IsPlaying);
    void (CSoundEvent::*params)(float,float)=&CSoundEvent::SetPositionParameters;
    requireMember(params);
    // Make the two controlled slots (9 and 10) visible to the production vftable.
    actions=0;
    e->CSoundEvent::GetPosition(m,0);
    e->CSoundEvent::GetPlaybackKind(m);
    check(actions==0x11);
    EventImage detached;
    memset(&detached,0,sizeof(detached));
    reinterpret_cast<CSoundEvent*>(detached.bytes)->Sample.~CSampleRef();
    check(actions==0x111);
    check(e->CSoundEvent::GetIndexSlot()==&e->Index);
    CSoundEventStats stats={0};
    unsigned long player[20]={0};
    e->PhysicalPlayer=reinterpret_cast<CPhysicalPlayer*>(player);
    for (int state=0;state<=7;++state) {
        e->State=(unsigned short)state;
        check(e->IsWaiting()==(state>=2 && state<=4));
        check(e->IsWaitingOrPlayingPhysical()==((state>=2 && state<=4) || state==6));
        check(e->IsPlayingPhysical()==(state==6));
        check(e->IsPlayingVirtual()==(state==5));
        check(e->IsVirtualPlayback()==(state==5));
        CEventPlayer* expected=state==6 ? static_cast<CEventPlayer*>(e->PhysicalPlayer) : 0;
        if (state>=3 && state<=5) expected=&e->VirtualPlayer;
        check(e->GetActivePlayer()==expected);
        e->CountInto(&stats);
        check(stats.WaitingForData==(state>=2) && stats.WaitingForPlayer==(state>=3) &&
              stats.WaitingForMemory==(state>=4) && stats.Physical==(state>=6) &&
              stats.Virtual==(state>=5) && stats.Total==0);
    }
    e->State=1;
    e->Playback.Fraction=0.25f; e->Playback.LoopsRemaining=5;
    SSamplePlaybackPosition pos;
    e->GetPlaybackPosition(m,&pos);
    check(pos.Fraction==0.25f && pos.LoopsRemaining==5);
    e->CSoundEvent::EventRelease(m);
    check(e->Playback.Fraction==1 && e->Playback.LoopsRemaining==0);
    e->Playback=pos;
    actions=0; e->StopPlayback(m);
    check(actions==14 && e->Playback.Fraction==1 && e->Playback.LoopsRemaining==0);
    // The four production forwarders of vftable slots 1, 11, 2 and 3 (0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000), called directly.
    e->Playback=pos;
    actions=0; e->CSoundEvent::EventStop(m);
    check(actions==14 && e->Playback.Fraction==1 && e->Playback.LoopsRemaining==0);
    audible=false; audibleManager=0; actions=0;
    check(!e->CSoundEvent::QueryPlaying(m) && actions==2 && audibleManager==m);
    audible=true; audibleManager=0;
    check(e->CSoundEvent::QueryPlaying(m) && actions==0x22 && audibleManager==m);
    {
        const float keptGain=e->PositionHolder.m_userGain, keptPitch=e->PositionHolder.m_userPitch;
        setters=setterOrder=0;
        e->CSoundEvent::SetUserGain(m,7.5f);
        check(setters==1 && setterOrder==1 && e->PositionHolder.m_userGain==7.5f && e->PositionHolder.m_userPitch==keptPitch);
        e->CSoundEvent::SetUserPitch(m,-2.25f);
        check(setters==2 && setterOrder==7 && e->PositionHolder.m_userPitch==-2.25f && e->PositionHolder.m_userGain==7.5f);
        e->PositionHolder.m_userGain=keptGain; e->PositionHolder.m_userPitch=keptPitch;
    }
    e->Update(m,1);
    check(!e->Dirty);
    e->PositionHolder.m_userGain=-1;
    check(!e->HasPositiveGain(m));
    e->PositionHolder.m_userGain=1;
    check(e->HasPositiveGain(m)==1);
    CSoundPosition record=e->PositionHolder.GetValue();
    record.Relative=true;
    for (int modeIndex=0;modeIndex<2;++modeIndex) {
        e->PositionHolder.m_mode=modeIndex;
        check(e->GetMode()==modeIndex);
        e->CSoundEvent::Set3DPosition(m,record);
        check(e->CSoundEvent::GetPositionFlag(m)==(modeIndex!=0));
        e->CSoundEvent::ApplyPan(m,2.0f+modeIndex);
        check(e->PositionHolder.m_pan==2.0f);
        actions=0;
        e->CSoundEvent::SetPositionParameters(m,2,3);
        check(actions==(modeIndex ? 5u : 0u));
    }
    actions=0; e->State=2; e->ResumeAfterData(m); check(actions==0x43);
    actions=0; e->State=6; e->YieldPhysicalPlayer(m); check(actions==0xa9);
    actions=0; e->Restart(m); check(actions==0xab);
    actions=0; e->State=3; e->Restart(m); check(actions==0xcb);
    actions=0; e->AssignPhysicalPlayer(m,0); check(actions==0xcd);
    attach(&m->m_events.ListeningEvents,3);
    attach(&m->m_events.m_view198,4);
    attach(&m->m_events.m_viewD8,5);
    actions=0; e->Active=true; e->StopListening(m); check(!e->Active && actions==3);
    unsigned long group[4]={0};
    e->Group=reinterpret_cast<CSoundEventGroup*>(group);
    actions=0; e->State=5; e->Active=true; e->Index=5; e->Pending=8;
    e->Stop(m);
    check(actions==0x8734526 && !e->State && e->Index==-1 && !e->Pending);
    actions=0; e->~CSoundEvent(); check(actions==1);
    printf("Event siblings %u checks, %u errors\n",checks-base,errors);
    return errors!=0;
}
int main() {
    if (states() || tracking() || siblings()) return 1;
    puts("00c20cb0_TEST PASS");
    return 0;
}
