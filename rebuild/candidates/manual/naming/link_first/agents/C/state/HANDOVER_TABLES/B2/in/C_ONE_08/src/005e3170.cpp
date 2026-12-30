// CArray<std::pair<unsigned long, CAnimationEntry> >::DeallocateMemory() -- release the array's storage: erase every element, detach and zero the three pointers, destroy the detached range and free the block
// Leaf: ?DeallocateMemory@?$CArray@U?$pair@KVCAnimationEntry@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3170, length 123 bytes (+ int3 padding); the only caller is CArray<...>::DeallocateUnusedMemory 0x005E3920 (tail-called by the landed CVectorMap<unsigned long,
// CAnimationEntry>::SortAndTrim 0x005DEDC0); `imul 66666667h ; sar 3` is the 20-byte stride.
// Callees: the element copy-down 0x005E18B0 (__fastcall: first in ecx, last in edx, result + an empty tag + a null word on the
// stack), the range destroy 0x00454404 (__fastcall first, last, tag), free 0x00BFEA14.
// Shape: the CArray<CMapInfo>::DeallocateMemory 0x0051A350 form (same TU-independent template): erase(begin(), end()) is
// `copy(end, end, begin)` + the destroy of the left-over tail + the finish store; the detach goes through `Exchange(slot, 0)`
// (a store through a `T*&` keeps the member reload after it); both empty tags are one-byte temporaries homed in the
// `push ecx` frame word.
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

template <class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        T* p = Exchange(this->_M_start, (T*)0);
        T* l = Exchange(this->_M_finish, (T*)0);
        this->_M_end_of_storage._M_data = 0;
        std::__destroy_aux(p, l, std::__false_type());
        if (p)
            free(p);
    }
}
template void CArray<CEntryPair>::DeallocateMemory();
