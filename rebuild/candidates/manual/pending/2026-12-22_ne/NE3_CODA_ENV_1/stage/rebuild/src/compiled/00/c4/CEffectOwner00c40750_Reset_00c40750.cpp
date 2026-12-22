// CCodaEnvironment::Create() -- create the reverb, then set every parameter to its default
// Leaf: ?Create@CCodaEnvironment@@QAEHXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C40750, length 173 bytes (`ret`, long status in eax).
// Identity: called by CCodaContext::CreateEnvironment 0x00C3DDE0. GameCODA 2.10 SDK CODAApi.lib defines the symbol (173 bytes) with the same references: CODA, CreateReverb, m_ffSourceCommit.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_LIFETIME
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAENVIRONMENT_LIFETIME
#include "engine/CodaEnvironment.h"
#include "engine/CCodaContext.h"

class CSalReverb;
struct CManager_00c3e730 {                              // CSalPlatform; the landed row 0x00C3E640 still has this owner for CreateReverb
    long CreateEffect(void** handle);                   // 0x00C3E640
};

int CCodaEnvironment::Create()
{
    int error = ((CManager_00c3e730&)CODA.GetSal()).CreateEffect((void**)&m_pReverb);
    if (error)
        return error;
    CENVIRONMENT& p = m_Params;
    p.vReflectionsPan.x = 0.0f; p.vReflectionsPan.y = 0.0f; p.vReflectionsPan.z = 1.0f;
    p.vReverbPan.x = 0.0f;      p.vReverbPan.y = 0.0f;      p.vReverbPan.z = 1.0f;
    p.iLevel = -10000;
    p.iLevelHF = 0;
    p.iLevelLF = 0;
    p.fDecayTime = 1.0f;
    p.fDecayHFRatio = 0.5f;
    p.fDecayLFRatio = 1.0f;
    p.iReflections = -10000;
    p.fReflectionsDelay = 0.02f;
    p.iReverb = -10000;
    p.fReverbDelay = 0.04f;
    p.fSize = 7.5f;
    p.fDiffusion = 1.0f;
    p.fDensity = 1.0f;
    p.fEchoTime = 0.075f;
    p.fEchoDepth = 0.0f;
    p.fModulationTime = 0.04f;
    p.fModulationDepth = 0.0f;
    p.uiHFReference = 5000;
    p.uiLFReference = 200;
    p.fRolloff = 0.0f;
    p.iAirAbsorptionHF = -5;
    m_ffCommit = 0xfffff;
    m_ffSourceCommit = 0x1000000;
    return 0;
}
