// CFloatReverbParameterTranslator::UpdateDiffusion
// Grade: DIFFER(113v133) -- loop stays rolled (do-while) but VC7.1 merges the IVs: ours eax (table [eax]/[eax-4] + counter) and ecx (both stores); retail keeps four (edi table[i][0], eax = 4*(2i+1) table[i][1] + counter, edx/esi the two stores) and orders the second product density, diffusion, table; tail same ops, different regs
// Leaf: ?UpdateDiffusion@CFloatReverbParameterTranslator@@AAEXPAVCFloatReverbParameters@@PAVCHLRvbParams@@@Z
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_UPDATEDECAYTIMES
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_TRANSLATE
#include "engine/CFloatReverbParameterTranslator.h"
#include "engine/CFloatReverbParameters.h"
#include "engine/CHLRvbParams.h"
extern "C" const float sc_fDefaultShortReverbInputGain[4][2];   // 0x012BF158

void CFloatReverbParameterTranslator::UpdateDiffusion(CFloatReverbParameters *pReverbParams, CHLRvbParams *pSrcParams)
{
    unsigned int i = 0;
    do
    {
        pReverbParams->m_ShortReverb.m_aShortRvb[i].m_afInputGain[0] = sc_fDefaultShortReverbInputGain[i][0] * pSrcParams->m_fDiffusion;
        pReverbParams->m_ShortReverb.m_aShortRvb[i].m_afInputGain[1] = pSrcParams->m_fDensity * pSrcParams->m_fDiffusion * sc_fDefaultShortReverbInputGain[i][1];
    } while (++i < 4);
    float fDry = 1.0f - pSrcParams->m_fDiffusion;
    float fCross = fDry * pSrcParams->m_fDiffusion * 2.0f;
    pReverbParams->m_LongReverb.m_aLongRvb[0].m_fCrossfeedGain = fCross;
    pReverbParams->m_LongReverb.m_aLongRvb[0].m_fInputGain = fDry * 0.52f;
    pReverbParams->m_LongReverb.m_aLongRvb[1].m_fCrossfeedGain = fCross;
    pReverbParams->m_LongReverb.m_aLongRvb[1].m_fInputGain = fDry * 0.55f;
}
