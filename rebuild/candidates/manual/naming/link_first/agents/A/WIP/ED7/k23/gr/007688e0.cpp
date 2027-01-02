#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_COPY
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
#include "engine/CObjectAugmentationSoundSet.h"
#include "stlport/fable_map.h"
inline CObjectAugmentationSoundSet::CObjectAugmentationSoundSet() : Played(false), Sound("", -1), Handle(0xFFFFFFFF) {}
template CObjectAugmentationSoundSet std::__default_constructed_aux<CObjectAugmentationSoundSet>(CObjectAugmentationSoundSet*, const std::__false_type&);
