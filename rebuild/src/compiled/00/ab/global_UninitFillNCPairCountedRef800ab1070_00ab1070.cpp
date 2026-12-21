// std::__uninitialized_fill_n<CCountedPointer<C3DAnimFileSequenceChunk>*, unsigned int, CCountedPointer<C3DAnimFileSequenceChunk> > -- STLport 4.6 placement-copy x into n raw slots (count bump inlined).
// Leaf: ??$__uninitialized_fill_n@PAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@IV1@@std@@YIPAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB1070, 46 bytes, __fastcall (first ecx, n edx), ret 8. MATCH; __fastcall through the header's existing FABLE_RETAIL_GROUP_REMAP_PASS29 opt-in (no per-row flag). Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its caller vector<CCountedPointer<C3DAnimFileSequenceChunk> >::_M_insert_overflow 0x00AB33E0 binds it (reloc_bindings);
//   4 / 4 shared COMDATs comdat_cmp IDENTICAL to the 0x00AB33E0 object.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DAnimFileSequenceChunk;

template CCountedPointer<C3DAnimFileSequenceChunk> * FABLE_FASTCALL std::__uninitialized_fill_n<CCountedPointer<C3DAnimFileSequenceChunk> *, unsigned int, CCountedPointer<C3DAnimFileSequenceChunk> >(CCountedPointer<C3DAnimFileSequenceChunk> *, unsigned int, CCountedPointer<C3DAnimFileSequenceChunk> const &, std::__false_type const &);
