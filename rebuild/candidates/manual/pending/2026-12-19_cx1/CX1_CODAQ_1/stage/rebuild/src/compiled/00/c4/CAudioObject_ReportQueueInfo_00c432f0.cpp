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
// Callee: the queue's CCodaBufferQueue::GetDesc 0x00C442F0 (GameCODA SDK name; CX1_CODAQ_1 retired the stand-in CircularQueue::GetInfo
//   cast) filling CODA.h's _CQUEUEDESC (engine/CCodaBufferQueue.h opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK).
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaSource.h"

void CCodaSource::QueueCallback()
{
    if (m_pfnQueueCallback) {
        _CQUEUEDESC desc;
        m_Queue.GetDesc(&desc);
        m_pfnQueueCallback(this, &desc, m_QueueData);
    }
}
