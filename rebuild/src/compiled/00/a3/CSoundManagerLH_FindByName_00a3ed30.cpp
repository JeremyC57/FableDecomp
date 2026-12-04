// Leaf: ?FindByName@CSoundManagerLH@@QAEPAVCSoundAtmosLH@@ABVCCharString@@@Z
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "engine/CSoundManagerLH.h"
CSoundAtmosLH* CSoundManagerLH::FindByName(const CCharString& name)
{
    const AtmosMapByName& map=Atmoses;
    AtmosMapByName::const_iterator it=map.Find(name);
    if (it==Atmoses.end()) return 0;
    return it->second;
}