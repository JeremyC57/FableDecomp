// std::__uninitialized_copy(const CVertexShaderConstant* first, const CVertexShaderConstant* last, CVertexShaderConstant* result,
// const __false_type&) -- placement copy-construct the 16-byte vertex shader constants [first, last) into result, return the advanced result
// Leaf: ??$__uninitialized_copy@PBVCVertexShaderConstant@@PAV1@@std@@YIPAVCVertexShaderConstant@@PBV1@0PAV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDB750, 62 bytes, __fastcall (first ecx, last edx), `ret 8` (result + the tag reference).
// C32X s1e respell (2026-12-12): the instance is <const CVertexShaderConstant*, CVertexShaderConstant*>, not <C2DLineF*, C2DLineF*>
//   (that name is 0x00A13490's, 56 bytes). The landed caller 0x00BDB9F0 vector<CVertexShaderConstant>::operator= calls 0x00BDB750
//   through this spelling (reloc_bindings, witness 00bdb9f0). No PDB set names the instance (best evidence: the landed caller and the
//   element class, Ego_r CVertexShaderConstant, 16 bytes; Ego_r has vector<CVertexShaderConstant> members, clear 0x00BC3330).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` from the shared header, out of line as a
//   __fastcall COMDAT (FABLE_STLP_OUTOFLINE_UNINIT_COPY): the placement-new null test on the destination, a memberwise 16-byte
//   copy, the advanced result in eax.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CVertexShaderConstant.h"
#include "stlport/fable_containers.h"

namespace std {
template CVertexShaderConstant* __fastcall __uninitialized_copy<const CVertexShaderConstant*, CVertexShaderConstant*>(
    const CVertexShaderConstant*, const CVertexShaderConstant*, CVertexShaderConstant*, const __false_type&);
}
