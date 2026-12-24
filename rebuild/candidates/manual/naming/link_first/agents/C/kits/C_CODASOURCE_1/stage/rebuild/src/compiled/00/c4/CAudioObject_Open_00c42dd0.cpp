// CCodaSource::Create(unsigned int ffCaps) -- reset the source: keep the caps, clear buffer, callbacks, voice and parameters (gain and pitch 1.0)
//   and take the context's play callback; a source with EAX caps (0x2000) also gets its EAX record and its EAX buffer. False when one of these fails
// Leaf: ?Create@CCodaSource@@UAE_NI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C42DD0, 373 bytes, thiscall `ret 4`, EH frame (handler 0x0121531B; state 0 is the `new CEAXBuffer` block, whose
//   unwind frees the memory through 0x00C33100). Slot 3 of the CCodaSource vftable 0x012B5A88.
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line). The SDK body is 311 bytes and makes the same calls in the same
//   order; the native fork checks the EAX context first, allocates the buffer from the CODA heap and has the EH frame.
// Callees: CCodaContext::GetPlayCallback 0x00C3D2D0, CCodaContext::CreateEAX 0x00C3DF10, CodaMalloc 0x00C3C360, CEAXBuffer::CEAXBuffer 0x00C61610.
// Shape: the clear is the memset intrinsic, then the store of the first word through the same register; the caps are read back into a local after it
//   (testing m_ffCaps in the `if` puts 1.0f into eax and the load after the stores).
#include <string.h>
#pragma intrinsic(memset)
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CCODACONTEXT_ENVIRONMENTS
#define FABLE_RETAIL_CCODACONTEXT_PLAYCALLBACK
#define FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY
#define FABLE_RETAIL_CCODAEAX_GETEAXLISTENER
#define FABLE_RETAIL_CEAXBUFFER_CTOR_PASS23
#include "engine/CCodaSource.h"
#include "engine/CSalPlatform.h"
#include "engine/CCodaEAX.h"
#include "engine/CEAXBuffer.h"
#include "engine/CodaMemory.h"

bool CCodaSource::Create(unsigned int ffCaps)
{
    m_ffCaps = ffCaps;
    m_pBuffer = 0;
    m_pfnQueueCallback = 0;
    m_QueueData = 0;
    CODA.GetPlayCallback(&m_pfnPlayCallback, &m_PlayCallbackData);
    m_pfnBufferCallback = 0;
    m_pfnPreMixCallback = 0;
    m_pVoice = 0;
    memset(&m_Params, 0, sizeof(m_Params));
    m_Params.ffUpdate = 0;
    unsigned int ffSourceCaps = m_ffCaps;
    m_Params.iLevel = 0;
    m_Params.fGain = 1.0f;
    m_Params.fPitch = 1.0f;
    m_ffStatus = 0x100000;
    m_cbPlayCursor = 0;
    if (ffSourceCaps & 0x2000) {
        m_ffStatus = 0x120000;
        if (CODA.GetEAX() == 0 && CODA.CreateEAX() == 0)
            return false;
        m_pEAXSource = (EAXSOURCE_tag*)CodaMalloc(sizeof(EAXSOURCE_tag));
        if (m_pEAXSource == 0)
            return false;
        _CHANGES* pChanges;
        m_pEAXBuffer = new CEAXBuffer(CODA.GetEAX()->GetEAXListener(), 0, 0, (EAXVERSION)1, &pChanges);
        if (m_pEAXBuffer == 0)
            return false;
        memset(m_pEAXSource, 0, sizeof(EAXSOURCE_tag));
        m_pEAXSource->lpEAXBuffer = m_pEAXBuffer;
        m_pEAXSource->CODA_hSource = this;
    }
    return true;
}
