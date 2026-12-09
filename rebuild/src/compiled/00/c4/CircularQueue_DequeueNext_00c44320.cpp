// CCodaBufferQueue::Advance() -- release the buffer in the play slot when there is one, advance the play index with wrap-around at the
//   buffer count, and return the play index
// Leaf: ?Advance@CCodaBufferQueue@@QAEIXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44320, 50 bytes, thiscall, plain `ret`. Callers 0x00C5B3B6 (CSalSwBaseVoice::SetNextPlayBuffer)
//   and 0x00C731A2 (the OpenAL stream update 0x00C73050).
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib Release CodaBufferQueue.obj; its release body is byte-identical to retail, 50 bytes, with the
//   callee relocation masked); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it. Was the style stand-in
//   CircularQueue::DequeueNext (NFB19 queue, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CCodaBufferQueue.h (existing opt-in FABLE_RETAIL_CSALSW_UPDATE_PASS30 declares Advance; m_ppBuffer +0, m_nBuffers +8,
//   m_nPlay +0x10).
// Callee: the slot release 0x00C44270 is CCodaBufferQueue::RemoveBuffer (R-NFB19-1; NFB19 rmbuf respells it and this call together:
//   the stand-in CircularQueue cast of the queue run is gone; opt-in FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER declares it).
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER
#include "engine/CCodaBufferQueue.h"

unsigned int CCodaBufferQueue::Advance()
{
    if (m_ppBuffer[m_nPlay] != 0) {
        RemoveBuffer(m_nPlay);
        if (m_nBuffers == ++m_nPlay)
            m_nPlay = 0;
    }
    return m_nPlay;
}
