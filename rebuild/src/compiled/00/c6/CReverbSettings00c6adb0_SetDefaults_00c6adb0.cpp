// CHLRvbParams::SetDefaults() -- set every reverb parameter to its default and mark all of them as changed
// Leaf: ?SetDefaults@CHLRvbParams@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6ADB0, 173 bytes, thiscall. A void member: it returns with this+0x58 in eax.
// Name: descriptive. SDK 2.10 sets the same defaults in the constructor; retail's constructor is empty (0x00C53400). Only caller 0x00C6B050.
// Global: the zero vector 0x012B95E4.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CHLRVBPARAMS_INLINE_CTOR
#include "engine/C3DVector.h"
#include "engine/CHLRvbParams.h"
extern const C3DVector C3DVector_Zero;                 // 0x012B95E4

void CHLRvbParams::SetDefaults()
{
    m_iLevel = -10000;
    m_iLevelLF = 0;
    m_iLevelHF = 0;
    m_fDecayTime = 1.0f;
    m_fDecayTimeLFRatio = 1.0f;
    m_fDecayTimeHFRatio = 0.5f;
    m_fRefFrequencyLF = 200.0f;
    m_fRefFrequencyHF = 5000.0f;
    m_fReflectionsGain = 0.0498f;
    m_fReflectionsDelay = 0.011f;
    m_fReverbGain = 1.259f;
    m_fReverbDelay = 0.04f;
    m_fDiffusion = 1.0f;
    m_fDensity = 1.0f;
    m_fEchoTime = 0.075f;
    m_fEchoDepth = 0;
    m_fModulationTime = 0.04f;
    m_fModulationDepth = 0;
    m_ReflectionsPan = (const _RVB_VECTOR&)C3DVector_Zero;
    m_ReverbPan = (const _RVB_VECTOR&)C3DVector_Zero;
    m_fSize = 7.5f;
    m_uiUpdateFlags = 0x1fffff;
}
