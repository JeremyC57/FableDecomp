// CSalSwBaseVoice::Create(const CCodaSource* pcSource) -- slot 1 of the GameCODA software voice vtables: reset the sample-rate
//   converter (rate 0x1000 = 1.0 in 20.12, count 0) and the mix-buffer pointer, then the base Create
// Leaf: ?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C5A1D0, 29 bytes, thiscall; ends in `jmp 0x00C596E0`.
// Name: GameCODA SDK 2.10 symbol (CODAApi.lib Release SalSwBaseVoice.obj defines ?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z, public
//   virtual). One source: descriptive_names basis one-source:gamecoda-sdk. Body comparison (NFB24 runs/createp/evidence/SDKCMP.txt): SDK
//   COMDAT of the same length (29 bytes, 5 instructions), no structural difference; 3 instructions differ in a displacement only
//   (m_uiSrcRate +0x1E8 v SDK +0x160, m_uiSrcCount +0x1EC v +0x164, m_pMixBuffer +0xD8 v +0xD0). Was the stand-in
//   ?Initialise@CVtable_012B5C60@@UAEJPAVCAudioObject@@@Z (NFB24 run createp, SalSw wave).
// Identity: slot 1 of the software voice vtables 0x012B5C60 / 0x012B5CD0; called directly by the 3D and 2D Create overrides
//   0x00C556E0 / 0x00C5C1B0 (both rows of this run).
// Model: `this` is engine/CSalSwBaseVoice.h: m_pMixBuffer +0xD8, m_uiSrcRate +0x1E8, m_uiSrcCount +0x1EC.
// Callee: CSalBaseVoice::Create 0x00C596E0 (tail jump; respelt in this run).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

int CSalSwBaseVoice::Create(const CCodaSource* pcSource)
{
    m_uiSrcRate = 0x1000;
    m_uiSrcCount = 0;
    m_pMixBuffer = 0;
    return CSalBaseVoice::Create(pcSource);
}
