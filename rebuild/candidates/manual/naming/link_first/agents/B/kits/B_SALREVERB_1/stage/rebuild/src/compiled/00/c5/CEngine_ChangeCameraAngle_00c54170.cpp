// CSalSwReverb::Release() -- close the reverb engine and mark the reverb inactive
// Leaf: ?Release@CSalSwReverb@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C54170, thiscall; slot 2 of the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol, in the same slot (one source, descriptive line).
// Callee: CFloatReverbDspEngine::Destroy 0x00C6A3D0 on +0x584, through the inline CFloatReverbEngine::Close.
// Members: the type record of CSalSwReverb in CODAApiDbg.lib (SalSwReverb.obj), on engine/CSalSwReverb.h.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#include "rebuild_abi.h"
#include "engine/CSalSwReverb.h"

void CSalSwReverb::Release()
{
    m_reverbEngine.Close();
    m_bActive = false;
}
