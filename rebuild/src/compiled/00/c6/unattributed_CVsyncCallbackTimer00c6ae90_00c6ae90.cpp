// CFloatReverbEngine::~CFloatReverbEngine() -- close the DSP engine, then destroy the members
// Leaf: ??1CFloatReverbEngine@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6AE90, 90 bytes, thiscall, EH-framed.
// Name: GameCODA SDK 2.10 CODAApi.lib FloatReverbEngine.obj defines the symbol (one source, descriptive line). The SDK's body has 37 bytes: it was built without the EH frame.
// Callees: CFloatReverbDspEngine::Destroy 0x00C6A3D0 through the inline Close, ~CFloatReverbDspEngine 0x00C6A780.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATFILTER_APPLY_PASS23
#define FABLE_RETAIL_CREVERBDSPENGINE_PARAMETERBUFFERS
#define FABLE_RETAIL_CFLOATREVERB_INLINE_MEMBERS
#define FABLE_RETAIL_CREVERBCONSTANTS_INLINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#include "engine/CFloatReverbEngine.h"

CFloatReverbEngine::~CFloatReverbEngine()
{
    Close();
}
