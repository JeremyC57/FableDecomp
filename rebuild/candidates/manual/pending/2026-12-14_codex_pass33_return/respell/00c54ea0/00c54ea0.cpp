// Leaf: ?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW3D_REVERBMIX
#include "engine/CSalSw3DVoice.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalPlatform.h"

void CSalSw3DVoice::ProcessReverbMix(const short* psSamples)
{
    if (!g_pSal->GetReverb())
        return;
    if (m_bUpdateEnvironmentGain) {
        m_bUpdateEnvironmentGain = false;
        g_pSal->GetReverb()->MixSourceMonoFade(psSamples, m_gainEnvironment, (m_gainEnvironmentNew - m_gainEnvironment) / 128);
        m_gainEnvironment = m_gainEnvironmentNew;
    } else {
        g_pSal->GetReverb()->MixSourceMono(psSamples, m_gainEnvironment);
    }
}
