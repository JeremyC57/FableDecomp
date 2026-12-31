// std::__destroy_aux(first, last, __false_type) for CArray<CRandomAppearanceMorph::CBodyPartMesh> -- STLport 4.6: destroy each array; a mesh frees the block of its texture morphs
// Leaf: ??$__destroy_aux@PAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@@std@@YIXPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00675850, 84 bytes.
// Caller: vector::operator= 0x00675980.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "engine/CRandomAppearanceMorph.h"
typedef CArray<CRandomAppearanceMorph::CBodyPartMesh> TBodyPart;
template void __fastcall std::__destroy_aux<TBodyPart*>(TBodyPart*, TBodyPart*, const std::__false_type&);
