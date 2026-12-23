// CFloatReverbDspEngine -- GameCODA's floating point reverb: its construction and destruction with those of its parts (SDK 2.10 FloatReverbDspEngine.obj)
// Leaf: ??0CFloatReverbDspEngine@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6A650 (304 bytes, EH-framed; this row). The same translation unit gives, in retail's order:
//   CFloatFilter 0x00C69660 constructor, 0x00C69680 destructor, 0x00C696A0 deleting destructor
//   CFloatEcho 0x00C69720, 0x00C69740, 0x00C69780; CFloatPitch 0x00C697A0, 0x00C697C0, 0x00C69800
//   CFloatReverbConstants 0x00C69840, 0x00C69870, 0x00C698B0; CFloatReflection 0x00C69880, 0x00C698A0, 0x00C699F0
//   CFloatShortReverbModule 0x00C698D0, 0x00C69930, 0x00C69A10; CFloatLongReverbModule destructor 0x00C69990
//   CFloatShortReverb 0x00C6A280, 0x00C6A2E0, 0x00C6A3B0; CFloatLongReverb destructor 0x00C6A340
//   CFloatReverbDspEngine Destroy 0x00C6A3D0, destructor 0x00C6A780, Create 0x00C6A8B0, deleting destructor 0x00C6A9F0
//   (the unit's other members have rows of their own: 0x00C69A70, 0x00C69B60, 0x00C69C60, 0x00C69FB0, 0x00C6A080, 0x00C6A180, 0x00C6A200, 0x00C6A460, 0x00C6A5D0).
// Names, layout: GameCODA SDK 2.10 (CODAApi.lib symbols, CODAApiDbg.lib type records).
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CFLOATDIFFUSER_CTOR
#define FABLE_RETAIL_CFLOATDIFFUSER_RELEASE
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CREATECOMPONENTS
#include "engine/CFloatReverbDspEngine.h"
#include "engine/CFloatReverbParameters.h"
#include "engine/CodaMemory.h"

void CFloatReverbDspEngine::Destroy()                   // 0x00C6A3D0
{
    m_bCreated = false;
    if (m_pvData) {
        CodaFree(m_pvData);
        m_pvData = 0;
    }
    DestroyParameterBuffers();
    m_diffuser.Release();
}

CFloatReverbDspEngine::CFloatReverbDspEngine()          // 0x00C6A650
    : m_pvData(0), m_pvStaticData(0), m_bOldInputValid(false), m_bCreated(false)
{
    m_uiSizeOfParams = sizeof(CFloatReverbParameters);
}

CFloatReverbDspEngine::~CFloatReverbDspEngine()         // 0x00C6A780
{
    Destroy();
}

bool CFloatReverbDspEngine::Create(CFloatReverbConstants* constants)   // 0x00C6A8B0
{
    if (m_iDSP_ResourceCount > 0
        && constants->m_uiSamplesPerSecond == m_ReverbConstants.m_uiSamplesPerSecond
        && constants->m_uiNumOutputs == m_ReverbConstants.m_uiNumOutputs
        && constants->m_uiMaxReflectionsInputSamples == m_ReverbConstants.m_uiMaxReflectionsInputSamples
        && constants->m_uiMaxShortReverbInputSamples == m_ReverbConstants.m_uiMaxShortReverbInputSamples
        && constants->m_uiMaxLongReverbInputSamples == m_ReverbConstants.m_uiMaxLongReverbInputSamples
        && constants->m_uiMaxModulationSamples != 1 + m_ReverbConstants.m_uiMaxModulationSamples)
        return true;

    m_bCreated = false;
    m_diffuser.Release();
    if (m_pvData) {
        CodaFree(m_pvData);
        m_pvData = 0;
    }
    m_ReverbConstants = *constants;
    m_pDSP->Type();
    if (!CreateParameterBuffers())
        return false;
    int size = 0;
    CreateComponents(constants, 0, &size);
    m_pvData = CodaMalloc(size + 15);
    if (!m_pvData)
        return false;
    m_pvStaticData = (void*)(((unsigned int)m_pvData + 15) & ~15);
    CreateComponents(constants, m_pvStaticData, &size);
    m_uiNumComponents = m_iFaderToken;
    m_iFaderToken = -1;
    m_bCreated = true;
    return true;
}
