// CCodaSource::ReleaseQueue() -- set the source not playing, release every buffer in its +0x54 buffer queue, report the emptied queue's descriptor to the queue callback when one is set, then free the queue's arrays
// Leaf: ?ReleaseQueue@CCodaSource@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43810, 76 bytes, thiscall, `ret`.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?ReleaseQueue@CCodaSource@@QAEXXZ is 76 bytes and
//   byte-identical to retail with its relocations masked (SetNotPlaying, CCodaBufferQueue::Flush, CCodaBufferQueue::GetDesc, CCodaBufferQueue::Release
//   at the same offsets). One source (the SDK; no PDB name set has GameCODA classes): descriptive_names line. Was the libpk light name
//   CAudioObject::ReleaseQueue, bound under three spellings (?Shutdown@CMarkedBufferOwner_00c43810@@QAEXXZ by 0x00C35D50,
//   ?Shutdown@CMarkedBufferOwner@@QAEXXZ by 0x00C43EC0 / 0x00C44170, ?ReleaseQueue@CAudioObject@@QAEXXZ by 0x00C43E20).
// Callees: 0x00C436C0 (the SDK's private CCodaSource::SetNotPlaying; landed as ?Reset@CAudioObject@@QAEXXZ), the +0x54 queue's
//   Flush 0x00C443D0, GetDesc 0x00C442F0 and Release 0x00C44550 (CCodaBufferQueue members since
//   CX1_CODAQ_1, friend CCodaSource),
//   the queue callback m_pfnQueueCallback (+0xD4) with m_QueueData (+0xD8).
// Model: engine/CCodaSource.h with the add-only opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API.
//   The queue is the shared engine/CCodaBufferQueue.h (opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK, CX1_CODAQ_1); SetNotPlaying keeps
//   its landed spelling through a stand-in cast.
// Shape: a 0x14-byte frame for the record, the queue address kept in edi; the callback is `push data ; push &desc ;
//   push this ; call [esi+0D4h]`.
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaSource.h"

class CAudioObject {                                // landed stand-in spelling of 0x00C436C0 (CCodaSource::SetNotPlaying)
public:
    void Reset();                                   // 0x00C436C0
};

void CCodaSource::ReleaseQueue()
{
    reinterpret_cast<CAudioObject*>(this)->Reset();
    m_Queue.Flush();
    if (m_pfnQueueCallback) {
        _CQUEUEDESC desc;
        m_Queue.GetDesc(&desc);
        m_pfnQueueCallback(this, &desc, m_QueueData);
    }
    m_Queue.Release();
}
