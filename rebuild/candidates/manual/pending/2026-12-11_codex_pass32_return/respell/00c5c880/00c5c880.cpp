// Leaf: ?ProcessReverbMixMultichannel@CSalSw2DVoice@@AAEXPBFI@Z
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW2D_REVERBMIX
#define FABLE_RETAIL_CSALBASEREVERB_DISCRETE_MIX
#include "engine/CSalSw2DVoice.h"
#include "engine/CSalOpenALReverb.h"
#include "engine/CSalPlatform.h"

void CSalSw2DVoice::ProcessReverbMixMono(const short* samples)
{
    if (m_bUpdateEnvironmentGain) {
        m_bUpdateEnvironmentGain = false;
        g_pSal->GetReverb()->MixSourceMonoFade(samples, m_gainEnvironment,
            static_cast<short>((m_gainEnvironmentNew - m_gainEnvironment) / 128));
        m_gainEnvironment = m_gainEnvironmentNew;
    } else {
        g_pSal->GetReverb()->MixSourceMono(samples, m_gainEnvironment);
    }
}
void CSalSw2DVoice::ProcessReverbMixMultichannel(const short* samples, unsigned channels)
{
    if (m_bUpdateEnvironmentGain) {
        m_bUpdateEnvironmentGain = false;
        g_pSal->GetReverb()->MixSourceDiscreteMultichannelFade(samples, channels, m_gainEnvironment,
            static_cast<short>((m_gainEnvironmentNew - m_gainEnvironment) / 128));
        m_gainEnvironment = m_gainEnvironmentNew;
    } else {
        g_pSal->GetReverb()->MixSourceDiscreteMultichannel(samples, channels, m_gainEnvironment);
    }
}
