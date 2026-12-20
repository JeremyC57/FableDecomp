// CCodaSource::ReleaseQueue() -- set the source not playing, release every buffer in its +0x54 buffer queue, report the emptied queue's descriptor to the queue callback when one is set, then free the queue's arrays
// Leaf: ?ReleaseQueue@CCodaSource@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43810, 76 bytes, thiscall, `ret`.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?ReleaseQueue@CCodaSource@@QAEXXZ is 76 bytes and byte-identical to
//   retail with its relocations masked. One source (the SDK; no PDB name set has GameCODA classes): descriptive_names line.
// Binder retype (CX1_CODASNP_1): the call to 0x00C436C0 is now the SDK's private CCodaSource::SetNotPlaying (was the stand-in cast to
//   ?Reset@CAudioObject@@QAEXXZ); this row is a CCodaSource member, so it calls it directly.
// Callees: SetNotPlaying 0x00C436C0, the +0x54 queue's CCodaBufferQueue members (friend CCodaSource), the queue callback (+0xD4, +0xD8).
// Model: engine/CCodaSource.h opt-ins FABLE_RETAIL_CCODASOURCE_QUEUE_API and FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING; the queue is
//   engine/CCodaBufferQueue.h (FABLE_RETAIL_CCODABUFFERQUEUE_SDK).
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#include "engine/CCodaSource.h"

void CCodaSource::ReleaseQueue()
{
    SetNotPlaying();
    m_Queue.Flush();
    if (m_pfnQueueCallback) {
        _CQUEUEDESC desc;
        m_Queue.GetDesc(&desc);
        m_pfnQueueCallback(this, &desc, m_QueueData);
    }
    m_Queue.Release();
}
