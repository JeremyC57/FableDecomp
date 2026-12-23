// CSalSwReverb::SetReflectionsPan(const CVECTOR*) -- a changed vector goes to the environment (+0x224) and to the reverb parameters (+0x2DC, flag 0x800)
// Leaf: ?SetReflectionsPan@CSalSwReverb@@AAEXPBU_CVECTOR@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C53D50, 144 bytes, thiscall `ret 4`, no callees.
// Name: GameCODA SDK 2.10 CODAApi.lib SalSwReverb.obj has the private member with 144 bytes (one source, descriptive line); Update 0x00C54190 calls it first, as there.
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

void CSalSwReverb::SetReflectionsPan(const CVECTOR* pvPan)
{
    const CCodaVector v = m_params.vReflectionsPan;
    if (pvPan->x != v.x || pvPan->y != v.y || pvPan->z != v.z) {
        m_params.vReflectionsPan = *pvPan;
        m_reverbParams.SetReflectionsPan((const _RVB_VECTOR&)*pvPan);
    }
}
