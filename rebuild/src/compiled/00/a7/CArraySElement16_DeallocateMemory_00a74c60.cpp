// Leaf: ?DeallocateMemory@?$CArray@VC2DLineF@@@@QAEXXZ
// CArray<C2DLineF>::DeallocateMemory() -- releases the storage of an array of lines (16 bytes; Ego_r.pdb and FableWin.pdb have the name)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A74C60, length 56 bytes.
// Callees: std::vector<C2DLineF>::erase(first, last) 0x00A748E0, free 0x00BFEA14.
// With capacity it erases every element, takes the block out of the array, sets the three pointers to zero and frees the block.
// capacity() > 0 after the shift is `test ; jbe`.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
extern "C" void __cdecl free(void* block);              // 0x00BFEA14

template <class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->erase(this->begin(), this->end());
        T* p = this->_M_start;
        this->_M_start = 0;
        this->_M_finish = 0;
        this->_M_end_of_storage._M_data = 0;
        if (p)
            free(p);
    }
}
template void CArray<C2DLineF>::DeallocateMemory();
