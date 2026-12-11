// Leaf: ?CreateReverbBuffers@CFloatReverbDspEngine@@AAEXPAVCFloatReverbConstants@@AAPAXPAH@Z
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CREATECOMPONENTS
#define FABLE_RETAIL_CFLOATCYCLICBUFFER_CREATE
#define FABLE_RETAIL_CFLOATCYCLICBUFFER_CLEAR
#include "engine/CFloatReverbDspEngine.h"

extern "C" {
static inline void FloatClearSamples(float* pDest, unsigned int uiSamples)
{
    memset(pDest, 0, uiSamples * sizeof(float));
}
}

void CFloatReverbDspEngine::CreateReverbBuffers(
    CFloatReverbConstants* pReverbConstants, void*& pvStaticData, int* piSizeOfStaticData)
{
    int iNumSamples = (pReverbConstants->m_uiMaxReflectionsInputSamples + 3) & ~3;
    if (pvStaticData) {
        m_reflectionsInputBuffer.Create(static_cast<float*>(pvStaticData), iNumSamples);
        m_reflectionsInputBuffer.Clear();
        pvStaticData = static_cast<float*>(pvStaticData) + iNumSamples;
    }
    *piSizeOfStaticData += iNumSamples * sizeof(float);

    iNumSamples = (pReverbConstants->m_uiMaxShortReverbInputSamples +
                   pReverbConstants->m_uiMaxLongReverbInputSamples + 3) & ~3;
    if (pvStaticData) {
        m_reverbBuffer.Create(static_cast<float*>(pvStaticData), iNumSamples);
        m_reverbBuffer.Clear();
        pvStaticData = static_cast<float*>(pvStaticData) + iNumSamples;
    }
    *piSizeOfStaticData += iNumSamples * sizeof(float);

    iNumSamples = 128;
    if (pvStaticData) {
        m_pfLongRvbXfeed = static_cast<float*>(pvStaticData);
        pvStaticData = static_cast<float*>(pvStaticData) + iNumSamples;
        FloatClearSamples(m_pfLongRvbXfeed, iNumSamples);
    }
    *piSizeOfStaticData += iNumSamples * sizeof(float);
}
