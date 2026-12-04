// Leaf: ?UpdateReverbDelay@CFloatReverbParameterTranslator@@AAEXPAVCFloatReverbParameters@@PAVCHLRvbParams@@@Z
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_UPDATEDECAYTIMES
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_TRANSLATE
#include "engine/CFloatReverbParameterTranslator.h"
#include "engine/CFloatReverbParameters.h"
#include "engine/CFloatReverbConstants.h"
#include "engine/CHLRvbParams.h"
#include "engine/ReflectionData.h"
#include "engine/ReverbMath.h"

extern "C" const float sc_fDefaultShortReverbInputDelay[4][2];

void CFloatReverbParameterTranslator::UpdateReverbDelay(CFloatReverbParameters* pReverbParams, CHLRvbParams* pSrcParams)
{
    float scale = pSrcParams->m_fReverbDelay * 20.0f + 1.0f;
    float delay = pSrcParams->m_fReverbDelay;
    for (unsigned int i = 0; i < 4; ++i) {
        pReverbParams->m_Ref[i].m_fFeedbackGain = sc_DefaultReflectionData[i].fFeedbackGain;
        pReverbParams->m_Ref[i].m_uiFeedbackDelay =
            (ds_ftoi((float)m_pReverbConstants->m_uiSamplesPerSecond * sc_DefaultReflectionData[i].fMinFeedbackDelay * scale * 0.001f) + 3) & ~3;
    }
    for (unsigned int i = 0; i < 4; ++i) {
        for (unsigned int j = 0; j < 2; ++j) {
            pReverbParams->m_ShortReverb.m_aShortRvb[i].m_auiInputDelay[j] =
                (ds_ftoi((delay + sc_fDefaultShortReverbInputDelay[i][j]) * (float)m_pReverbConstants->m_uiSamplesPerSecond) + 3) & ~3;
        }
    }
}