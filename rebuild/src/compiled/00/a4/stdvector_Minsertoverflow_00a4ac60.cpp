// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- (vector<CLipSyncPhonemeSample>) STLport growth insert: allocate size + max(size, fill_len) samples, copy the head, x (once inline, or fill_len times) and the tail unless atend through the out-of-line uninitialized helpers, destroy and free the old block, adopt the new one
// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@VCLipSyncPhonemeSample@@V?$allocator@VCLipSyncPhonemeSample@@@std@@@std@@IAEXPAVCLipSyncPhonemeSample@@ABV3@ABU__false_type@2@I_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A4AC60, 247 bytes, thiscall, `ret 14h` (five arguments).
// Identity (proven): std::vector<CLipSyncPhonemeSample>::_M_insert_overflow -- its only caller is the landed
//   vector<CLipSyncPhonemeSample>::push_back 0x00A4AE00 (call at 0x00A4AE57), which binds this address as
//   ?_M_insert_overflow@?$vector@VCLipSyncPhonemeSample@@...@std@@QAEXPAVCLipSyncPhonemeSample@@ABV3@ABU__false_type@2@I_N@Z;
//   that spelling (public) is kept so the address has one name (STLport 4.6 declares it protected).
//   Element: Ego_r.pdb CLipSyncPhonemeSample { CCharString Symbol; unsigned long ID; CCountedPointer<CSpeechFrame> SampleFrame; }.
// Label: the catalog's "Vector_Reallocate_CCharString_CountedPointer" is descriptive.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00A49BC0 (twice), CCharString copy ctor 0x0099EC30 (fill_len == 1
//   arm), __uninitialized_fill_n 0x00A49C10, __destroy_aux 0x00A4A2A0 (_M_clear's _Destroy), free 0x00BFEA14.
// Shape: the landed G007 model 0x0084FAB0 (/Gr, same-TU noinline helper bodies so the tag is homed in the live atend
//   slot); this element's out-of-line string copy keeps __new_start in its argument slot ([esp+24h]).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhonemeSample.h"

template void std::vector<CLipSyncPhonemeSample>::_M_insert_overflow(CLipSyncPhonemeSample*, const CLipSyncPhonemeSample&, const std::__false_type&, unsigned int, bool);
