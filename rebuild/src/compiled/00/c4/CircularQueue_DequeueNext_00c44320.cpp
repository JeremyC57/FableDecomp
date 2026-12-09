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
// Callee kept on its landed spelling: the slot release 0x00C44270 is still the stand-in CircularQueue::DequeueItem (its SDK name
//   CCodaBufferQueue::RemoveBuffer waits on ruling R-NFB19-1: the native body calls a different ref-count helper than SDK 2.10). The call goes
//   through a cast of `this` to that stand-in (same object, same layout), so the self respell leaves 0x00C44270's spelling untouched.
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CCodaBufferQueue.h"

class CircularQueue {                                   // landed stand-in of CCodaBufferQueue (0x00C44270's self)
public:
    bool DequeueItem(unsigned long index);              // 0x00C44270
};

unsigned int CCodaBufferQueue::Advance()
{
    if (m_ppBuffer[m_nPlay] != 0) {
        reinterpret_cast<CircularQueue*>(this)->DequeueItem(m_nPlay);
        if (m_nBuffers == ++m_nPlay)
            m_nPlay = 0;
    }
    return m_nPlay;
}
