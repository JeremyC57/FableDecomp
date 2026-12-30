// CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* manager, CStreamBuffer* channel) -- state 1 -> 3: takes the channel, starts the virtual player (sample, level record, pitch), joins the manager's waiting-for-player list (+0x164) and starts the channel at the event's priority
// Leaf: ?WaitForPhysicalPlayer@CSoundEvent@@QAEXPAUCSoundEventManager@@PAUCStreamBuffer@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20950, 109 bytes (`ret 8`). Descriptive names (no PDB or RTTI covers libpk): the
//   manifest's "Thiscall_WeaponSetupInitialize" is propagated. Class: the 0xB4-byte sound event of the libpk audio library (vtable 0x012B3674,
//   state word +0xAC; chunk 433 names it CSoundEvent and its owner, passed to every method, CSoundEventManager).
//   States, from the describer 0x00C21040's strings: 2 "Waiting for data", 3 "Waiting for physical player",
//   4 "Waiting for memory", 5 "Playing using virtual player", 6 "Playing using physical player". Every method first
//   calls CheckState 0x00C20720 with the state it expects (-1 = any). +0x38 is the sound-parameter block, +0x78 the
//   embedded virtual player, +0xA0 the physical player, +0xA4 a channel.
// Callers: 0x00C216E9, 0x00C219D4. Counterpart: StopWaitingForPhysicalPlayer 0x00C209C0 (3 -> 1).
// Callees: CheckState @ 0x00C20720 (1), CSampleRef::GetSample @ 0x00C25C60, CQuadHolder::GetPitch @ 0x00C34410,
//   CVirtualPlayer::Start @ 0x00C351B0, the list's Add slot 9 (+0x24), CStreamBuffer::AddUsers @ 0x00C26410.
// Shape: the channel store precedes the sample fetch; the sample is a named local fetched before the pitch.
#define FABLE_RETAIL_CSOUNDEVENT_STRUCT_TAG
#define FABLE_RETAIL_STATE_OWNER_PASS33
#define FABLE_RETAIL_EVENT_PLAY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RETRY_QUEUE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_QUEUE_PASS33
#define FABLE_RETAIL_SOUND_EVENT_INITIALISE_PASS33
#define FABLE_RETAIL_EVENT_RESUME_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_CSOUNDEVENTGROUP
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
#include "libpk/CSoundEventGroup.h"
#include "libpk/CSoundEventManager.h"
#include "libpk/CAudioFormat.h"
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
#include "libpk/CStreamBuffer.h"

void CSoundEvent::WaitForPhysicalPlayer(CSoundEventManager* manager, CStreamBuffer* channel)
{
    CheckState(1);
    Channel = channel;
    CSample* sample = Sample.GetSample();
    VirtualPlayer.Start(sample, &Playback, PositionHolder.GetPitch(manager));
    manager->m_events.WaitingForPlayer.Add(this);
    Channel->AddUsers(manager, Priority);
    State = 3;
}
