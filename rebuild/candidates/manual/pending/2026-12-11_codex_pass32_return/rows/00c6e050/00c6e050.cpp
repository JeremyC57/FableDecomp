// Leaf: ?SetPosition@CSalRenderPan@@UAEXMMMMPBM_N1@Z
// GameCODA SDK renderer slot 4. Retail shares this implementation among three panner classes.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
#include "engine/CSalRenderPan.h"
#include "engine/CSalPlatform.h"
#include <math.h>
#ifdef _MSC_VER
#pragma intrinsic(sin,cos)
#endif

void CSalRenderPan::SetPosition(float fAzimuth, float fElevation, float fDistanceMetres, float fGain,
                                const float* pfMacroFXGain, bool bXfade, bool bRefresh)
{
    bool bUpdate = false;
    float fGainPan[6];
    if (g_pSal->GetSWOutputChannels() >= 4) {
        float fGainLR = sinf(0.0174532924f * fAzimuth) * 0.5f;
        float fGainFB = cosf(0.0174532924f * fAzimuth) * 0.5f;
        fGainPan[0] = (0.5f - fGainLR) * (0.5f + fGainFB);
        fGainPan[1] = (0.5f + fGainLR) * (0.5f + fGainFB);
        fGainPan[2] = (0.5f - fGainLR) * (0.5f - fGainFB);
        fGainPan[3] = (0.5f + fGainLR) * (0.5f - fGainFB);
        if (bRefresh || m_fGainPan[0] != fGainPan[0] || m_fGainPan[1] != fGainPan[1] ||
            m_fGainPan[2] != fGainPan[2] || m_fGainPan[3] != fGainPan[3]) {
            m_fGainPan[0] = fGainPan[0];
            m_fGainPan[1] = fGainPan[1];
            m_fGainPan[2] = fGainPan[2];
            m_fGainPan[3] = fGainPan[3];
            bUpdate = true;
        }
    } else {
        float fGainLR = sinf(0.0174532924f * fAzimuth) * 0.5f;
        fGainPan[0] = 0.5f - fGainLR;
        fGainPan[1] = 0.5f + fGainLR;
        if (bRefresh || m_fGainPan[0] != fGainPan[0] || m_fGainPan[1] != fGainPan[1]) {
            m_fGainPan[0] = fGainPan[0];
            m_fGainPan[1] = fGainPan[1];
            bUpdate = true;
        }
    }
    if (bRefresh || m_fGain != fGain) {
        m_fGain = fGain;
        bUpdate = true;
    }
    if (bUpdate)
        UpdateFilters(bXfade);
}
