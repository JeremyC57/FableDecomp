// CSalPlatform::CreateSwOpenAL(params) -- EH-framed: builds and opens the OpenAL output (0x628 bytes) and, with a hardware layer, the reverb output; the twin of CreateSwDirectSound 0x00C3EC80
// Leaf: ?CreateSwOpenAL@CSalPlatform@@AAE_NPBUCPLATFORMDESC@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3EE10, oracle length 394 bytes. Built under /EHsc.
// Name: descriptive, after CreateSwDirectSound: the SDK has no such member. CreateSw 0x00C3F9D0 calls it for output device 5.
// Naming (kit C_SALTABS_1): the self was ?CreateNavigationLayer@CAnimationOwner_00c3ee10@@QAE_NPBUSGroupDesc_00c3ee10@@@Z.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CCODA_HOST_ALLOCATION_PASS23
#include "engine/CSalPlatform.h"
#include "engine/CSalOutputOpenAL.h"

bool CSalPlatform::CreateSwOpenAL(const CPLATFORMDESC* params)
{
    m_pOutputStream = new CSalOutputOpenAL;
    if (!m_pOutputStream)
        return false;
    if (!m_pOutputStream->Create(params->pGuid, (HWND)params->hWnd, false)) {
        delete m_pOutputStream;
        m_pOutputStream = 0;
        return false;
    }
    if (m_pHw != 0) {
        m_pReverbOutputStream = new CSalOutputOpenALReverb;
        if (!m_pReverbOutputStream) {
            delete m_pOutputStream;
            m_pOutputStream = 0;
            return false;
        }
        if (!m_pReverbOutputStream->Create(params->pGuid, (HWND)params->hWnd, false)) {
            delete m_pOutputStream;
            m_pOutputStream = 0;
            delete m_pReverbOutputStream;
            m_pReverbOutputStream = 0;
            return false;
        }
    }
    return true;
}
