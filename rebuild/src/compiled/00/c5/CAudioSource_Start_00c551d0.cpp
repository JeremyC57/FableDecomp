// CSalSw3DVoice::InitParams(const CCodaSource* pcSource, const CODASOURCE& rParams) -- slot 22 of the GameCODA 3D software voice vtable:
//   the base update mask with the 3D update bits (0x1BF8000), unit MacroFX gains unless the source's caps keep MacroFX (0x800000), the
//   low-pass bit 0x80 or else the EQ bit 0x100 when the parameters carry that filter; the renderer, both voice filters and the direct /
//   environment IIR filters lose their history
// Leaf: ?InitParams@CSalSw3DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C551D0, 153 bytes, thiscall `ret 8`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSw3DVoice.obj defines ?InitParams@CSalSw3DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z,
//   protected virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB24
//   runs/initp/evidence/SDKCMP.txt): SDK COMDAT of the same length (153 bytes, 47 instructions), no structural difference; 8
//   instructions differ in a displacement only (the Is3D slot +0x04 v SDK +0x2C and the member offsets, each 0x88 above the SDK's past
//   the history array, 8 below it). Was the stand-in ?Start@CAudioSource@@QAEKPAUCSoundDesc@@PAUCPlayParams@@@Z (NFB24 run initp).
// Identity: slot 22 (+0x58) of the 3D voice vtable 0x012B8AE0 (data reference 0x012B8B38 only); no code reference, no binding as a target.
// Model: engine/CSalSw3DVoice.h (existing opt-in FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES declares the override): m_Filter +0xDC,
//   m_fMacroFXGain +0x218, m_pRender +0x220, m_filterDirect +0x224, m_filterEnvironment +0x230.
// Callees: the source's virtual slot 1 Is3D, result unused (the SDK body has the same lone virtual call: the remains of an in-line
//   Get3D whose pointer is never read); CSalSwBaseVoice::InitParams 0x00C5BD00 (qualified, direct; respelt in this run);
//   CSalRender::ClearFilterHistory (m_pRender slot 1); CSalSwFilter::ClearHistory 0x00C6B720 (x2); CSalIIRFilter::Clear in line (x2,
//   opt-in FABLE_RETAIL_CSALIIRFILTER_INLINE_CLEAR). The tail from the renderer call on is the landed 0x00C55030's body in line.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALIIRFILTER_INLINE_CLEAR
#include "engine/CSalSw3DVoice.h"
#include "engine/CCodaSource.h"
#include "engine/CSalRender.h"

unsigned int CSalSw3DVoice::InitParams(const CCodaSource* pcSource, const CODASOURCE& rParams)
{
    pcSource->Is3D();
    unsigned int ffUpdate = CSalSwBaseVoice::InitParams(pcSource, rParams) | 0x1BF8000;
    if (!(pcSource->GetCaps() & 0x800000)) {
        m_fMacroFXGain[0] = 1.0f;
        m_fMacroFXGain[1] = 1.0f;
        ffUpdate &= ~0x800000;
    }
    if (rParams.pLPFilter)
        ffUpdate |= 0x80;
    else if (rParams.pEQFilter)
        ffUpdate |= 0x100;
    m_pRender->ClearFilterHistory();
    m_Filter[0].ClearHistory();
    m_Filter[1].ClearHistory();
    m_filterDirect.Clear();
    m_filterEnvironment.Clear();
    return ffUpdate;
}
