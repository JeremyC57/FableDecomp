// CSalSwReverb::CSalSwReverb() -- the software reverb: base constructor, class table, reverb engine
// Leaf: ??0CSalSwReverb@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54090, 77 bytes, thiscall, EH-framed, returns `this`. Stores the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol (one source, descriptive line). The landed CSalPlatform::CreateReverb 0x00C3E640 calls it under this name.
// Callees: CSalBaseReverb::CSalBaseReverb 0x00C6AD70, CFloatReverbEngine::CFloatReverbEngine 0x00C6AFC0 for the member at +0x2F8.
// Retail makes no call for the member at +0x290: the constructor of CHLRvbParams is empty (0x00C53400).
// TU: VC7.1 emits the class table, the deleting destructor 0x00C54780 and the copy 0x00C53400 here (Option S: both rows include this source).
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#define FABLE_RETAIL_CHLRVBPARAMS_INLINE_CTOR
#define FABLE_RETAIL_CSALBASEREVERB_CTOR
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"

CSalSwReverb::CSalSwReverb()
{
}
