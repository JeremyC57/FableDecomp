#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_TRAITS_CTOR
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_COPY_DECLS
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_DEF_OVERRIDES
#include "engine/COpinionPersonalityDef.h"
void* __cdecl operator new[](unsigned int size);   // MSVCR71 import thunk 0x00BFEB22 (the lane <new> lacks it)
#pragma optimize("s", on)
template <> std::map<EOpinionAttitudeType, bool>::map();   // 0x004534A6

COpinionPersonalityDef::COpinionPersonalityDef()
{
    PersonalityTraits = new COpinionPersonalityTraits[5];
    AttitudeEnabledDefaultForNotNone = true;
}
