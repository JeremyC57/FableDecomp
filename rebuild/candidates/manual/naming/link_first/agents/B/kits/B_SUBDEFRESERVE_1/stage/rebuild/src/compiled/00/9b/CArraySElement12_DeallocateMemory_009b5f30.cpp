// CArray<std::pair<unsigned long, CDefClassBase::CSubDefInfo> >::DeallocateMemory() -- release the array's storage: when it holds any capacity, erase every element and swap the storage out into an empty array, whose destructor frees the block
// Leaf: ?DeallocateMemory@?$CArray@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B5F30, length 90 bytes.
// Name: Ego_r.pdb 0x00B0D4A0 / FableWin.pdb 0x03068660 ?DeallocateMemory@?$CArray@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@@QAEXXZ;
//   its caller CArray<pair<unsigned long, CSubDefInfo> >::DeallocateUnusedMemory 0x009B79B0 (call 0x009B7A1B) is that array's
//   (the old SElement12 element was descriptive: the 12-byte stride is the sub-def pair).
// Callees: the random-access __copy<pair*, pair*, int> 0x009B1620 (__fastcall: first in ecx, last in edx, result + the iterator
//          category tag + the Distance* on the stack), free 0x00BFEA14.
// Shape: the landed CArray<CCharString>::DeallocateMemory 0x009D3FB0 on the shared headers:
//   `if (capacity() > 0) { clear(); CArray<T> empty; swap(empty); }` with clear() = erase(begin(), end()) =
//   `_M_finish = copy(end, end, begin)` (copy -> __copy_ptrs(__false_type) -> the out-of-line random-access __copy,
//   FABLE_RETAIL_STLP_COPY_NOINLINE), the destroy of the trivially destructible tail folding away; the swap with the empty
//   temporary detaches the three pointers and the temporary's destructor frees the block (`if (_M_start) free`).
#include "rebuild_abi.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CArray.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
template<class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
template void CArray<std::pair<unsigned long, CDefClassBase::CSubDefInfo> >::DeallocateMemory();
