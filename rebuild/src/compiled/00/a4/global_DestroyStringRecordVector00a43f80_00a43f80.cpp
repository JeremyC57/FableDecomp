// std::__destroy_aux<CLipSyncFrameData*>(CLipSyncFrameData* first, CLipSyncFrameData* last, const __false_type&) -- STLport __destroy_aux<vector<T>*> (T = 12-byte record led by a CCharString): run each vector's destructor on [first, last) (destroy its elements, free the storage)
// Leaf: ??$__destroy_aux@PAVCLipSyncFrameData@@@std@@YIXPAVCLipSyncFrameData@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A43F80, length 75 bytes (+5 int3 pad), `ret 4`.
// Callers: twelve sites -- the vector<vector<T> > destructors / erase / resize paths at 0x00A43FF0.., 0x00A44130,
//   0x00A495F0, 0x00A4AE00, 0x00A4AF00, 0x00A4B160 (`lea eax,[esp+N] ; push eax` = the empty tag by reference).
// Callees: CCharString::~CCharString @ 0x0099EAE0 (out of line: UnassignString + the instance counter), free @ 0x00BFEA14.
// Identity: the catalog label `_Uninit_copy<_Vector_const_iterator<..unsigned int..>, ...>` is propagated (`ret 4` with no
//   destination is the STLport destroy helper, GOTCHAS chunk 358). The outer element is a retail 12-byte STLport vector
//   (stride 0x0C); its 12-byte element has a CCharString at +0 and trivially destructible words after it. The element
//   type is not named by a landed relative (the body is shared by several callers) -- descriptive names.
// Shape: `__fastcall` (first in ecx -> edi, last in edx -> ebp, the tag reference on the stack). Each vector's destructor
//   is inlined: `_Destroy(_M_start, _M_finish)` (finish in ebx, start in esi; the record's implicit destructor is the
//   CCharString call on `this`), then ~_Vector_base's deallocate as a null-tested free of the re-read start.
// B_SH_ANIMENTRY (2026-12-22): renamed to std::__destroy_aux<CLipSyncFrameData*> and compiled from the shared STLport header as an explicit instantiation; the row-local models the notes above mention are gone.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_CLIPSYNCFRAMEDATA_NOINLINE
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "engine/CLipSyncSampleData.h"
template void __fastcall std::__destroy_aux<CLipSyncFrameData*>(CLipSyncFrameData*, CLipSyncFrameData*, const std::__false_type&);
