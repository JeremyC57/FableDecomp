// Leaf: ?_M_fill_insert@?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@QAEXPAVCHeroSoulsCreatureDef@@IABV3@@Z
// Flags: /d2inlT1 /d2inlS45
// Inline-budget: retail expands both backward-copy wrappers, the temporary element copy, and both placement loops. Each loop calls the element copy constructor.
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE

#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN

#include "engine/CHeroSoulsCreatureDef.h"
#include "stlport/fable_containers.h"

inline CHeroSoulsCreatureDef::CHeroSoulsCreatureDef(const CHeroSoulsCreatureDef& other)
    : CSubDefClassBase(other), CreatureType(other.CreatureType),
      Location(other.Location), NumCreatures(other.NumCreatures)
{
}

namespace std {
template<> FABLE_FORCEINLINE CHeroSoulsCreatureDef* __copy_backward(
    CHeroSoulsCreatureDef* first, CHeroSoulsCreatureDef* last, CHeroSoulsCreatureDef* result,
    const random_access_iterator_tag&, int*)
{
    for (int remaining = last - first; remaining > 0; --remaining)
        *--result = *--last;
    return result;
}
template<> FABLE_FORCEINLINE CHeroSoulsCreatureDef* __copy_backward_ptrs(
    CHeroSoulsCreatureDef* first, CHeroSoulsCreatureDef* last, CHeroSoulsCreatureDef* result, const __false_type&)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (int*)0);
}
template<> FABLE_FORCEINLINE void fill(CHeroSoulsCreatureDef* first, CHeroSoulsCreatureDef* last, const CHeroSoulsCreatureDef& value)
{
    for (; first != last; ++first)
        *first = value;
}
}

namespace std { template void vector<CHeroSoulsCreatureDef>::_M_fill_insert(CHeroSoulsCreatureDef*, unsigned int, const CHeroSoulsCreatureDef&); }
