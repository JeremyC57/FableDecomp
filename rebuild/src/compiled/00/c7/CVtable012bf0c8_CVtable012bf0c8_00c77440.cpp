// CReverbDspEngine -- GameCODA's base of the reverb engines: three parameter blocks (current, new, incoming) and the fade between them (SDK 2.10 ReverbDspEngine.obj)
// Leaf: ??0CReverbDspEngine@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1). One translation unit in the order of the SDK object: StartFading 0x00C77410, StopFading 0x00C77430, the constructor 0x00C77440
//   (this row, 38 bytes), DestroyParameterBuffers 0x00C77470, Commit 0x00C774A0, Process 0x00C774F0, Clear 0x00C77590, the destructor 0x00C775A0,
//   CreateParameterBuffers 0x00C775E0, the scalar deleting destructor 0x00C77650. Class table 0x012BF0C8.
// Names: GameCODA SDK 2.10 CODAApi.lib ReverbDspEngine.obj; the bodies have the SDK's bytes with the relocations masked, except the deleting destructor, which
//   calls the destructor here and has it expanded in the SDK build.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#include <string.h>
#include "engine/CReverbDspEngine.h"
#include "engine/CodaMemory.h"

void CReverbDspEngine::StartFading()                    // 0x00C77410
{
    m_iFaderToken = 0;
    m_bIsFading = true;
    m_iSamplesToFade = 0x200;
}

void CReverbDspEngine::StopFading()                     // 0x00C77430
{
    m_iFaderToken = -1;
    m_bIsFading = false;
    m_iSamplesToFade = -1;
}

CReverbDspEngine::CReverbDspEngine()                    // 0x00C77440
{
    m_uiSizeOfParams = 0;
    m_pvParams = 0;
    m_pvParamsNew = 0;
    m_pvParamsIncoming = 0;
    m_bIsFading = false;
    m_bIncomingParameters = false;
}

void CReverbDspEngine::DestroyParameterBuffers()        // 0x00C77470
{
    if (m_pvParams) {
        CodaFree(m_pvParams);
        m_pvParams = 0;
        m_pvParamsNew = 0;
        m_pvParamsIncoming = 0;
    }
}

void CReverbDspEngine::Commit(void* params, bool immediate)   // 0x00C774A0
{
    if (immediate) {
        memcpy(m_pvParams, params, m_uiSizeOfParams);
    } else {
        memcpy(m_pvParamsIncoming, params, m_uiSizeOfParams);
        m_bIncomingParameters = true;
    }
}

bool CReverbDspEngine::Process(void* input, bool active, void** outputs, unsigned int count)   // 0x00C774F0
{
    if (m_bIncomingParameters && !m_bIsFading) {
        memcpy(m_pvParamsNew, m_pvParamsIncoming, m_uiSizeOfParams);
        m_bIncomingParameters = false;
        StartFading();
    }
    bool result = ProcessReverb(input, active, outputs, count);
    if (m_bIsFading) {
        m_iSamplesToFade -= count;
        if (m_iSamplesToFade <= 0) {
            if (++m_iFaderToken == (int)m_uiNumComponents)
                StopFading();
            else
                m_iSamplesToFade = 0x200;
        }
    }
    return result;
}

void CReverbDspEngine::Clear()                          // 0x00C77590
{
}

CReverbDspEngine::~CReverbDspEngine()                   // 0x00C775A0
{
    DestroyParameterBuffers();
}

bool CReverbDspEngine::CreateParameterBuffers()         // 0x00C775E0
{
    DestroyParameterBuffers();
    m_pvParams = CodaMalloc(m_uiSizeOfParams * 3);
    if (!m_pvParams)
        return false;
    m_pvParamsNew = (unsigned char*)m_pvParams + m_uiSizeOfParams;
    m_pvParamsIncoming = (unsigned char*)m_pvParams + m_uiSizeOfParams * 2;
    memset(m_pvParams, 0, m_uiSizeOfParams * 3);
    return true;
}
