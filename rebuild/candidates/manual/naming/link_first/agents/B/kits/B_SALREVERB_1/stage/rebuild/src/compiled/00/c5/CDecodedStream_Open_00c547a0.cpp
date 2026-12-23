// CSalSwReverb::Create(CSalPlatform*) -- take the mixer of the platform and initialise the reverb; 0 on success, -9 on failure
// Leaf: ?Create@CSalSwReverb@@UAEHPAVCSalPlatform@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C547A0, 35 bytes, thiscall `ret 4`; slot 1 of the class table 0x012B89C8.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj defines the symbol, in the same slot and with 35 bytes (one source, descriptive line).
// Callee: CSalSwReverb::Initialize 0x00C54510. The mixer is read inline at +0x58 of the platform.
// Members: the type record of CSalSwReverb in CODAApiDbg.lib (SalSwReverb.obj), on engine/CSalSwReverb.h.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBENGINE_LIFETIME
#define FABLE_RETAIL_CFLOATREVERBDSPENGINE_CTOR
#define FABLE_RETAIL_CHLRVBPARAMS_SETLEVEL_INLINE
#define FABLE_RETAIL_CSALSWREVERB_MEMBERS
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_GETMIXER
#include "rebuild_abi.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalSwReverb.h"


int CSalSwReverb::Create(CSalPlatform* pPlatform)
{
    m_bActive = false;
    m_pSystemMixer = pPlatform->GetMixer();
    return Initialize() ? 0 : -9;
}
