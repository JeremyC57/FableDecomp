// std::vector<CLipSyncPhonemeSample>::push_back(const CLipSyncPhonemeSample& x) -- append a lip-sync phoneme sample: placement copy at the finish pointer when there is room (add-ref the sample frame), else _M_insert_overflow(finish, x, __false_type(), 1, true)
// Leaf: ?push_back@?$vector@VCLipSyncPhonemeSample@@V?$allocator@VCLipSyncPhonemeSample@@@std@@@std@@QAEXABVCLipSyncPhonemeSample@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A4AE00, length 97 bytes, `ret 4`.
// Caller: the `jmp` at 0x00A495E0 (an out-of-line forwarder). Callees: CCharString copy ctor 0x0099EC30, 0x00A4AC60
//   vector<CLipSyncPhonemeSample>::_M_insert_overflow.
// Identity: catalogued as `Vector_CCharStringCountedPtr_Append`. The 16-byte element is Ego_r.pdb CLipSyncPhonemeSample:
//   Symbol CCharString +0, ID unsigned long +4, SampleFrame CCountedPointer<CSpeechFrame> +8 (Data +8, count block +0xC
//   whose first word is the reference count).
// Shape: STLport 4.x `push_back` verbatim; the placement copy (null test) runs the implicit copy ctor: the string's
//   out-of-line copy ctor, the ID word, then the counted pointer's user copy ctor (Data, then the block with `inc [blk]`);
//   the overflow arm loads x before the pushes so the empty tag is homed in x's dead argument slot.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // the overflow path 0x00A4AC60 is its own row (retail calls it)
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhonemeSample.h"

template void std::vector<CLipSyncPhonemeSample>::push_back(const CLipSyncPhonemeSample&);
