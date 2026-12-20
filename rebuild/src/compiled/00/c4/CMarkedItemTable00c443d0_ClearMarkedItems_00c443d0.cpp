// CCodaBufferQueue::Flush() -- release every queued buffer (publishing it as the last buffer first), clear its slot and play time, then reset the add / play words, the queue format and the last buffer
// Leaf: ?Flush@CCodaBufferQueue@@AAEXXZ
// Vendor naming V2 (plan phase 1, one address, one name): 0x00C3C5F0 ?Release@CReferenceLease@@QAEXXZ (was ?ReleaseMark@CMarkedEntry@@QAEXXZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C443D0, length 83 bytes (the 96-byte catalog row ends in int3 padding).
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?Flush@CCodaBufferQueue@@AAEXXZ (strong, private,
//   86 bytes) has the same structure (the loop releasing each buffer through CCodaRefCounter::DecRefCount, then the resets) but the
//   bytes differ (39 positions): structure matches SDK, bytes differ (native fork, like RemoveBuffer 0x00C44270 / AddBuffer
//   0x00C44460). SDK name, descriptive_names line. Callers CCodaSource::FlushQueue 0x00C437C0 / ReleaseQueue 0x00C43810 and
//   CCodaBufferQueue::Release 0x00C44550, which bound the stand-in ?Clear@CircularQueue@@QAEXXZ while this row defined the made-up
//   ?ClearMarkedItems@CMarkedItemTable_00c443d0@@QAEXXZ (manifest "CTCInventory::ClearMarkedItems" propagated).
// Callees: the buffer's release 0x00C3C5F0 (`if (m_marks) --m_marks;`; CCodaRefCounter::DecRefCount since CX1_CODAREF_1; was the stand-in CReferenceLease::Release).
// Shape: the slot is indexed at every use (`m_ppBuffer[i]`): VC CSEs the slot address into eax (`lea eax,[eax+edi*4]`) and
//        re-reads it for the call after the m_hLastBuffer store; the play time is cleared by ONE __int64 store.
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CSalBuffer.h"     // CCodaRefCounter::DecRefCount / IncRefCount (CX1_CODAREF_1)

void CCodaBufferQueue::Flush()
{
    for (unsigned int i = 0; i < m_nBuffers; ++i) {
        if (m_ppBuffer[i] != 0) {
            m_hLastBuffer = m_ppBuffer[i];
            m_ppBuffer[i]->DecRefCount();
            m_ppBuffer[i] = 0;
            m_pPlayTime[i] = 0;
        }
    }
    m_nAdd = 0;
    m_nPlay = 0;
    m_Format.ffFormat = 0;
    m_Format.nChannels = 0;
    m_Format.nSamplesPerSec = 0;
    m_hLastBuffer = 0;
}
