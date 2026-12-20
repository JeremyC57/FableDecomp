// CCodaSource::CreateQueue(unsigned int nBuffers, callback, unsigned int nData) -- release any existing queue, stop the source, drop its current buffer (releasing a voice that refuses to rebind), create the +0x54 buffer queue for nBuffers buffers, rebind the voice, then store the queue callback and its data
// Leaf: ?CreateQueue@CCodaSource@@QAE_NIP6GXPAXPBU_CQUEUEDESC@@I@ZI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43EC0, 179 bytes, thiscall `ret 0Ch`, returns bool.
// Identity (CX1_CODASRCQ_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?CreateQueue@CCodaSource@@QAE_NIP6GXPAXPBU_CQUEUEDESC@@I@ZI@Z
//   (183 bytes) has the same structure and call sequence, but the bytes differ (native fork): SDK name, descriptive_names line.
// Binder retype (CX1_CODASNP_1, no casts): SetNotPlaying 0x00C436C0 (was the cast to ?Cleanup@CMarkedBufferOwner@@QAEXXZ), the voice's
//   SetBuffer (CSalVoice slot 3; was a row-local CResourceLink view), CSalContext::ReleaseVoice 0x00C4D070 on CODA.GetSal() (was
//   ?Release@CResourceManager), CCodaContext::SetError 0x00C3D090 on CODA.
// Data: CODA (0x0143BB58; was ?gErrorState@@3UCErrorState@@A, same address); CODA.GetSal() loads CODA + 4 (0x0143BB5C) in place of the
//   alias spelling ?gResourceManager@@3PAUCResourceManager@@A: spelling and addend change together (DATA_ADDEND.tsv; staged as a replace
//   owner, proven by gate step 7d).
// Model: engine/CCodaSource.h (m_pVoice +0x50, m_Queue +0x54, m_pBuffer +0x78, m_pfnQueueCallback +0xD4, m_QueueData +0xD8).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_QUEUE_API
#define FABLE_RETAIL_CCODABUFFERQUEUE_SDK
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#include "engine/CCodaSource.h"
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"

bool CCodaSource::CreateQueue(unsigned int nBuffers, void (FABLE_STDCALL *pfnCallback)(void*, const _CQUEUEDESC*, unsigned int), unsigned int nData)
{
    if (m_Queue.m_nBuffers)
        ReleaseQueue();
    SetNotPlaying();
    if (m_pBuffer) {
        m_pBuffer->DecRefCount();
        m_pBuffer = 0;
        if (m_pVoice && m_pVoice->SetBuffer(this)) {
            CODA.GetSal().ReleaseVoice(m_pVoice);
            m_pVoice = 0;
        }
    }
    if (!m_Queue.Create(nBuffers))
        return false;
    if (m_pVoice) {
        int error = m_pVoice->SetBuffer(this);
        if (error) {
            m_Queue.Release();
            CODA.SetError(error);
            return false;
        }
    }
    m_pfnQueueCallback = pfnCallback;
    m_QueueData = nData;
    return true;
}
