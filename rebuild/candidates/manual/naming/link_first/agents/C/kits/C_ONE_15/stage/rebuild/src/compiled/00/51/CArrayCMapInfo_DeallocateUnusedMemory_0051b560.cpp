// CArray<CMapInfo>::DeallocateUnusedMemory() -- shrink the map-info array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and swap the temporary in
// Leaf: ?DeallocateUnusedMemory@?$CArray@VCMapInfo@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051B560, length 180 bytes (+ int3 padding); called from the CWorldMap TU (0x0050997B).
// The manifest's CArray<std::pair<unsigned long,...>> label is propagated; the 0x38E38E39 / `sar 4` reciprocal is the 72-byte
// CMapInfo stride (landed CWorldMap::DeleteAllLevels 0x005022F0 models the same vector).
// Callees: vector<CMapInfo>::reserve 0x00519800 (on the temporary), vector<CMapInfo>::_M_range_insert(pos, first, last,
// forward_iterator_tag) 0x00519CD0, CArray<CMapInfo>::DeallocateMemory 0x0051A350, the range destroy 0x00515250 (__fastcall
// first, last, tag; the temporary's inline destructor), free 0x00BFEA14.
// Shape: the text of landed 0x009B79B0 (the same member for pair<unsigned long, CSubDefInfo>): `capacity() > size()`, an exactly reserved temporary, insert,
//   DeallocateMemory, swap. The shared header's reserve and _M_range_insert bodies stay in view (out of line): only then the compiler knows that the temporary does
//   not escape and drops the stores back into it. Their copies are byte for byte 0x00519800 and 0x00519CD0. Both empty tags share frame byte 3.
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "rebuild_abi.h"
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT
#define FABLE_RETAIL_STLP_VECTOR_RANGE_INSERT_POINTER_RANGE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CArray.h"
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CMAPINFO_ASSIGN_BODY      // operator= is the pick-any function 0x00513BF0
#define FABLE_RETAIL_CMAPINFO_LOADBINARY
#include "engine/CMapInfo.h"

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
template void CArray<CMapInfo>::DeallocateUnusedMemory();
