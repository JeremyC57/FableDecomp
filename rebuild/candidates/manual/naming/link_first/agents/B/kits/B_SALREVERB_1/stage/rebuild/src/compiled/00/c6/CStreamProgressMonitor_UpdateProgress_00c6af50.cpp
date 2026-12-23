// CFloatReverbEngine::Process(void*, bool, void**, unsigned int) -- run the DSP engine; false when it fails or when the input has been silent for twice the decay time
// Leaf: ?Process@CFloatReverbEngine@@QAE_NPAX_NPAPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AF50, 112 bytes, thiscall `ret 10h`.
// Name: GameCODA SDK 2.10 CODAApi.lib FloatReverbEngine.obj defines the symbol (one source, descriptive line). Its only caller is CSalSwReverb::Process 0x00C546E0, as in the SDK.
// Callee: slot 2 of the DSP engine at +0x28C, CReverbDspEngine::Process.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#include "engine/CFloatReverbEngine.h"

bool CFloatReverbEngine::Process(void* pvInput, bool bInputValid, void** ppvOutput, unsigned int uiNumSamples)
{
    bool bResult = m_DspEngine.Process(pvInput, bInputValid, ppvOutput, uiNumSamples);
    if (bResult && !bInputValid) {
        m_iSamplesSinceInputInvalid += uiNumSamples;
        if (m_iSamplesSinceInputInvalid > m_iDecayTimeSamples * 2)
            return false;
    } else {
        m_iSamplesSinceInputInvalid = 0;
    }
    return bResult;
}
