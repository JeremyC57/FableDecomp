// std::__destroy_aux(CCountedPointer<C3DAnimFileSequenceChunk>* first, last, const __false_type&) -- run the inline ~CCountedPointer over [first, last): drop each element's count-block reference, destroying the object and freeing the block on the last one
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB2C20, oracle length 76 bytes.
// Leaf: ??$__destroy_aux@PAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@@std@@YIXPAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@0ABU__false_type@0@@Z
// Identity: STLport 4.6 _construct.h __destroy_aux, the out-of-line fastcall COMDAT (first in ecx, last in edx, the tag on the stack,
//   `ret 4`). Callers C3DAnimationBuilder 0x00AB2160 (/Gr TU), 0x00AB30A0 and 0x00AB33E0 bind
//   ??$__destroy_aux@PAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@@std@@YIXPAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@0ABU__false_type@0@@Z
//   and emit it pick-any. The catalog label "DestroyRange_CountedPointer" (Dinkumware _Destroy_range) was propagated.
// Port (B_STDAUX_2): the row-local CCountedPointer / CRetailAllocator models are gone. engine/CCountedPointer.h + stlport/fable_containers.h,
//   one explicit instantiation; FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL gives the template the __fastcall convention its callers' /Gr TU
//   gives it (the YI in the bound spelling) without a per-row /Gr flag. Pick-any, comdat_cmp IDENTICAL to all three callers' copies.
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DAnimFileSequenceChunk;

template void FABLE_FASTCALL std::__destroy_aux<CCountedPointer<C3DAnimFileSequenceChunk>*>(CCountedPointer<C3DAnimFileSequenceChunk>*,
    CCountedPointer<C3DAnimFileSequenceChunk>*, const std::__false_type&);
