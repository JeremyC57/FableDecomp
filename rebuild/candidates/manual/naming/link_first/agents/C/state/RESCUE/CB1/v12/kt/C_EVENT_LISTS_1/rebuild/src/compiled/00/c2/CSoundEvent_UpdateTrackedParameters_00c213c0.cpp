// Leaf: ?UpdateTrackedParameters@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
// Naming (kit C_PKTABLES_2, 2026-12-25): the event is `struct CSoundEvent` in the callees, as in the landed list functions PKCTRList<CSoundEvent> (was `class`).
// Flags: /O2 /Oy /W3
// Inline-budget: per-method boundaries below retain real CheckState, GetMode
// and active player calls. The helper and state queries stay out of line.
// Descriptive: joint libpk event lifetime and tracked parameter unit.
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
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"

// Option S owner: 30 CSoundEvent methods of one libpk translation unit, in retail address order (0x00C20720 CheckState .. 0x00C21A50 Update).
// libpk has no PDB; membership rests on the retail image (owner ruling 2026-12-14): the bytes match as one unit, no call in the window
// 0x00C20720..0x00C21D30 goes forward, and the class vftable 0x012B3674 is stored by the in-window constructor and destructor.
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet, m_viewD8)==0xd8);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet, m_view198)==0x198);
FABLE_STATIC_ASSERT(offsetof(CSoundEventSet, ListeningEvents)==0x1c8);

// These real calls preserve the observed register use of CheckState, GetActivePlayer
// and GetMode across their callers. The debug assertion predicates are inferred.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
void CSoundEvent::CheckState(long expected)
{
    switch (State) {
    case 0:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 0);
        break;
    case 1:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 1);
        break;
    case 2:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 2);
        break;
    case 3:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 3);
        break;
    case 4:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 4);
        break;
    case 5:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 5);
        break;
    case 6:
        FABLE_RETAIL_ASSERT(expected == -1 || expected == 6);
        break;
    }
}

CEventPlayer* CSoundEvent::GetActivePlayer()
{
    CheckState(-1);
    switch (State) {
    case 3:
    case 4:
    case 5: return &VirtualPlayer;
    case 6: return PhysicalPlayer;
    case 1:
    case 2: return 0;
    }
    return 0;
}

long CSoundEvent::IsPlayingVirtual()
{
    CheckState(-1);
    return State==5;
}

long CSoundEvent::IsWaitingOrPlayingPhysical()
{
    CheckState(-1);
    long state = State;
    if (state >= 2 && (state <= 4 || state == 6))
        return 1;
    return 0;
}

CSoundEvent::~CSoundEvent()
{
    CheckState(0);
}

void CSoundEvent::StopListening(CSoundEventManager* manager)
{
    CheckState(-1);
    Active = false;
    manager->m_events.ListeningEvents.Remove(this);
}

void CSoundEvent::GetPlaybackPosition(CSoundEventManager* manager, SSamplePlaybackPosition* out)
{
    CheckState(-1);
    CEventPlayer* player = GetActivePlayer();
    if (player) {
        player->GetPosition(manager, out);
        return;
    }
    *out = Playback;
}

long CSoundEvent::HasPositiveGain(CSoundEventManager* manager)
{
    CheckState(-1);
    return PositionHolder.GetGain(manager) > 0.f ? 1 : 0;
}

void CSoundEvent::StopPlayback(CSoundEventManager* manager)
{
    CheckState(-1);
    SetPriority(manager, 1);
    if (Active)
        StopListening(manager);
    CEventPlayer* player = GetActivePlayer();
    if (player) {
        player->Update();
        return;
    }
    Playback.LoopsRemaining = 0;
    Playback.Fraction = 1.0f;
}

long CSoundEvent::GetMode()
{
    CheckState(-1);
    return PositionHolder.m_mode;
}

#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

long CSoundEvent::IsWaiting()
{
    CheckState(-1);
    return State == 2 || State == 3 || State == 4;
}

long CSoundEvent::IsPlayingPhysical()
{
    CheckState(-1);
    return State == 6;
}

long CSoundEvent::IsVirtualPlayback()
{
    CheckState(-1);
    return State == 5;
}

void CSoundEvent::CountInto(CSoundEventStats* stats)
{
    CheckState(-1);
    switch (State) {
    case 6: ++stats->Physical; return;
    case 3: ++stats->WaitingForPlayer; return;
    case 5: ++stats->Virtual; return;
    case 4: ++stats->WaitingForMemory; return;
    case 2: ++stats->WaitingForData; return;
    }
}

// Vftable 0x012B3674 slots 1, 11, 2 and 3 in retail address order (0x00C20FD0, 0x00C20FE0, 0x00C20FF0, 0x00C21000): each forwards to
// the non-virtual member of the same event. StopPlayback is a member of this unit; IsPlaying and the two float setters are window rows.
void CSoundEvent::EventStop(CSoundEventManager* manager)
{
    StopPlayback(manager);
}

bool CSoundEvent::QueryPlaying(CSoundEventManager* manager)
{
    return IsPlaying(manager);
}

void CSoundEvent::SetUserGain(CSoundEventManager*,float gain)
{
    SetUserGain(gain);
}

void CSoundEvent::SetUserPitch(CSoundEventManager*,float value)
{
    SetUserPitch(value);
}

void CSoundEvent::EventRelease(CSoundEventManager*)
{
    CheckState(-1);
    CEventPlayer* player = GetActivePlayer();
    if (player) {
        player->Release();
        return;
    }
    Playback.LoopsRemaining = 0;
    Playback.Fraction = 1.0f;
}

void CSoundEvent::Set3DPosition(CSoundEventManager*,const CSoundPosition& position)
{
    if (GetMode())
        Set3DPosition(position);
}

void CSoundEvent::SetPositionParameters(CSoundEventManager*,float first,float second)
{
    if (GetMode())
        SetPositionParameters(first,second);
}

bool CSoundEvent::GetPositionFlag(CSoundEventManager*)
{
    if (!GetMode())
        return false;
    CSoundPosition record = PositionHolder.GetValue();
    return record.Relative;
}

void CSoundEvent::ApplyPan(CSoundEventManager*,float pan)
{
    if (!GetMode())
        Set2DPosition(pan);
}

void CSoundEvent::UpdateTrackedParameters(CSoundEventManager* manager)
{
    unsigned short flags = TrackFlags;
    if (!flags || !manager->EventParamsCallback)
        return;

    float gain, pitch, pan;
    LHA::CVector position;
    float* pGain = (flags & 1) ? &gain : 0;
    float* pPitch = (flags & 2) ? &pitch : 0;
    LHA::CVector* pPosition = (GetMode() && (flags & 4)) ? &position : 0;
    float* pPan = (!GetMode() && (flags & 4)) ? &pan : 0;

    if (pGain)
        *pGain = PositionHolder.m_userGain;
    if (pPitch)
        *pPitch = PositionHolder.m_userPitch;
    if (pPosition) {
        const CSoundPosition& record = PositionHolder.GetValue();
        pPosition->X = record.Position.X;
        pPosition->Y = record.Position.Y;
        pPosition->Z = record.Position.Z;
    } else if (pPan) {
        *pPan = PositionHolder.m_pan;
    }

    manager->EventParamsCallback->GetParams(Sample.Key3, pGain, pPitch, pPosition, pPan);

    if (pGain && *pGain != PositionHolder.m_userGain)
        SetUserGain(*pGain);
    if (pPitch && *pPitch != PositionHolder.m_userPitch)
        SetUserPitch(*pPitch);
    if (pPosition) {
        CSoundPosition record = PositionHolder.GetValue();
        record.Position.X = pPosition->X;
        record.Position.Y = pPosition->Y;
        record.Position.Z = pPosition->Z;
        Set3DPosition(record);
    } else if (pPan && *pPan != PositionHolder.m_pan) {
        Set2DPosition(*pPan);
    }
}

void CSoundEvent::Stop(CSoundEventManager* manager)
{
    CheckState(-1);
    if (IsWaitingOrPlayingPhysical() || IsPlayingVirtual())
        ReturnToIdle(manager);
    CheckState(1);
    if (Group)
        Group->RemoveEvent(manager, this);
    if (Active)
        manager->m_events.ListeningEvents.Remove(this);
    manager->m_events.m_view198.Remove(this);
    manager->m_events.m_viewD8.Remove(this);
    Sample.Release();
    Pending = 0;
    State = 0;
    Index = -1;
    manager->m_events.ReturnEvent(this);
}

void CSoundEvent::YieldPhysicalPlayer(CSoundEventManager* manager)
{
    CheckState(6);
    WaitForPhysicalPlayer(manager, StopPhysical(manager));
}

void CSoundEvent::Restart(CSoundEventManager* manager)
{
    CheckState(-1);
    if (State == 3)
        StopWaitingForPhysicalPlayer(manager);
    else if (State == 6)
        StopPhysical(manager);
    WaitForMemory(manager);
}

void CSoundEvent::AssignPhysicalPlayer(CSoundEventManager* manager, CPhysicalPlayer* player)
{
    CheckState(3);
    CStreamBuffer* channel = StopWaitingForPhysicalPlayer(manager);
    PlayPhysical(manager, channel, player);
}

void CSoundEvent::ResumeAfterData(CSoundEventManager* manager)
{
    CheckState(2);
    StopWaitingForData(manager);
    Play(manager);
}

void CSoundEvent::Update(CSoundEventManager* manager, unsigned long changes)
{
    CheckState(-1);
    UpdateTrackedParameters(manager);
    Dirty |= changes;
    // Inferred: Update holds the merged flags in EDX until the first gain test.
    // Subsequent tests read Dirty again after virtual calls.
    const unsigned long pending = Dirty;
    if (!Dirty)
        return;
    CEventPlayer* player = GetActivePlayer();
    if (player) {
        if (pending & 2)
            player->SetGain(manager, PositionHolder.GetGain(manager));
        if (Dirty & 1)
            player->SetPitch(PositionHolder.GetPitch(manager));
        if (Dirty & 4) {
            if (PositionHolder.m_mode) {
                player->SetGain(manager, PositionHolder.GetGain(manager));
                CSoundPosition record = PositionHolder.GetValue();
                player->SetRecord(&record);
            } else {
                float pan = PositionHolder.GetPan();
                player->SetDistance(pan);
            }
        }
    }
    if (Dirty & 6) {
        CheckState(-1);
        if (HasPositiveGain(manager)) {
            if (IsPlayingVirtual()) {
                ReturnToIdle(manager);
                Play(manager);
            }
        } else if (IsWaitingOrPlayingPhysical()) {
            ReturnToIdle(manager);
            PlayVirtual(manager);
        }
    }
    Dirty = 0;
}
