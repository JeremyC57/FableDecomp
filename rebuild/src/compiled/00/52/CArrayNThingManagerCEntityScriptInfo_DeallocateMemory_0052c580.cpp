// CArray<NThingManager::CEntityRuntimePersistence::CEntityScriptInfo>::DeallocateMemory() -- release the storage: erase every element, then swap the storage out into an empty array
// Leaf: ?DeallocateMemory@?$CArray@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0052C580, length 123 bytes (+ int3 padding); called twice by CEntityRuntimePersistence::Clear 0x005236F0.
// Callees: __copy 0x0052BD10, __destroy_aux 0x0052BD70 (both `__fastcall`), free 0x00BFEA14.
// Form: the body of the landed CArray<CCharString>::DeallocateMemory 0x009D3FB0, on the real element type.
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
typedef NThingManager::CEntityRuntimePersistence::CEntityScriptInfo TElement;
template<class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
template void CArray<TElement>::DeallocateMemory();
