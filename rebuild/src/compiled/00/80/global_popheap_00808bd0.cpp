// _global::__pop_heap(PairVectorLong* first, PairVectorLong* last, PairVectorLong* result, PairVectorLong value, CCompareTargetedPositionsForFirstPersonTargeting comp, long*) -- SGI pop_heap core for the first-person targeting position heap: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@VC3DVector@@J@std@@U12@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x7d379cc8@@H@std@@YIXPAU?$pair@VC3DVector@@J@0@00U10@VCCompareTargetedPositionsForFirstPersonTargeting@?A0x7d379cc8@@PAH@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00808BD0, length 165 bytes, `ret 44h` (result, the 16-byte value, the 0x2c-byte
//   comparator and the distance pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Identity: the manifest name `_Pop_heap<pair<C3DVector,long>*,int,pair<C3DVector,long>,CCompareTargetedPositionsForFirstPersonTargeting>`
//   is right; callers 0x00808E28 (the __pop_heap_aux front end 0x00808DB0) and 0x0080AD16. TU neighbours: __adjust_heap
//   0x008082C0, __unguarded_linear_insert 0x008074A0 (landed, same element and comparator model).
// Callee: __adjust_heap<pair<C3DVector,long>*, int, pair<C3DVector,long>, CCompare...> @ 0x008082C0 (`ret 40h`).
// Layout: pair<C3DVector, long> = 16 bytes; the comparator wraps the 0x2c-byte CVectorCompare_BestForTargeting (PDB:
//   AnchorPos, PreferredLine, four floats, CompareInXYPlane).
// Shape: `*result = *first` is the pair's implicit (trivial) assignment, four dwords through edi; the by-value comparator and
//   value are rebuilt in the argument area member by member through ecx (C3DVector has a memberwise user copy constructor,
//   so the implicit copy constructors of the comparator and STLport's explicit pair copy constructor are memberwise; the
//   trailing bool goes through cl); the count is `(last - first) >> 4`.
// B_SH_FPTARGETSORT (2026-12-22): the row-local pair and comparator are std::pair<C3DVector, long> and the class of the anonymous namespace, and the function is an explicit instantiation of the STLport template. Bytes unchanged.
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING
#define FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_BODIES
#include "stlport/fable_containers.h"
#include "engine/CVectorCompare_BestForTargeting.h"
namespace {
class CCompareTargetedPositionsForFirstPersonTargeting {
public:
    CVectorCompare_BestForTargeting VectorCompare;         // +0x00, 0x2C bytes
    bool operator()(const std::pair<C3DVector, long>& a, const std::pair<C3DVector, long>& b) const
    {
        return VectorCompare.GetCompareValueForPoint(a.first) > VectorCompare.GetCompareValueForPoint(b.first);
    }
};
}
typedef std::pair<C3DVector, long> TElem;
typedef CCompareTargetedPositionsForFirstPersonTargeting TLess;
namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __adjust_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __len, _Tp __val, _Compare __comp);   // 0x008082C0
template <class _RandomAccessIterator, class _Tp, class _Compare, class _Distance>
void __fastcall __pop_heap(_RandomAccessIterator __first, _RandomAccessIterator __last, _RandomAccessIterator __result, _Tp __val,
                           _Compare __comp, _Distance*)
{
    *__result = *__first;
    __adjust_heap(__first, _Distance(0), _Distance(__last - __first), __val, __comp);
}
template void __fastcall __pop_heap(TElem*, TElem*, TElem*, TElem, TLess, int*);
}
