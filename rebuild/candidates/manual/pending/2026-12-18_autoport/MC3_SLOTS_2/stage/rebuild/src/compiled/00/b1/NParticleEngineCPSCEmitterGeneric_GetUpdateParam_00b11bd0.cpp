// NParticleEngine::CPSCEmitterGeneric::GetUpdateParam -- parameter 0 only: the system offset (zero unless the parameters carry one, position only)
// Leaf: ?GetUpdateParam@CPSCEmitterGeneric@NParticleEngine@@UAE_NAAVC3DVector@@KM_NABV?$CParticleUpdateParameters@KK@2@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B11BD0, 159 bytes (+ int3 padding), virtual thiscall, `ret 18h`; no direct callers.
// Identity: slot 1 of NParticleEngine::CPSCEmitterGeneric's vtable 0x012A002C (RTTI COL); the same slot in the Ego_r.pdb and FableWin.pdb vtables
//   names the Leaf. Callees: CCRC::Calc 0x004014A0 (function-local static key, guard bit 0x01436DF8, key 0x01436DF4), the out-of-line
//   CParticleUpdateParameters<unsigned long,unsigned long>::GetUpdateParam 0x00AF3080 (landed). "System Offset" is the key the landed
//   CPSCUpdateNormal::CollectUpdateParameters 0x00B0F210 inserts.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#define FABLE_RETAIL_CPSCEMITTERGENERIC_GETUPDATEPARAM
#define FABLE_RETAIL_CPARTICLEUPDATEPARAMETERS_GETUPDATEPARAM_DECL
#include "engine/CPSCEmitterGeneric.h"
#include "engine/CParticleUpdateParameters.h"
#include "engine/CCRC.h"

namespace NParticleEngine {
bool CPSCEmitterGeneric::GetUpdateParam(C3DVector& dest, unsigned long index, float interp, bool tangent,
                                        const CParticleUpdateParameters<unsigned long, unsigned long>& params, unsigned long nested)
{
    if (index != 0)
        return false;
    dest.Clear();
    if (!tangent) {
        static unsigned long key = CCRC::Calc(0, "System Offset", 13);
        C3DVector offset;
        if (params.GetUpdateParam(offset, key, interp, false, nested))
            dest += offset;
    }
    return true;
}
}
