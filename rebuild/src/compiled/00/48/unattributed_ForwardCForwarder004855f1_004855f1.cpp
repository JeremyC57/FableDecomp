// std::__copy_ptrs<const CCharString*, CCharString*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h: hand the range to __copy with the random-access tag
// Leaf: ??$__copy_ptrs@PBVCCharString@@PAV1@@std@@YIPAVCCharString@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004855F1, 21 bytes, __fastcall, `ret 8`; frame-pointer size TU, the tag temporary is homed at `[ebp+0Bh]`.
// Name: same body and forwarding as the landed __copy_ptrs instances (0x005C1474, 0x004EAF33); it calls __copy<const CCharString*, CCharString*, int> 0x0048528F, whose
//   const source is the best guess of the research (descriptive). Unreferenced in retail. Was the forwarder of a made-up class; bytes unchanged.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
template CCharString* __fastcall std::__copy_ptrs<const CCharString*, CCharString*>(const CCharString*, const CCharString*, CCharString*, const std::__false_type&);
