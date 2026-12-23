// CFloatReverbEngine::CFloatReverbEngine() -- reverb constants (+0x234), parameter translator (+0x260), DSP engine (+0x28C) and two sample counts
// Leaf: ??0CFloatReverbEngine@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AFC0, 143 bytes, thiscall, EH-framed, returns `this`.
// Name: GameCODA SDK 2.10 CODAApi.lib FloatReverbEngine.obj defines the symbol (one source, descriptive line). The SDK's body has 99 bytes: it was built without the EH frame.
// Callees: CFloatReverbParameterTranslator 0x00C77770, CFloatReverbDspEngine 0x00C6A650. Members: CODAApiDbg.lib type records.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATDIFFUSER_CTOR
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_CTOR
#include "engine/CFloatReverbEngine.h"

CFloatReverbEngine::CFloatReverbEngine()
    : m_iDecayTimeSamples(0), m_iSamplesSinceInputInvalid(0)
{
}
