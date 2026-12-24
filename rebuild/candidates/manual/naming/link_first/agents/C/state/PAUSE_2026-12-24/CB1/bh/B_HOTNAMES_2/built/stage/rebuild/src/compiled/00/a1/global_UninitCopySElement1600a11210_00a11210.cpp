// std::__uninitialized_copy for CPlane -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PAVCPlane@@PAV1@@std@@YIPAVCPlane@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A11210, oracle length 56 bytes.
// Retail bytes:  cmp ecx,edx ; mov eax,[dest] ; je E ; push esi ; L: test eax,eax ; je S ; (copy 16 bytes) ; S: add ecx,0x10 ; add eax,0x10 ; cmp ecx,edx ; jne L ; pop esi ; E: ret 8
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#include "stlport/fable_containers.h"
#include "engine/CPlane.h"
template CPlane* __fastcall std::__uninitialized_copy(CPlane*, CPlane*, CPlane*, const std::__false_type&);
