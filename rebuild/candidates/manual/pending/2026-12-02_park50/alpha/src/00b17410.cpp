// NParticleEngine::CPSCOrbit::CollectUpdateParameters -- bind the three orbit update parameters.
// Leaf: ?CollectUpdateParameters@CPSCOrbit@NParticleEngine@@UAEXAAV?$CParticleUpdateParameters@KK@2@ABK@Z
// Flags: /Gr
#define FABLE_RETAIL_ORBIT_UPDATE_PARAMS_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/NParticleEngine_CPSCOrbit.h"
#include "engine/CParticleUpdateParameters.h"


namespace NParticleEngine {
void CPSCOrbit::CollectUpdateParameters(
    CParticleUpdateParameters<unsigned long,unsigned long>& dest, const unsigned long& instance_name)
{
    dest.UpdateParams.Insert(MAKE_UPDATE_PARAM_FROM_BASE(instance_name, ".Primary"),
        CParticleUpdateParamDesc<unsigned long,unsigned long>(this, 0));
    {
        const unsigned long secondary_key = MAKE_UPDATE_PARAM_FROM_BASE(instance_name, ".Secondary");
        const CParticleUpdateParamDesc<unsigned long,unsigned long> secondary(this, 1);
        dest.UpdateParams.Insert(secondary_key, secondary);
    }
    dest.UpdateParams.Insert(MAKE_UPDATE_PARAM_FROM_BASE(instance_name, ".Tertiary"),
        CParticleUpdateParamDesc<unsigned long,unsigned long>(this, 2));
}
}
