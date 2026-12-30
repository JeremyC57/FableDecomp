// CSoundEvent::WaitForMemory(CSoundEventManager* manager) -- state 1 -> 4: the event joins the manager's waiting-for-memory list (+0x194) and starts its virtual player with its sample, its level record and the parameter block's pitch for the manager
// Leaf: ?WaitForMemory@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20880, 83 bytes (`ret 4`). Descriptive names (no PDB or RTTI covers libpk): the
//   manifest's "CTCInventory_OnKeyPressRebootGame" is propagated. Class: the 0xB4-byte sound event of the libpk audio library (vtable 0x012B3674,
//   state word +0xAC; chunk 433 names it CSoundEvent and its owner, passed to every method, CSoundEventManager).
//   States, from the describer 0x00C21040's strings: 2 "Waiting for data", 3 "Waiting for physical player",
//   4 "Waiting for memory", 5 "Playing using virtual player", 6 "Playing using physical player". Every method first
//   calls CheckState 0x00C20720 with the state it expects (-1 = any). +0x38 is the sound-parameter block, +0x78 the
//   embedded virtual player, +0xA0 the physical player, +0xA4 a channel.
// Callers: 0x00C21725, 0x00C21740, 0x00C21886. Counterpart: the landed 0x00C208E0 (4 -> 1: leaves the list, the
//   virtual player's slot 2 reads the level back).
// Callees: CheckState @ 0x00C20720 (1), the list's Add slot 9 (+0x24), CSampleRef::GetSample @ 0x00C25C60,
//   CQuadHolder::GetPitch @ 0x00C34410, CVirtualPlayer::Start @ 0x00C351B0.
// Shape: the sample is a named local (fetched before the pitch although the pitch is the last argument); the float
//   argument is stored with `push ecx ; fstp [esp]`.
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

void CSoundEvent::WaitForMemory(CSoundEventManager* manager)
{
    CheckState(1);
    manager->m_events.WaitingForMemory.Add(this);
    CSample* sample = Sample.GetSample();
    VirtualPlayer.Start(sample, &Playback, PositionHolder.GetPitch(manager));
    State = 4;
}
