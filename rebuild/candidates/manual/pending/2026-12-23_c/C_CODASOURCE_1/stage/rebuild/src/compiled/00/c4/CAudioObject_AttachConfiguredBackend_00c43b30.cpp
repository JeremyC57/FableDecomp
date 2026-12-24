// CCodaSource::AllocateVoice(pBuffer, ffSystem, HWCaps, SWCaps, ppVoice) -- get a voice for the source from the SAL context: a hardware voice when the
//   hardware record covers the source's caps and the buffer's format, else a software voice; a voice for a source with a buffer is bound at once
// Leaf: ?AllocateVoice@CCodaSource@@IAEHPBVCSalBuffer@@IABU_CVOICECAPS@@1PAPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43B30, 505 bytes, thiscall `ret 14h`. Returns 0 or the error (-14 buffer type, -9 no free voice, -11 no voice).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj ?AllocateVoice@CCodaSource@@IAEPAVCSalVoice@@PBVCSalBuffer@@IABU_CVOICECAPS@@1@Z (one source,
//   descriptive_names line). The SDK's function returns the voice and sets the error itself; the native fork returns the error and has one parameter
//   more, as its callers show (slot 8 of both sources, 0x00C448A0 and 0x00C418C0), so the end of the mangled name is ours.
// Callees: CSalBufferBase::GetDesc 0x00C3C4A0, CCodaSource::Is3D (slot 1), CSalContext::AllocateHw3DVoice 0x00C4D4B0, AllocateHw2DStreamVoice (slot 2,
//   0x00C3E330), AllocateHw2DVoice 0x00C4D440, AllocateSw3DVoice 0x00C4D5F0, AllocateSw2DVoice 0x00C4D520, ReleaseVoice 0x00C4D070; CSalVoice::SetBuffer
//   (slot 3).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALCONTEXT_ALLOCATE
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
#define FABLE_RETAIL_CSALBUFFERBASE_ISUSED
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#include "engine/CCodaSource.h"
#include "engine/CCodaContext.h"
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"
#include "engine/CodaCaps.h"

int CCodaSource::AllocateVoice(const CSalBuffer* pBuffer, unsigned int ffSystem, const _CVOICECAPS& HWCaps, const _CVOICECAPS& SWCaps, CSalVoice** ppVoice)
{
    *ppVoice = 0;
    unsigned int ffMissing = m_ffCaps & ~HWCaps.ffCaps;
    bool remote = pBuffer && pBuffer->IsRemote();
    if (remote && ffMissing)
        return -14;
    bool software = ffMissing != 0
        || (pBuffer && (((ffSystem & 8) && !pBuffer->IsRemote() && !(ffSystem & 0x10))
                        || (pBuffer->GetDesc().ffFormat & ~HWCaps.ffFormats)));
    CSalPlatform& sal = CODA.GetSal();
    CSalVoice* pVoice;
    if (!software) {
        if (HWCaps.nFreeVoices) {
            int error;
            if (Is3D())
                error = sal.AllocateHw3DVoice(this, &pVoice);
            else if (pBuffer->IsRemote() && pBuffer->IsStreaming()
                     && (pBuffer->GetDesc().ffFormat == 1 || pBuffer->GetDesc().ffFormat == 0x40))
                error = sal.AllocateHw2DStreamVoice(this, &pVoice);
            else
                error = sal.AllocateHw2DVoice(this, &pVoice);
            if (error)
                return error;
            if (m_pBuffer || m_Queue.IsCreated()) {
                error = pVoice->SetBuffer(this);
                if (error) {
                    sal.ReleaseVoice(pVoice);
                    return error;
                }
            }
            *ppVoice = pVoice;
            return 0;
        }
        if (remote)
            return HWCaps.nVoices ? -9 : -11;
    }
    if (SWCaps.nFreeVoices) {
        int error;
        if (Is3D())
            error = sal.AllocateSw3DVoice(this, &pVoice);
        else
            error = sal.AllocateSw2DVoice(this, &pVoice);
        if (error)
            return error;
        if (m_pBuffer || m_Queue.IsCreated()) {
            error = pVoice->SetBuffer(this);
            if (error) {
                sal.ReleaseVoice(pVoice);
                return error;
            }
        }
        *ppVoice = pVoice;
        return 0;
    }
    return SWCaps.nVoices ? -9 : -11;
}
