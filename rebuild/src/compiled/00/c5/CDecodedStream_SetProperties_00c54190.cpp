// CSalSwReverb::Update(const CCodaEnvironment*) -- take over every changed parameter of the environment and commit them to the reverb engine
// Leaf: ?Update@CSalSwReverb@@UAEXPBVCCodaEnvironment@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54190, 889 bytes, thiscall `ret 4`; slot 5 of the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol, in the same slot and with 889 bytes (one source, descriptive line).
// Callees: SetReflectionsPan 0x00C53D50, SetReverbPan 0x00C53E40, the setters of CHLRvbParams 0x00C53440 to 0x00C53A40, the millibel conversion
//   0x00C53B60, CFloatReverbEngine::Commit 0x00C6AEF0.
// Form: one inline compare-and-set member for each parameter. The high frequency reference is set without a comparison.
// Members: the type record of CSalSwReverb in CODAApiDbg.lib (SalSwReverb.obj), on engine/CSalSwReverb.h.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBENGINE_COMMIT
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETTERS
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CHLRVBPARAMS_SETPAN_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"

void CSalSwReverb::Update(const CCodaEnvironment* pEnvironment)
{
    const CENVIRONMENT& params = pEnvironment->GetParams();
    m_bActive = params.iLevel > -10000;
    SetReflectionsPan(&params.vReflectionsPan);
    SetReverbPan(&params.vReverbPan);
    SetLevel(params.iLevel);
    SetLevelHF(params.iLevelHF);
    SetLevelLF(params.iLevelLF);
    SetDecayTime(params.fDecayTime);
    SetDecayHFRatio(params.fDecayHFRatio);
    SetDecayLFRatio(params.fDecayLFRatio);
    SetReflectionsLevel(params.iReflections);
    SetReflectionsDelay(params.fReflectionsDelay);
    SetReverbLevel(params.iReverb);
    SetReverbDelay(params.fReverbDelay);
    SetSize(params.fSize);
    SetDiffusion(params.fDiffusion);
    SetDensity(params.fDensity);
    SetEchoTime(params.fEchoTime);
    SetEchoDepth(params.fEchoDepth);
    SetModulationTime(params.fModulationTime);
    SetModulationDepth(params.fModulationDepth);
    SetLFReference(params.uiLFReference);
    SetHFReference(params.uiHFReference);
    m_reverbEngine.Commit(&m_reverbParams, false);
}
