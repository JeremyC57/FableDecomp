// CCodaSource::FlushQueue() -- set the source not playing, release every buffer in its +0x54 buffer queue and, when a queue callback is set, report the emptied queue's descriptor to it (the queue's arrays are kept)
// Leaf: ?FlushQueue@CCodaSource@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C437C0, 69 bytes, thiscall, `ret`.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?FlushQueue@CCodaSource@@QAEXXZ is 69 bytes and
//   byte-identical to retail with its relocations masked (SetNotPlaying, CCodaBufferQueue::Flush, CCodaBufferQueue::GetDesc at the
//   same offsets). One source (the SDK; no PDB name set has GameCODA classes): descriptive_names line. Was the libpk light name
//   CAudioObject::FlushQueue. Callers 0x00C35D3B (unlanded C API wrapper) and CCodaSource's update 0x00C43A10.
// Callees: 0x00C436C0 (the SDK's private CCodaSource::SetNotPlaying; landed as ?Reset@CAudioObject@@QAEXXZ), the +0x54 queue's
//   Flush 0x00C443D0 and GetDesc 0x00C442F0 (landed stand-in spellings CircularQueue::Clear / GetInfo, respelt by CX1_CODAQ_1),
//   the queue callback m_pfnQueueCallback (+0xD4) with m_QueueData (+0xD8).
// Model: engine/CCodaSource.h with the add-only opt-in FABLE_RETAIL_CCODASOURCE_QUEUE_API. The queue and SetNotPlaying calls
//   keep their landed spellings through stand-in casts (as CCodaSource::QueueCallback 0x00C432F0 does) until CX1_CODAQ_1.
// Shape: a 0x14-byte frame for the record, the queue address kept in edi; the callback is `push data ; push &desc ;
//   push this ; call [esi+0D4h]`.
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#include "engine/CCodaSource.h"

struct SQueueInfo {                                 // 20 bytes (the SDK's _CQUEUEDESC), filled by GetDesc 0x00C442F0
    unsigned long m_capacity;                       // +0x00 (queue +0x08)
    void*         m_items;                          // +0x04 (queue +0x00)
    void*         m_times;                          // +0x08 (queue +0x04)
    unsigned long m_tail;                           // +0x0c (queue +0x10)
    void*         m_lastItem;                       // +0x10 (queue +0x14)
};
class CircularQueue {                               // landed stand-in of CCodaBufferQueue (CX1_CODAQ_1 respells it)
public:
    void Clear();                                   // 0x00C443D0
    SQueueInfo& GetInfo(SQueueInfo& info);          // 0x00C442F0
};
class CAudioObject {                                // landed stand-in spelling of 0x00C436C0 (CCodaSource::SetNotPlaying)
public:
    void Reset();                                   // 0x00C436C0
};

void CCodaSource::FlushQueue()
{
    reinterpret_cast<CAudioObject*>(this)->Reset();
    reinterpret_cast<CircularQueue&>(m_Queue).Clear();
    if (m_pfnQueueCallback) {
        SQueueInfo info;
        reinterpret_cast<CircularQueue&>(m_Queue).GetInfo(info);
        m_pfnQueueCallback(this, reinterpret_cast<const _CQUEUEDESC*>(&info), m_QueueData);
    }
}
