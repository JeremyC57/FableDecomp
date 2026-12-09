// CSalSw2DVoice::InitParams(const CCodaSource* pcSource, const CODASOURCE& rParams) -- slot 22 of the GameCODA 2D software voice vtable:
//   the base update mask, plus 0x1000 for a stereo-filter source and the low-pass / EQ bits (0x80 / 0x100) when the source parameters or
//   the 2D parameters carry that filter; both voice filters lose their history
// Leaf: ?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5C2D0, 140 bytes, thiscall `ret 8`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSw2DVoice.obj defines ?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z,
//   protected virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB24
//   runs/initp/evidence/SDKCMP.txt): SDK COMDAT of the same length (140 bytes, 50 instructions), no structural difference; 3
//   instructions differ in a displacement only (the Is3D slot +0x04 v SDK +0x2C; m_Filter +0xDC / +0x100 v SDK +0xD4 / +0xF8). Was the
//   stand-in ?SetParameters@CSoftwareStreamVoice@@UAEKPAVCCodaBuffer@@PBUSVoiceDesc@@@Z (NFB24 run initp, SalSw wave).
// Identity: slot 22 (+0x58) of the 2D voice vtable 0x012B5D70 (data reference 0x012B5DC8 only); no code reference, no binding as a target.
//   The 2D identity of that vtable: its constructor 0x00C3F760 is bound as ??0CSalSw2DVoice@@QAE@XZ by the landed 0x00C3F800.
// Model: engine/CSalSw2DVoice.h (opt-in FABLE_RETAIL_CSALSW2D_INITPARAMS): m_Filter +0xDC; the source's m_ffStatus +0x10 (bit 0x10000 =
//   IsStereoFilter, a byte test at +0x12), CCoda2DSource::m_2D +0xFC (pStereoLPFilter +0x14, pStereoEQFilter +0x18).
// Callees: the source's virtual slot 1 Is3D (CCodaSource::Get2D in line: `neg al ; sbb eax,eax ; not eax ; and eax,esi ; add eax,0FCh`
//   is `&(Is3D() ? 0 : p2D)->m_2D`, homed in the dead pcSource slot); CSalSwBaseVoice::InitParams 0x00C5BD00 (qualified, direct;
//   respelt in this run); CSalSwFilter::ClearHistory 0x00C6B720 (x2).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
#define FABLE_RETAIL_CCODACONTEXT_CREATE2D
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#include "engine/CSalSw2DVoice.h"
#include "engine/CCodaSource.h"
#include "engine/CCoda2DSource.h"

unsigned int CSalSw2DVoice::InitParams(const CCodaSource* pcSource, const CODASOURCE& rParams)
{
    const CODA2DSOURCE& r2DParams = pcSource->Get2D()->Get2DParams();
    unsigned int ffUpdate = CSalSwBaseVoice::InitParams(pcSource, rParams);
    if (pcSource->IsStereoFilter())
        ffUpdate |= 0x1000;
    if (rParams.pLPFilter || r2DParams.pStereoLPFilter)
        ffUpdate |= 0x80;
    if (rParams.pEQFilter || r2DParams.pStereoEQFilter)
        ffUpdate |= 0x100;
    m_Filter[0].ClearHistory();
    m_Filter[1].ClearHistory();
    return ffUpdate;
}
