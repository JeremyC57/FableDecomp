// CCodaSource::CanAcquireVoice(pBuffer, ffSystem, HWCaps, SWCaps) -- whether the source could get a voice for the buffer: a free hardware voice when the
//   hardware record covers the source's caps and the buffer's format, else a free software voice; a remote buffer without hardware caps sets error -14
// Leaf: ?CanAcquireVoice@CCodaSource@@QAE_NPBVCSalBuffer@@IABU_CVOICECAPS@@1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43390, 144 bytes, thiscall `ret 10h`, returns bool. Only caller: CCodaSource::CanPlay 0x00C43910.
// Name: class and types as in CCodaSource::AllocateVoice 0x00C43B30, which makes the same tests and then takes the voice (GameCODA SDK 2.10). The SDK has no such
//   function, so the function name is descriptive (descriptive_names line).
// Callees: CSalBufferBase::GetDesc 0x00C3C4A0, CCodaContext::SetError 0x00C3D090.
// Shape: `remote` is set in both arms; the late refusal of a remote buffer sets no error; the software test is written with two returns (`return x != 0` adds
//   two bytes).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
#define FABLE_RETAIL_CCODASOURCE_CANPLAY
#include "engine/CCodaSource.h"
#include "engine/CCodaContext.h"
#include "engine/CSalBuffer.h"
#include "engine/CodaCaps.h"

bool CCodaSource::CanAcquireVoice(const CSalBuffer* pBuffer, unsigned int ffSystem, const _CVOICECAPS& HWCaps, const _CVOICECAPS& SWCaps)
{
    unsigned int ffMissing = m_ffCaps & ~HWCaps.ffCaps;
    bool remote;
    if (pBuffer && pBuffer->IsRemote()) {
        remote = true;
        if (ffMissing) {
            CODA.SetError(-14);
            return false;
        }
    } else
        remote = false;
    if (!ffMissing) {
        bool ok = true;
        if (pBuffer) {
            if ((ffSystem & 8) && !pBuffer->IsRemote() && !(ffSystem & 0x10))
                ok = false;
            else if (pBuffer->GetDesc().ffFormat & ~HWCaps.ffFormats)
                ok = false;
        }
        if (ok) {
            if (HWCaps.nFreeVoices)
                return true;
            if (remote)
                return false;
        }
    }
    if (SWCaps.nFreeVoices)
        return true;
    return false;
}
