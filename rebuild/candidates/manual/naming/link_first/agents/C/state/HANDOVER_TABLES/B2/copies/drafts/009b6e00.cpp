// CArray::DeallocateUnusedMemory() -- Release spare capacity while retaining every live element.
// Leaf: ?DeallocateUnusedMemory@?$CArray@K@@QAEXXZ
// Identity: Own CDefinitionManager::RemoveUnusedMemory009ae5f0 trims GlobalIndices; reserve009b4030, rangeinsert009b4240, DeallocateMemory009b4a90. PDB original CArray method and real STLport base templates.
// Layout: CArray inherits twelve-byte vector; each type and stride derived independently from own callers.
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
template void CArray<unsigned long>::DeallocateUnusedMemory();
