// Leaf: ?AddAtmos2Map@CSoundManagerLH@@UAE_NABVCCharString@@JMMM@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"

bool CSoundManagerLH::AddAtmos2Map(const CCharString& name,long index,float a,float b,float c)
{
    CSoundAtmosLH* atmos=FindByName(name);
    if (!atmos) return false;
    return atmos->AddToMap(index,b,c,0,4.0f,a)>=0;
}