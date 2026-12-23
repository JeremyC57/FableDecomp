// CArray<pair<unsigned long, CSmallVector<CEvent,32> > >::DeallocateMemory() -- release the array's storage: when it holds any capacity, erase every element and swap the storage out into an empty array, whose destructor destroys the detached range and frees the block
// Leaf: ?DeallocateMemory@?$CArray@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FC620, length 122 bytes (+ int3 padding); the only caller is CArray<...>::DeallocateUnusedMemory 0x006FD0B0; the element type is named by the manifest label of
// the copy 0x006FBC50 (`_Move<std::pair<unsigned long,CSmallVector<NAnimationEvents::CEvent,32> >*,...>`); `imul 2AAAAAABh ;
// sar 1` is the 12-byte stride.
// Callees: the random-access __copy 0x006FBC50 (__fastcall: first in ecx, last in edx, result + the iterator tag + the
//          Distance* on the stack), the non-trivial __destroy_aux(__false_type) 0x006FB8A0 (landed std::__destroy_aux;
//          __fastcall first, last, tag), free 0x00BFEA14.
// Shape: the STLport 4.6 form of the landed CArray<CCountedPointer<CParticleSimulation> >::DeallocateMemory 0x00B83D30
//   (FableWin.pdb name): `if (capacity() > 0) { clear(); CArray<T>().swap(*this); }` with clear() = erase(begin(), end()) =
//   `_M_finish = copy(end, end, begin)` (copy -> __copy_aux(__true_type) -> __copy_ptrs(__false_type) -> the out-of-line
//   random-access __copy, its tag a one-byte temporary homed in the `push ecx` frame word, the null Distance* the
//   `push 0`), the destroy of the left-over tail the out-of-line __destroy_aux(__false_type); the swap with the zeroed temporary detaches
//   the three pointers and the temporary's destructor destroys the detached range and frees the block (`if (_M_start) free`). The landed form spelled
//   the swap as an `Exchange(slot, 0)` helper.
//   Namespace `std` as the landed callee std::__destroy_aux 0x006FB8A0 (owner decision on std vs std pending).
// Model (2026-12-23): the local container stand-ins replaced by stlport/fable_containers.h, engine/CSmallVector.h and engine/NAnimationEvents_CEvent.h.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CSmallVector.h"
#include "engine/CArray.h"
template<class T> void CArray<T>::DeallocateMemory()
{
    if (this->capacity() > 0) {
        this->clear();
        CArray<T> empty;
        this->swap(empty);
    }
}
template void CArray<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > >::DeallocateMemory();
