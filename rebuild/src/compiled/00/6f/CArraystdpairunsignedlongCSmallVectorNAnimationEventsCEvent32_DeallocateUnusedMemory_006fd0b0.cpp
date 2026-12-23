// CArray<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent,32> > >::DeallocateUnusedMemory() -- shrink the array to fit: when it has spare capacity, copy the elements into an exactly reserved temporary, release the old storage and adopt the temporary's
// Leaf: ?DeallocateUnusedMemory@?$CArray@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FD0B0, length 178 bytes (+ int3 padding); called from the NAnimationEvents manager load (0x006FA9BE, inside CManager::Load 0x006FA4E0); `imul 2AAAAAABh ; sar 1` is
// the 12-byte stride of std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent,32> > (the copy 0x006FBC50 label).
// Callees: vector::reserve 0x006FC2D0 (on the temporary), vector::_M_range_insert(pos, first, last, forward_iterator_tag)
// 0x006FC950, CArray::DeallocateMemory 0x006FC620, the range destroy 0x006FB8A0 (__fastcall first, last, tag), free 0x00BFEA14.
// Shape: the CArray<CMapInfo>::DeallocateUnusedMemory 0x0051B560 form: `capacity() > size()` computes the size first (ecx) and
// compares unsigned (`jbe`); the temporary's inline constructor zeroes its three words (immediate stores) after the size push;
// the hand-over detaches the old start/finish through `Exchange(slot, new)` and destroys + frees the old range (a real
// `swap(temp)` + inline temporary destructor keeps dead stores into the escaped temporary). Both empty tags share frame byte 3.
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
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
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
#include "engine/CArray.h"
#pragma auto_inline(off)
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
template void CArray<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > >::DeallocateUnusedMemory();
