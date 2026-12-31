// Leaf: ?DeallocateMemory@?$CArray@VCBufferChunk@CFileInstaller@@@@QAEXXZ
// CArray<SStringPair8>::DeallocateMemory() -- releases the storage of an array of 8-byte {CCharString, value}
// records: out-of-line erase, then the detached range is destroyed out of line before the block is freed.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C76D0, length 85 bytes.
// Callees: CArray<SStringPair8>::Erase(first, last) 0x009C7150 (__fastcall),
//          DestroyRange(first, last, allocator) 0x009C6D60 (__fastcall; the empty allocator is a one-byte temporary
//          homed in the `push ecx` frame slot, `lea eax,[esp+0Bh]`), free 0x00BFEA14.
// The manifest label (CArray<std::pair<CCharString,...>>) names the 8-byte stride (`sar 3`) element.
// Retail CArray<T> (the engine's VC6-era vector: {first, last, end_of_storage}, 12 bytes). DeallocateMemory()
// releases the storage: when there is any capacity it erases every element (erase(begin(), end()) is
// `last = copy(end, end, begin)` plus the destruction of what the copy left behind), detaches the block, zeroes
// the three pointers, destroys the detached range and frees the block (the null test is explicit in the source).
// Non-trivial T: the detached range [p, l) is handed to the out-of-line destroy before the free.
// Store order: the detach is written through a reference (`Exchange(slot, 0)`); a store through a `T*&` is opaque
// to VC7.1's alias analysis, so the following member load is not hoisted above it and the preceding `last =`
// store is not eliminated as dead (plain stores let the compiler reorder/elide both).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"
template<class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
template void CArray<CFileInstaller::CBufferChunk>::DeallocateMemory();
