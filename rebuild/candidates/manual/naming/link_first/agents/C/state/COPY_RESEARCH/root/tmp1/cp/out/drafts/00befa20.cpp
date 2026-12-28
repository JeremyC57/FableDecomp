// std::__introsort_loop(CDecalEntry* first, CDecalEntry* last, CDecalEntry*, int depth_limit, CDecalEntryLess comp) -- introsort of the ((long, long), CEngineTextureDecal) entries down to 16-element runs: median-of-three partition, recurse on the right part, heap-sort fallback when the depth budget runs out
// Leaf: ??$__introsort_loop@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEFA20, 405 bytes, `ret 0Ch` (value-type pointer, depth limit, comparator).
// Callees: __unguarded_partition @ 0x00BEEC60 (landed), __partial_sort @ 0x00BEF700, malloc @ 0x00BFEA0E and the blend
// descriptors' __uninitialized_copy @ 0x005BAF28 (the pivot's inline vector copy constructor; same-TU stand-in body
// here), itself.
// Label: the manifest's "std_make_heap_build_loop" is propagated. The name is bound by the landed caller 0x00BEFC20
// (reloc_bindings: ??$__introsort_loop@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@U12@HV?$CKeyPairCompareLess@...);
// the twin over the CCompositeSurfaceInfo map is 0x00BEF1D0 (landed). Element: see 0x00BEE320.
// Shape: STLport 4.6 __introsort_loop (__stl_threshold 16, the 28-byte distance via the 0x92492493 reciprocal);
// __median and partial_sort inline; the pivot T(...) is copy-constructed in its outgoing slot.
#include <new>
#include <stddef.h>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"

namespace std {
// Inline-budget: auto_inline(off) round the __uninitialized_copy body: Fable.exe calls 0x005BAF28 from the pivot's copy; expanded, the function has 307 bytes for 405.
#ifdef _MSC_VER
#pragma optimize("s", on)                              // the homes 0x005BAF28, 0x005BAA6B and 0x005BB346 are the size form
#pragma auto_inline(off)
#endif
// The STLport __uninitialized_copy 0x005BAF28 of the blend descriptors: out of line in retail, the tag is never read.
template <> inline CCompositeBlendDesc* __uninitialized_copy(const CCompositeBlendDesc* first, const CCompositeBlendDesc* last,
                                                      CCompositeBlendDesc* result, const __false_type&)
{
    CCompositeBlendDesc* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
template <> inline CCompositeBlendDesc* allocator<CCompositeBlendDesc>::allocate(size_t n, const void*) { return n != 0 ? (CCompositeBlendDesc*)malloc(n * sizeof(CCompositeBlendDesc)) : 0; }

template <> inline _Vector_base<CCompositeBlendDesc, allocator<CCompositeBlendDesc> >::_Vector_base(size_t n, const allocator<CCompositeBlendDesc>& a)
    : _M_start(0), _M_finish(0), _M_end_of_storage(a, 0)
{
    _M_start = _M_end_of_storage.allocate(n);
    _M_finish = _M_start;
    _M_end_of_storage._M_data = _M_start + n;
}
template <> inline vector<CCompositeBlendDesc, allocator<CCompositeBlendDesc> >::vector(const vector& x)
    : _Vector_base<CCompositeBlendDesc, allocator<CCompositeBlendDesc> >(x.size(), x.get_allocator())
{
    this->_M_finish = __uninitialized_copy((const CCompositeBlendDesc*)x._M_start, (const CCompositeBlendDesc*)x._M_finish, this->_M_start, __false_type());
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
}   // namespace std

// Ego_r.pdb CEngineTextureDecal (20 bytes in retail: the STLport vector is 12).
class CEngineTextureDecal {
public:
    long OriginalTextureIndex;                      // +0x00
    long DecalID;                                   // +0x04
    std::vector<CCompositeBlendDesc, std::allocator<CCompositeBlendDesc> > OverlaidBlends;   // +0x08
};

typedef std::pair<long, long> CDecalKey;
typedef std::pair<CDecalKey, CEngineTextureDecal> CDecalEntry;   // 0x1c bytes

// The vector map's key order (an empty functor passed by value): the lexicographic pair<long, long> compare.
template <class K, class V> class CKeyPairCompareLess {
public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
    bool operator()(const K& a, const std::pair<K, V>& b) const { return a < b.first; }
    bool operator()(const std::pair<K, V>& a, const K& b) const { return a.first < b; }
};
typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

namespace std {
template <class T, class Compare>
inline const T& __median(const T& a, const T& b, const T& c, Compare comp)
{
    if (comp(a, b))
        if (comp(b, c))
            return b;
        else if (comp(a, c))
            return c;
        else
            return a;
    else if (comp(a, c))
        return a;
    else if (comp(b, c))
        return c;
    else
        return b;
}

template <class RandomAccessIter, class T, class Compare>
RandomAccessIter __unguarded_partition(RandomAccessIter first, RandomAccessIter last, T pivot, Compare comp);   // 0x00BEEC60

template <class RandomAccessIter, class T, class Compare>
void __partial_sort(RandomAccessIter first, RandomAccessIter middle, RandomAccessIter last, T*, Compare comp);   // 0x00BEF700

template <class RandomAccessIter, class Compare>
inline void partial_sort(RandomAccessIter first, RandomAccessIter middle, RandomAccessIter last, Compare comp)
{
    __partial_sort(first, middle, last, (CDecalEntry*)0, comp);
}

#define __stl_threshold 16

template <class RandomAccessIter, class T, class Size, class Compare>
void __introsort_loop(RandomAccessIter first, RandomAccessIter last, T*, Size depth_limit, Compare comp)
{
    while (last - first > __stl_threshold) {
        if (depth_limit == 0) {
            partial_sort(first, last, last, comp);
            return;
        }
        --depth_limit;
        RandomAccessIter cut =
            __unguarded_partition(first, last,
                                  T(__median(*first, *(first + (last - first) / 2), *(last - 1), comp)),
                                  comp);
        __introsort_loop(cut, last, (T*)0, depth_limit, comp);
        last = cut;
    }
}
}   // namespace std

template void std::__introsort_loop(CDecalEntry*, CDecalEntry*, CDecalEntry*, int, CDecalEntryLess);