#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
typedef bool (__fastcall* TBoneMorphCompare)(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&);
template const C3DSkeletalBoneMorph& __fastcall std::__median(const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&, const C3DSkeletalBoneMorph&, TBoneMorphCompare);
