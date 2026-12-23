// CSalSwReverb::SetReverbPan(const CVECTOR*) -- a changed vector goes to the environment (+0x230) and to the reverb parameters (+0x2E8, flag 0x4000)
// Leaf: ?SetReverbPan@CSalSwReverb@@AAEXPBU_CVECTOR@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C53E40, 144 bytes, thiscall `ret 4`, no callees.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj has the private member (one source, descriptive line); Update 0x00C54190 calls it second, as there.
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
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#include "engine/CCodaVector.h"
#include "engine/CSalSwReverb.h"

void CSalSwReverb::SetReverbPan(const CVECTOR* pvPan)
{
    const CCodaVector v = m_params.vReverbPan;
    if (pvPan->x != v.x || pvPan->y != v.y || pvPan->z != v.z) {
        m_params.vReverbPan = *pvPan;
        m_reverbParams.SetReverbPan((const _RVB_VECTOR&)*pvPan);
    }
}
