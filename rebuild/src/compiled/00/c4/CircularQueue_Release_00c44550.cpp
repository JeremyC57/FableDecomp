// CCodaBufferQueue::Release() -- when the queue is created: flush it (release the queued buffers), free its buffer / play-time block through CodaFree, and zero the buffer, time and count words
// Leaf: ?Release@CCodaBufferQueue@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44550, 48 bytes, thiscall, `ret`.
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?Release@CCodaBufferQueue@@AAEXXZ (strong, private,
//   48 bytes) is byte-identical to retail with its relocations masked (CCodaBufferQueue::Flush, _CodaFree). One source (the SDK):
//   descriptive_names line. Callers: CCodaSource::ReleaseQueue 0x00C43810, the error path of CCodaSource::CreateQueue 0x00C43EC0,
//   the inline destructor (expanded in the source destructor 0x00C3CF40; out-of-line copy 0x00C3CF30). Was the descriptive
//   stand-in CircularQueue::Release.
// Callees: CCodaBufferQueue::Flush 0x00C443D0, CodaFree 0x00C3C370 (one block holds the buffers and play times; Create 0x00C44360
//   allocates it).
// Shape: the three zero stores are immediates after the free's `add esp,4`.
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"
#include "engine/CodaMemory.h"   // 0x00C3C370 CodaFree (the GameCODA SDK Memory.obj name the target row defines; C linkage)

void CCodaBufferQueue::Release()
{
    if (m_nBuffers) {
        Flush();
        CodaFree(m_ppBuffer);
        m_ppBuffer = 0;
        m_pPlayTime = 0;
        m_nBuffers = 0;
    }
}
