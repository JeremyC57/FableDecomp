// CSoundEvent::PlayPhysical(CSoundEventManager* manager, CStreamBuffer* channel, CPhysicalPlayer* player) -- state 1 -> 6: takes the physical player and the channel, builds a play request from the parameter block (its record when the block has a mode, else its distance), starts the channel at twice the event's priority and plays the event on the physical player with the block's pitch and gain
// Leaf: ?PlayPhysical@CSoundEvent@@QAEXPAUCSoundEventManager@@PAUCStreamBuffer@@PAUCPhysicalPlayer@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20A20, 218 bytes (`ret 0Ch`). Descriptive names (no PDB or RTTI covers libpk): the
//   manifest's "CTCInventory_OnItemEquipped" is propagated. Class: the 0xB4-byte sound event of the libpk audio library (vtable 0x012B3674,
//   state word +0xAC; chunk 433 names it CSoundEvent and its owner, passed to every method, CSoundEventManager).
//   States, from the describer 0x00C21040's strings: 2 "Waiting for data", 3 "Waiting for physical player",
//   4 "Waiting for memory", 5 "Playing using virtual player", 6 "Playing using physical player". Every method first
//   calls CheckState 0x00C20720 with the state it expects (-1 = any). +0x38 is the sound-parameter block, +0x78 the
//   embedded virtual player, +0xA0 the physical player, +0xA4 a channel.
// Callers: 0x00C2176E, 0x00C21843, 0x00C219B8. Counterpart: StopPhysical 0x00C20B50 (6 -> 1).
// Callees: CheckState @ 0x00C20720 (1), CSoundPosition::CSoundPosition @ 0x00C20390, the
//   holder's GetValue @ 0x00C34600 / GetDistance @ 0x00C345F0 / GetGain @ 0x00C34440 / GetPitch @ 0x00C34410,
//   CStreamBuffer::AddUsers @ 0x00C26410, the physical player's Play @ 0x00C271F0.
// Shape: the request is a frame struct with an inline constructor (mode 0 before the record's out-of-line
//   constructor, the two trailing words after); the record comes back through a 16-byte hidden-result temporary and
//   is copied in four dwords; right-to-left arguments make GetGain run before GetPitch.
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

void CSoundEvent::PlayPhysical(CSoundEventManager* manager, CStreamBuffer* channel, CPhysicalPlayer* player)
{
    CheckState(1);
    Channel = channel;
    PhysicalPlayer = player;
    SPlayDesc desc;
    desc.Mode = PositionHolder.m_mode;
    if (desc.Mode)
        desc.Position = PositionHolder.GetValue();
    else
        desc.Pan = PositionHolder.GetPan();
    Channel->AddUsers(manager, Priority * 2);
    PhysicalPlayer->Play(manager, &desc, this, &Playback, PositionHolder.GetPitch(manager), PositionHolder.GetGain(manager));
    State = 6;
}
