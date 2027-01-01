// CArray::DeallocateUnusedMemory() -- Release spare capacity while retaining every live element.
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@KK@std@@@@QAEXXZ
// Identity: CBankFile::PostInitEntries 0x009CFB70 trims SymbolCRCIndices with it. It calls reserve 0x009B4EB0, _M_range_insert 0x009B54E0 and
//   CArray::DeallocateMemory 0x009B5FB0; CArray is the class of the PDBs, derived from STLport's vector (12 bytes).
// Layout: stlport/fable_containers.h and engine/CArray.h; no class of this file's own. The switches below select the STLport 4.6 text that Fable.exe's
//   three callees have. FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_COPY_CALL: _M_range_insert calls copy() 0x009B3A10 and the two copies into new storage are the
//   instance over pair<unsigned long, unsigned long>* 0x009B2620.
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

// 0x009B5FB0
template<class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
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
