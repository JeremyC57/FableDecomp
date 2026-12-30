// CArray<std::pair<unsigned long, CAnimationEntry> >::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3920, length 180 bytes (+ int3 padding); tail-called by the landed CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess>::SortAndTrim 0x005DEDC0 (the
// CAnimationSet::Anims map); `imul 66666667h ; sar 3` is the 20-byte stride.
// Callees: vector::reserve 0x005E2B30 (on the temporary), vector::_M_range_insert(pos, first, last, forward_iterator_tag)
// 0x005E2C20, CArray::DeallocateMemory 0x005E3170, the range destroy 0x00454404 (__fastcall first, last, tag), free 0x00BFEA14.
// Shape: `capacity() > size()` computes the size first (ecx) and compares unsigned (`jbe`); a CArray temporary is reserved to the exact
// size and filled, the old storage goes (DeallocateMemory, called), and swap takes the temporary's three words. vector::reserve has its
// body in sight here: when it is only declared, the compiler takes it that the call may keep the address of the temporary, and stores its
// three words again before the destructor, which Fable.exe does not do. Both empty tags share frame byte 3.
// TU: CArray<..>::DeallocateMemory 0x005E3170 stands here too (its row includes this file); Fable.exe calls it.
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
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_PAIR_ULONG_CANIMATIONENTRY_SIZE_BODY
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
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template <> inline void std::vector<CEntryPair>::_M_clear()
{
    std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type());
    if (this->_M_start != 0)
        free(this->_M_start);
}
template <> inline std::vector<CEntryPair>::~vector() { std::__destroy_aux(this->_M_start, this->_M_finish, std::__false_type()); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template<class T> __declspec(noinline) void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
template<class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CArray<T> temp;
        temp.reserve(this->size());
        temp.insert(temp.begin(), this->begin(), this->end());
        DeallocateMemory();
        this->swap(temp);
    }
}
template void CArray<CEntryPair>::DeallocateUnusedMemory();
