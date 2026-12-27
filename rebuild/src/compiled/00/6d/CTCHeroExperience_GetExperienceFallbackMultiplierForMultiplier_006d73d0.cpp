// CTCHeroExperience::GetExperienceFallbackMultiplierForMultiplier(long multiplier) const -- the largest fallback multiplier that is below the given one
// Leaf: ?GetExperienceFallbackMultiplierForMultiplier@CTCHeroExperience@@ABEJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D73D0, 82 bytes, thiscall, `ret 4`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: GetRunningNumHits 0x006D63A0, std::__find_if 0x006DABE0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_OUT_OF_LINE_MEMBERS
#define FABLE_RETAIL_CHEROEXPERIENCEDEF_LEVELTITLES
#define FABLE_RETAIL_ICON_REVERSE_ITERATOR_PASS29
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CHeroExperienceDef.h"
#include "stlport/fable_algorithm.h"

extern const float DELTA_NOTIONAL_ZERO;                                  // 0x0129BA3C

namespace std {
template <class _Iterator>
inline typename reverse_iterator<_Iterator>::difference_type FABLE_FASTCALL operator-(const reverse_iterator<_Iterator>& __x, const reverse_iterator<_Iterator>& __y)
{
    return __y.base() - __x.base();
}
}

namespace {
class CPredIsFallbackMultiplierForMultiplier {
public:
    CPredIsFallbackMultiplierForMultiplier(float multiplier) : Multiplier(multiplier) { }
    bool operator()(long fallback_multiplier) const
    {
        return (float)fallback_multiplier < 2.0f || (float)fallback_multiplier - Multiplier < -DELTA_NOTIONAL_ZERO;
    }
    float Multiplier;
};
}

long CTCHeroExperience::GetExperienceFallbackMultiplierForMultiplier(long multiplier) const
{
    float m = (float)multiplier;
    if (GetRunningNumHits() > 0)
        m += 0.5f;
    const std::vector<long>& fallbacks = PDef->FallbackMultipliers;
    return *std::find_if(fallbacks.rbegin(), fallbacks.rend(), CPredIsFallbackMultiplierForMultiplier(m));
}
