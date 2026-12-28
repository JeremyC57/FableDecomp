// CArray<unsigned char>::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@E@@QAEXXZ
// Grade: RELOCATION_MATCH (agent902) -- the agent422 recipe (0x00A74EA0): STLport vector base + `CArray<T> temp;
//   temp.reserve(size()); temp.insert(temp.begin(), begin(), end()); DeallocateMemory(); swap(temp);` with the
//   shared header's bodies of reserve and the forward _M_range_insert in sight (equal to 0x009B4E20 / 0x009B3630): VC7.1 then
//   treats the temporary as uncaptured and folds swap + ~_Vector_base into "load the old start, take the temporary's three
//   words, free the old start" (retail's order; the Exchange hand-over loaded the temporary's start first).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B5DB0, length 129 bytes (+ int3 padding); called from CDefinitionManager::SaveBinaryDefinitions (0x009AFA86) and
// CCompressorZlib::InternalCompress (0x00A3AE5B, landed); byte element, so size/capacity are plain differences.
// Callees: vector::reserve 0x009B4E20 (on the temporary), the member template vector::_M_range_insert<const unsigned char*>(pos,
// first, last, forward_iterator_tag) 0x009B3630, CArray::DeallocateMemory 0x009B4AE0, free 0x00BFEA14.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_PTRS
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "stlport/fable_containers.h"
#include "engine/CArray.h"

template<class T> void CArray<T>::DeallocateUnusedMemory()
{
    if (this->capacity() > this->size()) {
        CArray<T> temp;
        temp.reserve(this->size());
        const CArray<T>& source = *this;
        temp.insert(temp.begin(), source.begin(), source.end());   // _M_range_insert<const T*>
        DeallocateMemory();
        this->swap(temp);
    }
}
template void CArray<unsigned char>::DeallocateUnusedMemory();
