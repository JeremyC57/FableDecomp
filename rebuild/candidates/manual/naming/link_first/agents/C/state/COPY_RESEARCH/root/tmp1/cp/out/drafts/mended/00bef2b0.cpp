// std::__linear_insert(CDecalEntry* first, CDecalEntry* last, CDecalEntry val, CDecalEntryLess comp) -- insertion step: a new minimum shifts [first, last) up one slot and lands at first, anything else takes the unguarded linear insert
// Leaf: ??$__linear_insert@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BEF2B0, 156 bytes, `ret 20h` (the 28-byte value + the empty comparator).
// Callees: __copy_backward @ 0x00BEE4E0 (landed), vector<CCompositeBlendDesc>::operator= @ 0x006CADE0 and copy
// constructor @ 0x005BB346 (out of line here), __unguarded_linear_insert @ 0x00BEE320 (this chunk), free @ 0x00BFEA14.
// Label: the manifest's "Std_Vector_InsertWithCompare" is descriptive; caller: __insertion_sort @ 0x00BEF640 (this chunk).
// Element: see 0x00BEE320. Shape: STLport 4.6 __linear_insert verbatim (`if (comp(val, *first)) { copy_backward(first,
// last, last + 1); *first = val; } else __unguarded_linear_insert(last, val, comp);`, the implicit pair assignment and
// copy inline); copy_backward's random_access_iterator_tag is homed in the dead comparator slot. Retail keeps the value's
// key words in ebx/ebp from entry: that needs the visible bodies of the blend vector's copy constructor 0x005BB346 and
// operator= 0x006CADE0 (the value's address only reaches them through &val.second.OverlaidBlends); declared only, the
// value is address-exposed and its key is re-read from the argument slot (164 bytes).
#include <new>
#include <stddef.h>
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "engine/CCompositeBlendDesc.h"
#include "stlport/fable_containers.h"

namespace std {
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
// Inline-budget: noinline -- retail calls the copy constructor 0x005BB346 from the value's pair copy; the visible body keeps the key words in registers.
template <>
#ifdef _MSC_VER
__declspec(noinline)
#endif
vector<CCompositeBlendDesc, allocator<CCompositeBlendDesc> >::vector(const vector& x)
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
};
typedef CKeyPairCompareLess<CDecalKey, CEngineTextureDecal> CDecalEntryLess;

namespace std {
template <class BidirectionalIter1, class BidirectionalIter2, class Distance>
BidirectionalIter2 __copy_backward(BidirectionalIter1 first, BidirectionalIter1 last, BidirectionalIter2 result,
                                   const random_access_iterator_tag&, Distance*);   // 0x00BEE4E0

template <class BidirectionalIter1, class BidirectionalIter2>
inline BidirectionalIter2 copy_backward(BidirectionalIter1 first, BidirectionalIter1 last, BidirectionalIter2 result)
{
    return __copy_backward(first, last, result, random_access_iterator_tag(), (ptrdiff_t*)0);
}

template <class RandomAccessIter, class T, class Compare>
void __unguarded_linear_insert(RandomAccessIter last, T val, Compare comp);   // 0x00BEE320

template <class RandomAccessIter, class T, class Compare>
void __linear_insert(RandomAccessIter first, RandomAccessIter last, T val, Compare comp)
{
    if (comp(val, *first)) {
        copy_backward(first, last, last + 1);
        *first = val;
    }
    else
        __unguarded_linear_insert(last, val, comp);
}
}   // namespace std

template void std::__linear_insert(CDecalEntry*, CDecalEntry*, CDecalEntry, CDecalEntryLess);