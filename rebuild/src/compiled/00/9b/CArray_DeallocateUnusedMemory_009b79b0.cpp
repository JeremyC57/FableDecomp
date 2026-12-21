// CArray::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B79B0, length 153 bytes (+ int3 padding); called by the landed CDefinitionManager::RemoveUnusedMemory 0x009AE5F0 on each instantiated def's
// sub-def table (its GetSubDefInfo slot 24). Name: Ego_r.pdb 0x00B0D700 / FableWin.pdb 0x03064190
//   ?DeallocateUnusedMemory@?$CArray@U?$pair@KVCSubDefInfo@CDefClassBase@@@std@@@@QAEXXZ (STLport's pair is a struct).
// Callees: vector::reserve 0x009B4D80 (on the temporary), vector::_M_range_insert<pair*>(pos, first, last, forward_iterator_tag)
// 0x009B5310 (non-const begin()/end()), CArray::DeallocateMemory 0x009B5F30, free 0x00BFEA14.
// Shape: the agent422 recipe (0x00A74EA0) on the shared headers: `CArray<T> temp; temp.reserve(size());
//   temp.insert(temp.begin(), begin(), end()); DeallocateMemory(); swap(temp);` with reserve, _M_allocate_and_copy and the
//   forward _M_range_insert visible but out of line (fable_containers.h opt-ins) and the out-of-line DeallocateMemory a same-TU
//   noinline body: VC7.1 then treats the temporary as uncaptured and folds swap + ~_Vector_base into "load the old start, take the
//   temporary's three words, free the old start" (retail's order). The emitted reserve / _M_allocate_and_copy / _M_range_insert /
//   __copy / __copy_backward / DeallocateMemory copies equal retail's 0x009B4D80 / 0x009B2780 / 0x009B5310 / 0x009B1620 / 0x009B18E0 /
//   0x009B5F30.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_OUTOFLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CArray.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"

#pragma auto_inline(off)
// CArray::DeallocateMemory -- out of line in retail (0x009B5F30); same-TU noinline body (the landed 0x009D3FB0 form).
template<class T> __declspec(noinline) void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
#pragma auto_inline(on)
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
template void CArray<std::pair<unsigned long, CDefClassBase::CSubDefInfo> >::DeallocateUnusedMemory();
