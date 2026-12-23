// CSalSwReverb::~CSalSwReverb() -- class table, reverb engine, base
// Leaf: ??1CSalSwReverb@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54110, 85 bytes, thiscall, EH-framed. Stores the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol (one source, descriptive line). Called by the deleting destructor 0x00C54780, slot 0 of the table.
// Callees: CFloatReverbEngine::~CFloatReverbEngine 0x00C6AE90 (+0x2F8), CSalBaseReverb::~CSalBaseReverb 0x00C6AC50.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"

CSalSwReverb::~CSalSwReverb()
{
}
