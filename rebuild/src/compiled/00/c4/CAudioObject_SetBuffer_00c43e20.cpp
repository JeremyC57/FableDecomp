// CCodaSource::SetBuffer(CSalBuffer* pBuffer) -- make a buffer the source's single current buffer: release any queue, stop the source,
//   refuse a buffer it cannot play, then (when it changes) take a use and a reference of the new buffer, drop the old one's reference
//   and store the new one (+0x78); a voice that cannot rebind to the source is released to the SAL context
// Leaf: ?SetBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C43E20, 153 bytes (+ int3 padding), thiscall `ret 4`, returns bool.
// Names (CX1 CX1_CODASNP_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib CodaSource.obj
//   ?SetBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@@Z (nodup, 170 bytes). Native fork: the same calls in the same order through CanPlayBuffer,
//   Use, IncRefCount and DecRefCount, but retail passes the bare buffer to the reference counter (CODAREF_1's CCodaRefCounter : CCodaObject
//   shape) and, when the voice refuses the buffer (voice slot 3), releases the voice to the SAL context (ReleaseVoice, m_pVoice = 0) where
//   the SDK drops the reference and sets the error. Was ?SetBuffer@CAudioObject@@QAE_NPAUCSoundBuffer@@@Z on a row-local model.
// Callees: ReleaseQueue 0x00C43810, SetNotPlaying 0x00C436C0, CanPlayBuffer 0x00C43D30, CSalBuffer::Use 0x00C3C750 (SDK spelling; the
//   address still holds the made-up self ?CreateHardwareBuffer@CSoundBuffer_00c3c750, the Use port is the next kit), CCodaRefCounter::
//   IncRefCount 0x00C3C5D0 / DecRefCount 0x00C3C5F0, CCodaContext::SetError 0x00C3D090 on CODA, CSalContext::ReleaseVoice 0x00C4D070.
// Data: CODA (0x0143BB58) for the error latch (was ?g_audioSystem@@3VCAudioSystem@@A, same address); CODA.GetSal() loads CODA + 4
//   (0x0143BB5C) in place of ?g_pVoiceManager@@3PAVCVoiceManager@@A: spelling and addend change together (DATA_ADDEND.tsv; staged as a
//   replace owner, proven by gate step 7d).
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
#define FABLE_RETAIL_CSALBUFFER_USE_PORT30
#include "engine/CCodaSource.h"
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"

bool CCodaSource::SetBuffer(CSalBuffer* pBuffer)
{
    if (m_Queue.IsCreated())
        ReleaseQueue();
    SetNotPlaying();
    if (pBuffer && !CanPlayBuffer(pBuffer))
        return false;
    if (m_pBuffer != pBuffer) {
        if (pBuffer) {
            int result = pBuffer->Use();
            if (result < 0) {
                CODA.SetError(result);
                return false;
            }
            if (!pBuffer->IncRefCount())
                return false;
        }
        if (m_pBuffer)
            m_pBuffer->DecRefCount();
        m_pBuffer = pBuffer;
        if (m_pVoice && m_pVoice->SetBuffer(this)) {
            CODA.GetSal().ReleaseVoice(m_pVoice);
            m_pVoice = 0;
        }
    }
    return true;
}
