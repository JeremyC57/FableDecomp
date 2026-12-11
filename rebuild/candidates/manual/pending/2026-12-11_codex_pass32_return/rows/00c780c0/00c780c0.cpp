// Leaf: ?UpdateDiffusion@CFloatReverbParameterTranslator@@AAEXPAVCFloatReverbParameters@@PAVCHLRvbParams@@@Z
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_TRANSLATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_UPDATEDECAYTIMES
#include "engine/CFloatReverbParameterTranslator.h"
#include "engine/CFloatReverbParameters.h"
#include "engine/CHLRvbParams.h"

static const float sc_fDefaultShortReverbInputGain[4][2]={
    {1.0f,-1.0f},{-1.0f,1.0f},{1.0f,1.0f},{-1.0f,-1.0f}
};
static const float sc_fDefaultLongReverbInputGain[2]={0.52f,0.55f};

void CFloatReverbParameterTranslator::UpdateDiffusion(CFloatReverbParameters* pReverbParams, CHLRvbParams* pSrcParams)
{
    // The SDK debug record contains one i spanning both loops.
    unsigned int i;
    for (i=0; i<4; ++i) {
        pReverbParams->m_ShortReverb.m_aShortRvb[i].m_afInputGain[0] =
            sc_fDefaultShortReverbInputGain[i][0] * pSrcParams->m_fDiffusion;
        float fDiffusionDensity = pSrcParams->m_fDiffusion * pSrcParams->m_fDensity;
        for (unsigned int j=1; j<2; ++j)
            pReverbParams->m_ShortReverb.m_aShortRvb[i].m_afInputGain[j] =
                fDiffusionDensity * sc_fDefaultShortReverbInputGain[i][j];
    }
    float fInverseDiffusion = 1.0f - pSrcParams->m_fDiffusion;
    float fCrossfeedGain = 2.0f * pSrcParams->m_fDiffusion * fInverseDiffusion;
    for (i=0; i<2; ++i) {
        pReverbParams->m_LongReverb.m_aLongRvb[i].m_fCrossfeedGain = fCrossfeedGain;
        pReverbParams->m_LongReverb.m_aLongRvb[i].m_fInputGain =
            fInverseDiffusion * sc_fDefaultLongReverbInputGain[i];
    }
}
