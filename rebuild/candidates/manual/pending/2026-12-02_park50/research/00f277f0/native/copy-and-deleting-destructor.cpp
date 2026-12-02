#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_OVERFLOW_SCOPE
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_DEFS_FILL_INSERT_PASS29
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN

#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"
CHeroSoulsCreatureDef::CHeroSoulsCreatureDef(const CHeroSoulsCreatureDef& x) : CSubDefClassBase(x), CreatureType(x.CreatureType), Location(x.Location), NumCreatures(x.NumCreatures) {}
