// std::__median<CThing*, CThingCompare_BestForTargeting2>(CThing* a, CThing* b, CThing* c, CThingCompare_BestForTargeting2 comp) -- STLport median-of-three for the introsort of targeting candidates
// Leaf: ??$__median@VCTargetPoint@NPlayerTargeting@@VCThingCompare_BestForTargeting2@@@std@@YIABVCTargetPoint@NPlayerTargeting@@ABV12@00VCThingCompare_BestForTargeting2@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080A140, 105 bytes (`ret 38h`: c plus the 52-byte comparator by value).
// Identity: the manifest name "CThingCompare_BestForTargeting2::SelectBest" is an auto label. The body is STLport's
//   __median(a, b, c, comp) (comp(a,b) ? (comp(b,c) ? b : comp(a,c) ? c : a) : (comp(a,c) ? a : comp(b,c) ? c : b))
//   over the comparator CThingCompare_BestForTargeting2::operator() @ 0x008098B0 (manifest), in the same TU as
//   make_heap<CThing**, CThingCompare_BestForTargeting2> @ 0x00809E40. Retail passes a and b in ecx/edx (the
//   whole-program register convention), reproduced with an explicit __fastcall.
// Layout: CThingCompare_BestForTargeting2 (Ego_r.pdb 52 bytes): Hero +0x00, VectorCompare (CVectorCompare_BestForTargeting,
//   44 bytes) +0x04, EnemyPreferenceFactor +0x30.
// Shape: the values are kept in edi (a), esi (b), ebx (c); every comparator call takes `lea ecx,[comp]`.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThingCompare_BestForTargeting2.h"
using NPlayerTargeting::CTargetPoint;

namespace std {
template <class _Tp, class _Compare>
const _Tp& __fastcall __median(const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp)
{
    if (__comp(__a, __b)) {
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    }
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
template const CTargetPoint& __fastcall __median(const CTargetPoint&, const CTargetPoint&, const CTargetPoint&, CThingCompare_BestForTargeting2);
}
