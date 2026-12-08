// CFloatLongReverb::Create(CReverbConstants* pRvbConstants, void*& pvStaticData, int* piSizeOfStaticData, int& iFaderToken) --
//   two-pass setup of the long reverb: with static memory, keep the constants and clear the three input filters; take the first
//   fader token, then create both long-reverb modules over one second of samples (each takes the next token); the token after
//   them is the last one this reverb owns.
// Leaf: ?Create@CFloatLongReverb@@QAEXPAVCReverbConstants@@AAPAXPAHAAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C755B0, 178 bytes, thiscall `ret 10h`.
// Name: GameCODA 2.10 SDK (engine/CFloatLongReverb.h, CODAApi.lib member; NF498 sdk_exact), called by the landed
//   CFloatReverbDspEngine::CreateComponents 0x00C6A460. Callees: CFloatFilter::Clear 0x00C744E0, CFloatLongReverbModule::Create
//   0x00C89110. The sample count goes through the SDK's ds_ftoi (engine/ReverbMath.h, original PASS26 form: retail's
//   `fstp [esp+18h] ; fld [esp+18h] ; fistp` bare conversion through the shared libpk/FtoL.h, as the landed CFloatEcho::Create 0x00C76AB0).
// Retail-asm: 00C75612 fistp dword ptr [esp+24h] (after fstp/fld [esp+18h]); the SDK ds_ftoi's bare conversion, through the shared
//   libpk/FtoL.h LIBPK_FTOL (portable twin there); no asm in this row (grade retail_asm through the shared header).
#define FABLE_RETAIL_REVERBMATH_ORIGINAL_DS_FTOI_PASS26
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CFLOATLONGREVERB_CREATE
#define FABLE_RETAIL_CFLOATLONGREVERBMODULE_CREATE
#include "engine/CFloatLongReverb.h"
#include "engine/CReverbConstants.h"
#include "engine/ReverbMath.h"

void CFloatLongReverb::Create(CReverbConstants* pRvbConstants, void*& pvStaticData, int* piSizeOfStaticData, int& iFaderToken)
{
    unsigned int i;
    if (pvStaticData) {
        m_pRvbConstants = pRvbConstants;
        for (i = 0; i < 3; i++)
            m_filter[i].Clear();
    }
    m_iMyFaderTokenMin = iFaderToken;
    iFaderToken++;
    unsigned int uiNumSamples = ds_ftoi((float)pRvbConstants->m_uiSamplesPerSecond);
    for (i = 0; i < 2; i++) {
        m_longReverbModule[i].Create(uiNumSamples, pvStaticData, piSizeOfStaticData, iFaderToken);
        iFaderToken++;
    }
    m_iMyFaderTokenMax = iFaderToken;
}