// CCodaBufferQueue::Create(unsigned int nBuffers) -- allocate and zero one block for nBuffers slots (a 4-byte buffer pointer and an 8-byte play time each) and reset the add / play / last-buffer words (sets error -5 when out of memory)
// Leaf: ?Create@CCodaBufferQueue@@AAE_NI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C44360, 100 bytes (112 with padding); default /O2 TU, no frame, `ret 4`.
// Identity (CX1_CODAQ_1): GameCODA SDK 2.10 CODAApi.lib CodaBufferQueue.obj ?Create@CCodaBufferQueue@@AAE_NI@Z (strong, private,
//   100 bytes) is byte-identical to retail with its relocations masked (_CodaMalloc, the CODA context, CCodaContext::SetError).
//   One source (the SDK): descriptive_names line. Its only caller is CCodaSource::CreateQueue 0x00C43EC0. Was the descriptive
//   stand-in CircularQueue::Allocate (the catalog row "CTCHeroStats::AllocateEventData" is propagated).
// Callees: CodaMalloc 0x00C3C360 (engine/CodaMemory.h), CCodaContext::SetError 0x00C3D090 on the context 0x0143BB58 (this row's
//   landed global spelling g_ErrorState kept).
// Shape: `size = count * 12` (`lea ebx,[ebp+ebp*2] ; shl ebx,2`) is computed once and reused for the memset
// (`rep stosd` + `rep stosb`); the data pointer is stored before its null test; the second pointer is
// `buffers + count` pointers (the times); the zero register from the null test feeds the three cursor stores.
// Model: engine/CCodaBufferQueue.h with the add-only opt-in FABLE_RETAIL_CCODABUFFERQUEUE_SDK (declares the member).
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#include "engine/CCodaBufferQueue.h"
#include "engine/CodaMemory.h"   // 0x00C3C360 CodaMalloc (C linkage)

class CCodaContext { public:
    void SetError(int a0);   // 0x00C3D090 (Ego_r.pdb ?SetError@CCodaContext@@QAEXH@Z)
};
struct CErrorState {
};

extern CErrorState g_ErrorState;                     // 0x0143BB58

extern "C" void* __cdecl memset(void* dst, int value, unsigned int size);
#pragma intrinsic(memset)

bool CCodaBufferQueue::Create(unsigned int nBuffers)
{
    unsigned int size = nBuffers * 12;
    m_ppBuffer = (CSalBuffer**)CodaMalloc(size);
    if (m_ppBuffer == 0) {
        ((CCodaContext*)&g_ErrorState)->SetError(-5);
        return false;
    }
    m_pPlayTime = (CREFTIME*)(m_ppBuffer + nBuffers);
    memset(m_ppBuffer, 0, size);
    m_nBuffers = nBuffers;
    m_nAdd = 0;
    m_nPlay = 0;
    m_hLastBuffer = 0;
    return true;
}
