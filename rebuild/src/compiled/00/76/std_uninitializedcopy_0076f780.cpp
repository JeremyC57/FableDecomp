// std::__uninitialized_copy for std::pair<C3DVector, C3DVector> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@VC3DVector@@V1@@std@@PAU12@@std@@YIPAU?$pair@VC3DVector@@V1@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0076F780, length 75 bytes, `ret 8`.
// Element: 24 bytes = a key dword +0 and a 20-byte record +4 (two dwords, then a C3DVector at +0xC) whose memberwise
// user copy constructor holds the C3DVector (itself memberwise): VC7.1 keeps the second src/dst pointer pair at
// &vector + 8 = +0x14 (`lea edi,[eax+14h] ; lea esi,[ecx+14h]`) and copies +4..+0x14 relative to it. A flat
// five-word record puts the pair at +0xC instead (graded). The record's class is not established: descriptive names.
// Callers: 0x007700D0 (vector insert/reallocation).
// Byte twin: 0x0076F8E0 (separate COMDAT copy; distinct element namespace keeps one symbol per address).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
template std::pair<C3DVector, C3DVector>* __fastcall std::__uninitialized_copy(std::pair<C3DVector, C3DVector>*, std::pair<C3DVector, C3DVector>*, std::pair<C3DVector, C3DVector>*, const std::__false_type&);
