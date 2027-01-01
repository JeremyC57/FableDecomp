// CArray::DeallocateUnusedMemory() -- Release spare capacity while retaining every live element.
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@KK@std@@@@QAEXXZ
// Identity: Own CBankFile::PostInitEntries009cfb70 trims SymbolCRCIndices; reserve009b4eb0, rangeinsert009b54e0, DeallocateMemory009b5fb0. PDB original CArray method and real STLport base templates.
// Layout: CArray inherits twelve-byte vector; each type and stride derived independently from own callers.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_CALL
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#include "stlport/fable_containers.h"
#include "engine/CArray.h"

#pragma auto_inline(off)
// CArray::DeallocateMemory: out of line in Fable.exe (0x009B5FB0), its body in view here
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
        temp.insert(temp.begin(), static_cast<const T*>(this->begin()), static_cast<const T*>(this->end()));
        DeallocateMemory();
        this->swap(temp);
    }
}
template void CArray<std::pair<unsigned long, unsigned long> >::DeallocateUnusedMemory();
