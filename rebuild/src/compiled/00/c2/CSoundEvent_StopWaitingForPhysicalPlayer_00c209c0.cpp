// CSoundEvent::StopWaitingForPhysicalPlayer(CSoundEventManager* manager) -- state 3 -> 1: stops the channel at the event's priority, leaves the manager's waiting-for-player list (+0x164), drops the channel, reads the virtual player's level back into the record and returns the channel
// Leaf: ?StopWaitingForPhysicalPlayer@CSoundEvent@@QAEPAUCStreamBuffer@@PAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C209C0, 91 bytes (`ret 4`). Descriptive names (no PDB or RTTI covers libpk): the
//   manifest's "CTCInventory_OnItemUnequipped" is propagated. Class: the 0xB4-byte sound event of the libpk audio library (vtable 0x012B3674,
//   state word +0xAC; chunk 433 names it CSoundEvent and its owner, passed to every method, CSoundEventManager).
//   States, from the describer 0x00C21040's strings: 2 "Waiting for data", 3 "Waiting for physical player",
//   4 "Waiting for memory", 5 "Playing using virtual player", 6 "Playing using physical player". Every method first
//   calls CheckState 0x00C20720 with the state it expects (-1 = any). +0x38 is the sound-parameter block, +0x78 the
//   embedded virtual player, +0xA0 the physical player, +0xA4 a channel.
// Callers: 0x00C215D2, 0x00C2171D, 0x00C21760. Counterpart: WaitForPhysicalPlayer 0x00C20950.
// Callees: CheckState @ 0x00C20720 (3), CStreamBuffer::RemoveUsers @ 0x00C26480, the list's Remove slot 8 (+0x20), the
//   virtual player's GetPosition slot 2 (+8).
// Shape: the channel is a named local (edi, also the result); the null store is scheduled before the slot-2 call.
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

CStreamBuffer* CSoundEvent::StopWaitingForPhysicalPlayer(CSoundEventManager* manager)
{
    CheckState(3);
    CStreamBuffer* channel = Channel;
    channel->RemoveUsers(manager, Priority);
    manager->m_events.WaitingForPlayer.Remove(this);
    Channel = 0;
    VirtualPlayer.GetPosition(manager, &Playback);
    State = 1;
    return channel;
}
