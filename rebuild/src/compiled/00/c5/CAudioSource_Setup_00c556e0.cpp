// CSalSw3DVoice::Create(const CCodaSource* pSource) -- create the 3D software voice: the base voice's create, then the voice's own
//   128-frame mix buffer (m_FrameBuffer +0x1F0) over the shared scratch block 0x0143BCB0 becomes the mix buffer (m_pMixBuffer +0xD8), then
//   Initialize with the 3D source's HRTF mode; 0, -5 when Initialize fails, or the base's negative result
// Leaf: ?Create@CSalSw3DVoice@@UAEHPBVCCodaSource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C556E0, 99 bytes, thiscall `ret 4`.
// Name (two sources): (1) GameCODA 2.10 SDK CODAApi.lib Release/SalSw3DVoice.obj defines ?Create@CSalSw3DVoice@@UAEHPBVCCodaSource@@@Z,
//   99 bytes (= retail), relocations CSalSwBaseVoice::Create, l_frameBuffer, CSalSwBuffer::Create, ?Initialize@CSalSw3DVoice (retail's
//   0x00C5A1D0, 0x0143BCB0, 0x00C5CE00, 0x00C55680); (2) retail vftable 0x012B8AE0 (CSalSw3DVoice, constructor 0x00C555E0) slot 1.
//   Was the stand-in ?Setup@CAudioSource@@UAEJPAUCVoiceDesc_00c556e0@@@Z (NF444 / NF445 closure).
// Callees: l_frameBuffer 0x0143BCB0 keeps the spelling the table binds today (?g_scratchRing_0143bcb0@@3PAEA; separate naming debt);
//   every member access goes through the shared headers.
// NFB24 run createp (binder port, SalSw wave): the base create 0x00C5A1D0 now spells its GameCODA SDK self
//   ?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z (respelt in the same run) as the qualified call `CSalSwBaseVoice::Create(pSource)`;
//   the row-local CSoftwareVoice_00c5a1d0 / CVoiceDesc_00c556e0 shells are gone. The 0x0143BCB0 spelling is unchanged (its own cut).
// NFB23 run create (binder port, SalSw wave): the frame-buffer call now spells the GameCODA SDK self of 0x00C5CE00,
//   ?Create@CSalSwBuffer@@QAEXPAXIIIII@Z (engine/CSalSwBuffer.h, opt-in FABLE_RETAIL_CSALSWBUFFER_CREATE), directly on m_FrameBuffer; the
//   row-local CAudioRingBuffer shell is gone. The 0x00C5A1D0 and 0x0143BCB0 spellings are unchanged (their own cuts).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CREATE
#define FABLE_RETAIL_CCODA3DSOURCE_HRTFMODE
#define FABLE_RETAIL_CSALSWBUFFER_CREATE
#include "engine/CSalSw3DVoice.h"
#include "engine/CCoda3DSource.h"

extern unsigned char g_scratchRing_0143bcb0[];          // l_frameBuffer 0x0143BCB0

int CSalSw3DVoice::Create(const CCodaSource* pSource)
{
    int hr = CSalSwBaseVoice::Create(pSource);
    if (hr < 0)
        return hr;
    m_FrameBuffer.Create(g_scratchRing_0143bcb0, 0x80, 2, 1, 0, 0);
    m_pMixBuffer = &m_FrameBuffer;
    return Initialize(pSource->Get3D()->GetHrtfMode()) ? 0 : -5;
}
