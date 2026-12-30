// CArray<std::pair<unsigned long, CAnimationEntry> >::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3920, length 180 bytes (+ int3 padding); tail-called by the landed CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess>::SortAndTrim 0x005DEDC0 (the
// CAnimationSet::Anims map); `imul 66666667h ; sar 3` is the 20-byte stride.
// Callees: vector::reserve 0x005E2B30 (on the temporary), vector::_M_range_insert(pos, first, last, forward_iterator_tag)
// 0x005E2C20, CArray::DeallocateMemory 0x005E3170, the range destroy 0x00454404 (__fastcall first, last, tag), free 0x00BFEA14.
// Shape: the CArray<CMapInfo>::DeallocateUnusedMemory 0x0051B560 form: `capacity() > size()` computes the size first (ecx) and
// compares unsigned (`jbe`); the temporary's inline constructor zeroes its three words (immediate stores) after the size push;
// the hand-over detaches the old start/finish through `Exchange(slot, new)` and destroys + frees the old range (a real
// `swap(temp)` + inline temporary destructor keeps dead stores into the escaped temporary). Both empty tags share frame byte 3.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
#include "engine/CArray.h"

typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;
template <class P> P Exchange(P& slot, P value) { P old = slot; slot = value; return old; }
namespace std { template <> void vector<CEntryPair>::reserve(size_type); }                 // out of line in retail, 0x005E2B30
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
// STLport's _M_clear in size mode, as its own copy in retail (0x00471A4F); _M_range_insert expands it.
template <> inline void std::vector<CEntryPair>::_M_clear()
{
    std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type());
    if (this->_M_start != 0)
        free(this->_M_start);
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
struct CEntryRange {                                                                       // the temporary: the three words of an array, without a destructor
    CEntryPair* Start; CEntryPair* Finish; CEntryPair* EndOfStorage;
    CEntryRange() : Start(0), Finish(0), EndOfStorage(0) { }
    std::vector<CEntryPair>& Vector() { return *reinterpret_cast<std::vector<CEntryPair>*>(this); }
};

template <class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CEntryRange temp;
        temp.Vector().reserve(this->size());
        temp.Vector().insert(temp.Start, this->begin(), this->end());
        DeallocateMemory();                                                                // 0x005E3170
        T* p = Exchange(this->_M_start, temp.Start);
        T* l = Exchange(this->_M_finish, temp.Finish);
        this->_M_end_of_storage._M_data = temp.EndOfStorage;
        std::__destroy_aux(p, l, std::__false_type());
        if (p)
            free(p);
    }
}
template void CArray<CEntryPair>::DeallocateUnusedMemory();
