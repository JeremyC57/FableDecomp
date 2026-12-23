// CSalSwReverb::Initialize() -- create the reverb engine for 44100 Hz and four outputs, then set and commit the default parameters
// Leaf: ?Initialize@CSalSwReverb@@AAE_NXZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54510, 456 bytes, thiscall, EH-framed (the unwind action destroys the local CReverbConstants).
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol (one source, descriptive line); its only caller is Create 0x00C547A0.
// Callees: CFloatReverbEngine::Create 0x00C6B050 and Commit 0x00C6AEF0, the setters of CHLRvbParams 0x00C53440 to 0x00C53A40.
// Globals: the zero vector 0x012B89E8, the default environment 0x012B89F8 (both .rdata, descriptive names), the CReverbConstants table 0x012B89C4.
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

extern const _RVB_VECTOR g_zeroVector_012b89e8;            // 0x012B89E8
extern const CENVIRONMENT g_defaultSourceProperties_012b89f8;   // 0x012B89F8

bool CSalSwReverb::Initialize()
{
    CReverbConstants constants;
    constants.m_uiSamplesPerSecond = 44100;
    constants.m_uiNumOutputs = 4;
    if (!m_reverbEngine.Create(&constants))
        return false;
    m_params = g_defaultSourceProperties_012b89f8;
    m_reverbParams.SetReflectionsPan(g_zeroVector_012b89e8);
    m_reverbParams.SetReverbPan(g_zeroVector_012b89e8);
    m_reverbParams.SetLevel(-10000);
    m_reverbParams.SetLevelHF(0);
    m_reverbParams.SetLevelLF(0);
    m_reverbParams.SetDecayTime(1.0f);
    m_reverbParams.SetDecayHFRatio(0.5f);
    m_reverbParams.SetDecayLFRatio(1.0f);
    m_reverbParams.SetReflectionsGain(0.0f);
    m_reverbParams.SetReflectionsDelay(0.02f);
    m_reverbParams.SetReverbGain(0.0f);
    m_reverbParams.SetReverbDelay(0.04f);
    m_reverbParams.SetSize(7.5f);
    m_reverbParams.SetDiffusion(1.0f);
    m_reverbParams.SetDensity(1.0f);
    m_reverbParams.SetEchoTime(0.075f);
    m_reverbParams.SetEchoDepth(0.0f);
    m_reverbParams.SetModulationTime(0.04f);
    m_reverbParams.SetModulationDepth(0.0f);
    m_reverbParams.SetLFReference(200.0f);
    m_reverbParams.SetHFReference(5000.0f);
    m_reverbEngine.Commit(&m_reverbParams, true);
    return true;
}
