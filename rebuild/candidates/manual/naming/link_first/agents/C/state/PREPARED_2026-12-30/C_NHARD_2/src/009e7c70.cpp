// CArray<std::pair<CCharString, CSymbolMap::CSymbolInfo> >::DeallocateUnusedMemory(): shrink the array to fit. With spare capacity, the elements go into
// an exactly reserved temporary, the old storage is released and the temporary's storage is taken over.
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E7C70, length 152 bytes. Callers: CSymbolMap rows 0x009E5290, 0x009E5C30, 0x009E5C90.
// Callees: vector::reserve 0x009E72C0, vector::_M_range_insert 0x009E73F0, CArray::DeallocateMemory 0x009E7680, __destroy_aux 0x006FBCC0, free 0x00BFEA14.
// Shape: the body of the sibling rows 0x006FD0B0 and 0x009B6EB0 on the shared vector: `insert` of the whole range, then `swap(temp)`; the temporary is
//   destroyed at the end of the block.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CSymbolMap.h"
#include "engine/CArray.h"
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
template void CArray<std::pair<CCharString, CSymbolMap::CSymbolInfo> >::DeallocateUnusedMemory();
