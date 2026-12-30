// CSoundEvent::StopPhysical(CSoundEventManager* manager) -- state 6 -> 1: the physical player reads the level back into the record and detaches from the manager, the channel is stopped at twice the event's priority, both pointers are dropped and the channel returned
// Leaf: ?StopPhysical@CSoundEvent@@QAEPAUCStreamBuffer@@PAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20B50, 95 bytes (`ret 4`). Descriptive names (no PDB or RTTI covers libpk): the
//   manifest's "CTCInventory_OnMapBrushApplied" is propagated. Class: the 0xB4-byte sound event of the libpk audio library (vtable 0x012B3674,
//   state word +0xAC; chunk 433 names it CSoundEvent and its owner, passed to every method, CSoundEventManager).
//   States, from the describer 0x00C21040's strings: 2 "Waiting for data", 3 "Waiting for physical player",
//   4 "Waiting for memory", 5 "Playing using virtual player", 6 "Playing using physical player". Every method first
//   calls CheckState 0x00C20720 with the state it expects (-1 = any). +0x38 is the sound-parameter block, +0x78 the
//   embedded virtual player, +0xA0 the physical player, +0xA4 a channel.
// Callers: 0x00C215A0, 0x00C216E0, 0x00C21738. Counterpart: PlayPhysical 0x00C20A20 (1 -> 6).
// Callees: CheckState @ 0x00C20720 (6), the physical player's GetPosition slot 2 (+8) and CCodaPlayback::Detach @ 0x00C27A60, CStreamBuffer::RemoveUsers @ 0x00C26480.
// Shape: the channel is a named local (ebx, the result); `m_priority * 2` is `shl eax,1`; the two null stores share
//   one zeroed eax, channel first.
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
#define FABLE_RETAIL_CCODAPLAYBACK_UPDATE
#include "libpk/CCodaPlayback.h"

CStreamBuffer* CSoundEvent::StopPhysical(CSoundEventManager* manager)
{
    CheckState(6);
    PhysicalPlayer->GetPosition(manager, &Playback);
    reinterpret_cast<CCodaPlayback*>(PhysicalPlayer)->Detach(manager);          // CPhysicalPlayer is an older name of that class
    CStreamBuffer* channel = Channel;
    channel->RemoveUsers(manager, Priority * 2);
    Channel = 0;
    PhysicalPlayer = 0;
    State = 1;
    return channel;
}
