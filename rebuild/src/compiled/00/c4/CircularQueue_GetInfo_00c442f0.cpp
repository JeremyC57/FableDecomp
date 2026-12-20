// CCodaBufferQueue::GetDesc(_CQUEUEDESC* pDesc) -- copy the queue's state (buffer count, buffer list, play times, play index, last removed buffer) into the caller's 20-byte descriptor
// Leaf: ?GetDesc@CCodaBufferQueue@@QAEXPAU_CQUEUEDESC@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C442F0, length 35 bytes, thiscall `ret 4`; callers 0x00C35AAC, 0x00C43308
//   (CCodaSource::QueueCallback 0x00C432F0), 0x00C437E7 (CCodaSource::FlushQueue 0x00C437C0), 0x00C43837
//   (CCodaSource::ReleaseQueue 0x00C43810).
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?GetDesc@CCodaBufferQueue@@QAEXPAU_CQUEUEDESC@@@Z
//   (strong, 35 bytes) is byte-identical to retail; the descriptor is CODA.h's CQUEUEDESC (nBuffers, pcBuffers, pcrtPlays,
//   nPlayBuffer, hLastBuffer). One source (the SDK): descriptive_names line. Was the descriptive stand-in CircularQueue::GetInfo
//   returning its SQueueInfo record by reference (NF218).
// Callees: none.
// Shape: five word copies through edx with the descriptor pointer in eax, in source statement order (+8, +0x14, +0x10, +0, +4).
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member and _CQUEUEDESC).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"

void CCodaBufferQueue::GetDesc(_CQUEUEDESC* pDesc)
{
    pDesc->nBuffers = m_nBuffers;
    pDesc->hLastBuffer = m_hLastBuffer;
    pDesc->nPlayBuffer = m_nPlay;
    pDesc->pcBuffers = (const CHANDLE*)m_ppBuffer;
    pDesc->pcrtPlays = m_pPlayTime;
}
