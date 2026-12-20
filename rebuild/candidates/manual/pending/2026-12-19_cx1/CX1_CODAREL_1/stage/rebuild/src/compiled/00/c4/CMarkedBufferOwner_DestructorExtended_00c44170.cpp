// CCodaSource::Release() -- release a created source: drop the play callback, release its buffer queue, stop it (SetNotPlaying), drop its
//   buffer reference (releasing a voice that refuses to unbind), release its voice to the SAL context and reset the caps; then, for a
//   source with EAX caps (0x2000), remove its EAX buffer from the listener and free its EAX source memory
// Leaf: ?Release@CCodaSource@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C44170, 182 bytes, thiscall, plain `ret`; CCodaSource vtable 0x012B5A88 slot 4.
// Names (CX1 CX1_CODAREL_1): GameCODA SDK 2.10 CODAApi.lib CodaSource.obj ?Release@CCodaSource@@UAEXXZ (nodup, 186 bytes; native fork,
//   182 bytes): SDK name, one source (descriptive_names line). Was ?Close@CMarkedBufferOwner@@UAEXXZ on a row-local model; the vtable
//   binder 0x00C3CF40 already binds ?Release@CCodaSource@@UAEXXZ here (CX1_CODASRC_1 LEFT slot 4, closed by this kit).
// Callees: SetNotPlaying 0x00C436C0 (was the cast to ?Cleanup@CMarkedBufferOwner@@QAEXXZ), CSalContext::ReleaseVoice 0x00C4D070 on
//   CODA.GetSal() (was ?Release@CResourceManager@@QAEXPAUCResourceLink@@@Z).
// Data: CODA.GetSal() loads CODA + 4 (0x0143BB5C) in place of the alias ?gResourceManager@@3PAUCResourceManager@@A, and CODA.GetEAX()
//   loads CODA + 0x18 (0x0143BB70) in place of the alias ?gRegistrationContext@@3PAUCRegistrationContext@@A: spelling and addend change
//   together (DATA_ADDEND.tsv; staged as a replace owner, proven by gate step 7d).
// Model: engine/CCodaSource.h (friend access to CCodaEAX through FABLE_RETAIL_CCODAEAX_SOURCE_FRIEND, landed with CX1_CODASNPHDR_1).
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
#define FABLE_RETAIL_CEAXLISTENER_REMOVESOURCE
#define FABLE_RETAIL_CCODAEAX_SOURCE_FRIEND
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#include "engine/CCodaSource.h"
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"
#include "engine/CodaMemory.h"

void CCodaSource::Release()
{
    if (IsCreated()) {
        m_pfnPlayCallback = 0;
        if (m_Queue.IsCreated())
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
        if (m_pVoice) {
            CODA.GetSal().ReleaseVoice(m_pVoice);
            m_pVoice = 0;
        }
        m_ffCaps = (unsigned int)-1;
    }
    if (m_ffCaps & 0x2000) {
        if (CODA.GetEAX())
            CODA.GetEAX()->m_pEAXListener->RemoveSource(m_pEAXBuffer);
        if (m_pEAXSource) {
            CodaFree(m_pEAXSource);
            m_pEAXSource = 0;
        }
    }
}
