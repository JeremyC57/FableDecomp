// CCodaSource::QueueBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay) -- queue a buffer on the source: when the source can play it, take a use of the buffer (a failed result goes to the context's error latch) and add it with its play time to the +0x54 buffer queue
// Leaf: ?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43F80, 71 bytes (+ int3 padding), __thiscall `ret 0Ch`, returns bool.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z is
//   71 bytes and byte-identical to retail with its relocations masked. One source (the SDK; no PDB name set has GameCODA classes):
//   descriptive_names line.
// Binder retype (CX1_CODASNP_1, no casts): CanPlayBuffer 0x00C43D30 (was the cast to ?CanUseBuffer@CAudioObject), CSalBuffer::Use
//   0x00C3C750 (SDK spelling ?Use@CSalBuffer@@QAEHXZ, was the cast to the unresolved ?CreateHardwareBuffer@CSoundBuffer@@QAEJXZ; the
//   address's own self respell is the next kit), CCodaContext::SetError 0x00C3D090 on CODA (was ?g_audioSystem, same address), the +0x54
//   queue's CCodaBufferQueue::AddBuffer 0x00C44460.
// Model: engine/CCodaSource.h opt-ins FABLE_RETAIL_CCODASOURCE_QUEUE_API / FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING, engine/CSalBuffer.h.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFER_USE_PORT30
#include "engine/CCodaSource.h"
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"

bool CCodaSource::QueueBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay)
{
    if (CanPlayBuffer(pBuffer)) {
        int result = pBuffer->Use();
        if (result < 0) {
            CODA.SetError(result);
            return false;
        }
        return m_Queue.AddBuffer(pBuffer, rtPlay);
    }
    return false;
}
