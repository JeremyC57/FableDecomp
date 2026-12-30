// CSoundEvent::Play(CSoundEventManager* manager) -- start an idle (state 1) event: by its sample's load status stop it (0) or wait for data (2); else play from a cached stream buffer, or allocate pool memory and a new stream buffer, load or start streaming the sample, then play physically / wait for a physical player, wait for memory, or give up and stop
// Leaf: ?Play@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z
// Descriptive: libpk has no PDB record; the name and its basis are in rebuild/oracles/descriptive_names.tsv.
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C21780, 622 bytes, thiscall `ret 4`, EH-framed (state 0 only around `new CStreamBuffer`).
// Identity: the libpk sound event (vtable 0x012B3674; no RTTI / PDB, descriptive family names). Bound spelling
//   ?Play@CSoundEvent@@QAEXPAUCSoundEventManager@@@Z from the landed CSoundEvent::Update 0x00C21A50 ("Play 0x00C21780 (the
//   state-1 start: wait for data, physical or virtual)"); the other callers 0x00C21A01 / 0x00C21A38 / 0x00C21B53 / 0x00C21D18 are all
//   functions of the event. The catalog's
//   "CInputProcessRebootGame_HandleInputEvent" is propagated.
// Callees (the CSoundEvent family): CheckState 0x00C20720 (1), Stop 0x00C21620, WaitForData 0x00C20850, WaitForMemory
//   0x00C20880, WaitForPhysicalPlayer 0x00C20950, PlayPhysical 0x00C20A20; the event's +0x18 sample reference CSampleRef::GetSample
//   0x00C25C60; the sample's GetPaddedSize 0x00C1EA80 / LoadData 0x00C1EA60 and virtual slots 1 ReadIntoBuffer / 3 IsStreamed;
//   the manager's cached-buffer queue (+0x284) slot 17 FindBySample, GetPhysicalPlayer 0x00C10C90 and its event set
//   (+0x2C) AllocateHandle 0x00C22100; CStreamBuffer ctor 0x00C262A0 / Attach 0x00C262E0 / FinishLoading 0x00C26090 / Release
//   0x00C26390 / dtor 0x00C26400; operator new 0x00BFEA1A (0x2C) / operator delete 0x00BFE9BC.
// Shape: each failure test falls through to its handler (`if (r < 0) { ... }`); the sample reference is re-read at each use
//   (retail calls GetSample every time). The two failure exits each spell out `Release; delete; Stop; return` and the two
//   play exits `GetPhysicalPlayer; PlayPhysical or WaitForPhysicalPlayer`: VC7.1 cross-jumps the identical tails into retail's
//   single release block and single WaitForPhysicalPlayer call, and the unmerged copies weight the buffer's register (edi) above
//   the sample reference (ebx) and `this` (ebp), as in retail (one shared release block in the source gives a this/ref/buffer
//   register rotation). The sample pointers for AllocateHandle / Attach are fetched into locals first: retail calls GetSample
//   before it pushes the priority / the handle.
#define FABLE_RETAIL_SAMPLE_PLAYBACK_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_READ_PASS33
#define FABLE_RETAIL_STREAM_SAMPLE_BLOCKS_PASS33
#define FABLE_RETAIL_HOST_DRIVER_LIST_PASS33
#define FABLE_RETAIL_PACKED_RESOURCE_OPTIONS_PASS31
#define FABLE_RETAIL_EVENT_BUFFER_QUEUE_PASS33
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
#include "libpk/CCustomDriver.h"
#include "libpk/CStreamBuffer.h"

void CSoundEvent::Play(CSoundEventManager* manager)
{
    CheckState(1);
    if (Sample.GetSample()->m_state == 0) {
        Stop(manager);
        return;
    }
    if (Sample.GetSample()->m_state == 2) {
        WaitForData(manager);
        return;
    }
    CSample* sample = Sample.GetSample();
    CStreamBuffer* cached = manager->m_events.CachedBuffers.FindBySample(&sample);
    if (cached) {
        CPhysicalPlayer* player = manager->GetPhysicalPlayer(Priority);
        if (player)
            PlayPhysical(manager, cached, player);
        else
            WaitForPhysicalPlayer(manager, cached);
        return;
    }
    CSample* toSize = Sample.GetSample();
    long handle = manager->m_events.AllocateHandle(manager, toSize->GetPaddedSize(), Priority);
    if (handle < 0) {
        WaitForMemory(manager);
        return;
    }
    CStreamBuffer* buffer = new CStreamBuffer;
    CSample* toAttach = Sample.GetSample();
    buffer->Attach(manager, toAttach, handle, Priority);
    if (Sample.GetSample()->IsStreamed()) {
        if (Sample.GetSample()->ReadIntoBuffer(manager, buffer) < 0) {
            buffer->FinishLoading(manager, 0);
            buffer->Release(manager);
            delete buffer;
            Stop(manager);
            return;
        }
        Sample.GetSample()->m_state = 2;
        WaitForData(manager);
        return;
    }
    if (buffer->FinishLoading(manager, Sample.GetSample()->LoadData(manager, buffer) >= 0) < 0) {
        Sample.GetSample()->m_state = 0;
        buffer->Release(manager);
        delete buffer;
        Stop(manager);
        return;
    }
    CPhysicalPlayer* player = manager->GetPhysicalPlayer(Priority);
    if (player)
        PlayPhysical(manager, buffer, player);
    else
        WaitForPhysicalPlayer(manager, buffer);
}
