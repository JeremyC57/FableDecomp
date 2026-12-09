// CCodaSource::QueueCallback() -- when a queue callback is set, fill a queue description from the source's buffer queue and hand it to the
//   callback with the source and its callback data
// Leaf: ?QueueCallback@CCodaSource@@QAEXXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C432F0, 53 bytes (+ int3 padding), thiscall, `ret`. Callers 0x00C43B03 (0x00C43A10),
//   0x00C5B3BD (CSalSwBaseVoice::SetNextPlayBuffer), 0x00C731A9 (0x00C73050), each after advancing the queue.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release CodaSource.obj; release body byte-identical to retail with the callee relocation
//   masked); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it. Was the style stand-in
//   CAudioObject::ReportQueueInfo (NFB19 queue, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CCodaSource.h (existing opt-in FABLE_RETAIL_CSALSW_UPDATE_PASS30 declares QueueCallback; m_Queue +0x54,
//   m_pfnQueueCallback +0xD4, m_QueueData +0xD8).
// Callee kept on its landed spelling: the queue description fill 0x00C442F0 is still the stand-in CircularQueue::GetInfo (SDK
//   CCodaBufferQueue::GetDesc takes a _CQUEUEDESC*; the landed spelling returns its 20-byte record by reference). The call goes through a
//   cast of m_Queue to that stand-in, so this self respell leaves 0x00C442F0's spelling untouched.
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaSource.h"

struct SQueueInfo {                                     // 20 bytes, filled by CircularQueue::GetInfo 0x00C442F0 (landed stand-in)
    unsigned long m_capacity;                           // +0x00
    void*         m_items;                              // +0x04
    void*         m_times;                              // +0x08
    unsigned long m_tail;                               // +0x0c
    void*         m_lastItem;                           // +0x10
};
class CircularQueue {                                   // landed stand-in of CCodaBufferQueue (0x00C442F0's spelling)
public:
    SQueueInfo& GetInfo(SQueueInfo& info);              // 0x00C442F0
};

void CCodaSource::QueueCallback()
{
    if (m_pfnQueueCallback) {
        SQueueInfo info;
        reinterpret_cast<CircularQueue&>(m_Queue).GetInfo(info);
        m_pfnQueueCallback(this, reinterpret_cast<const _CQUEUEDESC*>(&info), m_QueueData);
    }
}
