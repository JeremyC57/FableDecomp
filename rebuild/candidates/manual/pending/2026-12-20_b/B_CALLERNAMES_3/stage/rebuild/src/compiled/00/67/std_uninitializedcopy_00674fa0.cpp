// std::__uninitialized_copy for CRandomAppearanceMorph::CBodyPartMesh -- STLport 4.6
// Leaf: ??$__uninitialized_copy@PBVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@@std@@YIPAVCBodyPartMesh@CRandomAppearanceMorph@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00674FA0, length 66 bytes, `ret 8`.
// Callers: 0x0067501C (the helper right after it), 0x00675230 (vector copy), 0x006755E0 (range insert), 0x006756FE;
// Callees: vector<pair<unsigned long, CTextureMorph> >::vector(const vector&) @ 0x00673E10.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // the texture morph vector copy 0x00673E10 stays a call
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
template CRandomAppearanceMorph::CBodyPartMesh* __fastcall std::__uninitialized_copy<const CRandomAppearanceMorph::CBodyPartMesh*, CRandomAppearanceMorph::CBodyPartMesh*>(const CRandomAppearanceMorph::CBodyPartMesh*, const CRandomAppearanceMorph::CBodyPartMesh*, CRandomAppearanceMorph::CBodyPartMesh*, const std::__false_type&);
