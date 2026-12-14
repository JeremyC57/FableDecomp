#define FABLE_RETAIL_ARENA_INSERT_ADVANCE_PASS29
// Flags: /Og- /d2vol5
// Inline-budget: declaration-only overflow plus STLport advance leaves the owner at 00F27A10.
// The diagnostic /Og- /d2vol5 profile emulates an unidentified original compiler setting.
// Inline-budget: retail expands both backward-copy wrappers, the temporary element copy, and both placement loops. Each loop calls the element copy constructor.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#ifdef _MSC_VER
#pragma optimize("g",on)
#endif
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
// Leaf: ?_M_fill_insert@?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAEXPAVCHeroSoulsCreatureDef@@IABV3@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN

#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"

// Vector storage owns exact elements. Destroy the element in place without virtual dispatch.
namespace std {
template<> inline void _Destroy(CHeroSoulsCreatureDef* p)
{
    p->CHeroSoulsCreatureDef::~CHeroSoulsCreatureDef();
}
}



inline CHeroSoulsCreatureDef::CHeroSoulsCreatureDef(const CHeroSoulsCreatureDef& other)
    : CSubDefClassBase(other), CreatureType(other.CreatureType),
      Location(other.Location), NumCreatures(other.NumCreatures)
{
#ifdef _MSC_VER
// Inline-budget: keep the implicit deleting thunk's call to the complete destructor.
#pragma inline_depth(0)
#endif
}
#ifdef _MSC_VER
#pragma inline_depth()
#endif

namespace std { template void vector<CHeroSoulsCreatureDef>::_M_fill_insert(CHeroSoulsCreatureDef*, unsigned int, const CHeroSoulsCreatureDef&); }
