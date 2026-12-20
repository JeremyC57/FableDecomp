// CCodaBufferQueue::RemoveBuffer(unsigned int nBuffer) -- empty one slot: remember its buffer as the last one, release the buffer, clear the slot and its
//   64-bit play time; false when the slot was already empty
// Leaf: ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44270, 73 bytes, thiscall `ret 4`, returns bool (`xor al,al` / `mov al,1`). Landed callers: 0x00C44320
//   (CCodaBufferQueue::Advance). The other retail call, 0x00C35A6C, is in the unlanded 0x00C35A60 (0x00C35A10 ends at 0x00C35A5D).
// Name: R-NFB19-1 (coordinator, 2026-12-09), best-evidence name: GameCODA SDK 2.10 CodaBufferQueue.obj ?RemoveBuffer@CCodaBufferQueue@@QAE_NI@Z.
//   Structure, size and caller set are the SDK's; the one difference is the ref-count release, which the native fork does through the
//   buffer-level helper 0x00C3C5F0 (called on the buffer itself) where the SDK calls the inline CCodaRefCounter::DecRefCount on +0x0C.
//   descriptive_names basis `one-source:gamecoda-sdk (native fork; ref-count release through 0x00C3C5F0)`. No PDB set names it. Was the style
//   stand-in CircularQueue::DequeueItem (NFB19 rmbuf, PRIORITY nfb6).
// Model: engine/CCodaBufferQueue.h, add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER (declares RemoveBuffer): m_ppBuffer +0x00,
//   m_pPlayTime +0x04, m_hLastBuffer +0x14.
// Callee: 0x00C3C5F0 CCodaRefCounter::DecRefCount on the slot's buffer (CX1_CODAREF_1: Fable's counter is a CCodaObject-derived single
//   base of the buffer, so the call takes the buffer itself; was the stand-in ?Release@CReferenceLease@@QAEXXZ through a cast).
// Shape: the early `return false` keeps the fail block first; the slot is re-read for the last-buffer store and again for the release
//   (three separate `m_ppBuffer[nBuffer]` reads -- a named slot reference keeps the scaled index in ebx instead).
#define FABLE_RETAIL_CCODABUFFERQUEUE_REMOVEBUFFER
#include "engine/CCodaBufferQueue.h"
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"     // CCodaRefCounter::DecRefCount / IncRefCount (CX1_CODAREF_1)

bool CCodaBufferQueue::RemoveBuffer(unsigned int nBuffer)
{
    if (m_ppBuffer[nBuffer] == 0)
        return false;
    m_hLastBuffer = m_ppBuffer[nBuffer];
    m_ppBuffer[nBuffer]->DecRefCount();
    m_ppBuffer[nBuffer] = 0;
    m_pPlayTime[nBuffer] = 0;
    return true;
}
