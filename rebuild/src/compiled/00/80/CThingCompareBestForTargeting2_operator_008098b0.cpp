// CThingCompare_BestForTargeting2::operator()(const CTargetPoint& a, const CTargetPoint& b) const -- strict-weak "a is the better target": each point's vector score times its thing's multiplier, a wins when it beats b by more than DELTA_NOTIONAL_ZERO
// Leaf: ??RCThingCompare_BestForTargeting2@@QBE_NABVCTargetPoint@NPlayerTargeting@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008098B0, 183 bytes, `ret 8`, bool in al.
// Identity: FableWin.pdb / Ego_r.pdb ??RCThingCompare_BestForTargeting2@@QBE_NABVCTargetPoint@NPlayerTargeting@@0@Z; the callers
//   are the STLport sort helpers over the target-point vector (__median 0x0080A140, partition 0x0080A1B0, insertion 0x0080A340).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ),
//   CThingCompare_BestForTargeting2::GetThingCompareMultiplier 0x007F9E70 (?GetThingCompareMultiplier@CThingCompare_BestForTargeting2@@ABEMPBVCThing@@@Z),
//   CVectorCompare_BestForTargeting::GetCompareValueForPoint 0x007F9660 (?GetCompareValueForPoint@CVectorCompare_BestForTargeting@@QBEMABVC3DVector@@@Z).
// Global: DELTA_NOTIONAL_ZERO 0x0129BA3C (?DELTA_NOTIONAL_ZERO@@3MB, 1e-4f).
// TU: one unit with its callers 0x0080AD90, 0x0080BAB0 and 0x0080BD30 (Option S thin rows): all four come from tc_targeting_player.obj in
//   FableWin.pdb, and the first two match only when the compiler sees this body before them. GetThingCompareMultiplier 0x007F9E70, an inline
//   member of the shared header, is written out here too.
// Layout: NPlayerTargeting::CTargetPoint (Ego_r.pdb, 28 bytes): PThing +0x00, Index +0x08, TargetingPosition +0x0C,
//   FrameRejected +0x18. CThingCompare_BestForTargeting2: Hero +0x00, VectorCompare +0x04, EnemyPreferenceFactor +0x30.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER
#define FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES
#include <math.h>
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCompare_BestForTargeting2.h"

using NPlayerTargeting::CTargetPoint;

#ifdef _MSC_VER
#pragma auto_inline(off)   // retail calls it
#endif
bool CThingCompare_BestForTargeting2::operator()(const NPlayerTargeting::CTargetPoint& a, const NPlayerTargeting::CTargetPoint& b) const
{
    const CThing* thingA = a.PThing.Get();
    const CThing* thingB = b.PThing.Get();
    float multiplierA = GetThingCompareMultiplier(thingA);
    float multiplierB = GetThingCompareMultiplier(thingB);
    C3DVector posA = a.TargetingPosition;
    C3DVector posB = b.TargetingPosition;
    float valueA = VectorCompare.GetCompareValueForPoint(posA) * multiplierA;
    if (valueA - VectorCompare.GetCompareValueForPoint(posB) * multiplierB > DELTA_NOTIONAL_ZERO)
        return true;
    return false;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

// ---- 0x0080AD90 ----
namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp);   // 0x0080A480

template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __adjust_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __len, _Tp __val, _Compare __comp)
{
    _Distance __topIndex = __holeIndex;
    _Distance __secondChild = 2 * __holeIndex + 2;
    while (__secondChild < __len) {
        if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
            __secondChild--;
        *(__first + __holeIndex) = *(__first + __secondChild);
        __holeIndex = __secondChild;
        __secondChild = 2 * (__secondChild + 1);
    }
    if (__secondChild == __len) {
        *(__first + __holeIndex) = *(__first + (__secondChild - 1));
        __holeIndex = __secondChild - 1;
    }
    __push_heap(__first, __holeIndex, __topIndex, __val, __comp);
}

template void __fastcall __adjust_heap(CTargetPoint*, int, int, CTargetPoint, CThingCompare_BestForTargeting2);
}

// ---- 0x0080BAB0 ----
namespace std {
template <class _RandomAccessIterator, class _Compare>
void __fastcall make_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x0080B810
template <class _RandomAccessIterator, class _Tp, class _Compare, class _Distance>
void __fastcall __pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _RandomAccessIterator __result,
                           _Tp __val, _Compare __comp, _Distance*);                                  // 0x0080B210
template <class _RandomAccessIterator, class _Compare>
void __fastcall sort_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _Compare __comp);   // 0x0080B9F0

template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last, _Tp*,
                               _Compare __comp)
{
    make_heap(__first, __middle, __comp);
    for (_RandomAccessIter __i = __middle; __i < __last; ++__i)
        if (__comp(*__i, *__first))
            __pop_heap(__first, __middle, __i, _Tp(*__i), __comp, (int*)0);
    sort_heap(__first, __middle, __comp);
}

template void __fastcall __partial_sort(CTargetPoint*, CTargetPoint*, CTargetPoint*, CTargetPoint*,
                                        CThingCompare_BestForTargeting2);
}

// ---- 0x0080BD30 ----
namespace std {
template <class _Tp, class _Compare>
inline const _Tp& __median(const _Tp& __a, const _Tp& __b, const _Tp& __c, _Compare __comp)
{
    if (__comp(__a, __b))
        if (__comp(__b, __c))
            return __b;
        else if (__comp(__a, __c))
            return __c;
        else
            return __a;
    else if (__comp(__a, __c))
        return __a;
    else if (__comp(__b, __c))
        return __c;
    else
        return __b;
}
template <class _RandomAccessIter, class _Tp, class _Compare>
_RandomAccessIter __fastcall __unguarded_partition(_RandomAccessIter __first, _RandomAccessIter __last, _Tp __pivot,
                                                   _Compare __comp);                                 // 0x0080A1B0
template <class _RandomAccessIter, class _Compare>
void __fastcall partial_sort(_RandomAccessIter __first, _RandomAccessIter __middle, _RandomAccessIter __last,
                             _Compare __comp);                                                       // 0x0080BCB0

template <class _RandomAccessIter, class _Tp, class _Size, class _Compare>
void __fastcall __introsort_loop(_RandomAccessIter __first, _RandomAccessIter __last, _Tp*, _Size __depth_limit,
                                 _Compare __comp)
{
    _RandomAccessIter __cut;
    while (__last - __first > 16) {
        if (__depth_limit == 0) {
            partial_sort(__first, __last, __last, __comp);
            return;
        }
        --__depth_limit;
        __cut = __unguarded_partition(__first, __last,
                                      _Tp(__median(*__first, *(__first + (__last - __first) / 2), *(__last - 1), __comp)),
                                      __comp);
        __introsort_loop(__cut, __last, (_Tp*)0, __depth_limit, __comp);
        __last = __cut;
    }
}

template void __fastcall __introsort_loop(CTargetPoint*, CTargetPoint*, CTargetPoint*, int,
                                          CThingCompare_BestForTargeting2);
}
