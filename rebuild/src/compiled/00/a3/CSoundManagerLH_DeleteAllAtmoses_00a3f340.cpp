// Leaf: ?DeleteAllAtmoses@CSoundManagerLH@@UAEXXZ
#define FABLE_RETAIL_CSOUNDMANAGERLH_ATMOS_MAPS
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CSoundManagerLH.h"

void CSoundManagerLH::DeleteAllAtmoses()
{
    AtmosChannels.clear();
    AtmosChannels.Update();
    for (AtmosMapByName::iterator it = Atmoses.begin(); it != Atmoses.end(); ++it)
        it->second->Release();
    Atmoses.clear();
    Atmoses.Update();
}