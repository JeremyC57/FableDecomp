// std::__copy_ptrs<const CWideString*, CWideString*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PBVCWideString@@PAV1@@std@@YIPAVCWideString@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00433D75, 21 bytes, __fastcall, `ret 8`; frame-pointer size TU, the tag temporary is homed at `[ebp+0Bh]`.
// Name: same body and forwarding as the landed __copy_ptrs instances (0x005C1474, 0x004EAF33); it calls __copy<const CWideString*, CWideString*, int> 0x00433CEC, whose
//   const source is the best guess of the research (descriptive). Unreferenced in retail. Was the forwarder of a made-up class; bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
template CWideString* __fastcall std::__copy_ptrs<const CWideString*, CWideString*>(const CWideString*, const CWideString*, CWideString*, const std::__false_type&);
