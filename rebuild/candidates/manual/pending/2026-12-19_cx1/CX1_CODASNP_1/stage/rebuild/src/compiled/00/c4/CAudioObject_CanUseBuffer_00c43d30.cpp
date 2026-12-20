// CCodaSource::CanPlayRemote() / CCodaSource::CanPlayBuffer(CSalBuffer* pBuffer) -- whether the source can play a buffer: a remote
//   buffer needs a non-software voice and hardware caps covering the source's caps (CanPlayRemote), a 3D source takes only mono buffers,
//   and a filtered source (stereo filter flag or an LP / EQ filter) needs a channel count that agrees with the stereo flag; a refusal
//   sets C_ERR_BUFFERTYPE (-14) on the context
// Leaf: ?CanPlayBuffer@CCodaSource@@AAE_NPAVCSalBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C43D30, 176 bytes, thiscall `ret 4`, returns bool. The unit also defines CanPlayRemote,
//   retail 0x00C43530 (61 bytes), whose row is an Option S include row of this source.
// Names (CX1 CX1_CODASNP_1): GameCODA 2.10 SDK, one source (descriptive_names lines): CODAApi.lib CodaSource.obj
//   ?CanPlayBuffer@CCodaSource@@AAE_NPAVCSalBuffer@@@Z (nodup, 176 bytes) and ?CanPlayRemote@CCodaSource@@AAE_NXZ (nodup, 61 bytes); both
//   equal retail except the vtable slot offsets of the native layout (voice IsSoftware slot 4, source Is3D slot 1). Was
//   ?CanUseBuffer@CAudioObject@@QAE_NPAUCSoundBuffer@@@Z / ?CanUseHardwareVoice@CAudioObject@@QAE_NXZ on row-local models.
// Form: as in the SDK, CanPlayRemote is a plain (strong) member of the same unit, defined first; VC7.1 /O2 (/Ob2) expands it into
//   CanPlayBuffer and still emits its out-of-line copy (retail's 0x00C43530 home, called by no one in the image). IsRemote, IsFilter and
//   IsStereoFilter are the SDK inline accessors (header opt-ins).
// Callees: CSalBufferBase::GetDesc 0x00C3C4A0 (out of line, three times; SDK spelling, already bound there), CCodaContext::SetError
//   0x00C3D090 on CODA.
// Data: g_SalCaps (0x0139C988) HW3DVoice.ffCaps (+0x20) / HW2DVoice.ffCaps (+8), was ?g_voiceCaps@@3PAUSVoiceCaps@@A at the same address
//   and addends; CODA (0x0143BB58), was ?g_audioSystem@@3VCAudioSystem@@A.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#define FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CCODAREFCOUNTER_OBJECT
#define FABLE_RETAIL_CSALBUFFERBASE_ISREMOTE
#include "engine/CCodaSource.h"
#include "engine/CSalBuffer.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"
#include "engine/CodaCaps.h"

bool CCodaSource::CanPlayRemote()
{
    if (m_pVoice && m_pVoice->IsSoftware())
        return false;
    unsigned int ffCaps = Is3D() ? g_SalCaps.HW3DVoice.ffCaps : g_SalCaps.HW2DVoice.ffCaps;
    if (m_ffCaps & ~ffCaps)
        return false;
    return true;
}

bool CCodaSource::CanPlayBuffer(CSalBuffer* pBuffer)
{
    bool ok = true;
    if (pBuffer->IsRemote() && !CanPlayRemote())
        ok = false;
    else if (Is3D() && pBuffer->GetDesc().nChannels > 1)
        ok = false;
    else if (IsFilter()) {
        if (pBuffer->GetDesc().nChannels == 1 && IsStereoFilter())
            ok = false;
        else if (pBuffer->GetDesc().nChannels > 1 && !IsStereoFilter())
            ok = false;
    }
    if (!ok) {
        CODA.SetError(-14);
        return false;
    }
    return true;
}
