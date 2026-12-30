// void std::fill<CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh>>(CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh> const &)
// Leaf: ??$fill@PAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@V1@@std@@YIXPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086E920, oracle length 37 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"
template <> std::vector<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>, std::allocator<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> > > & std::vector<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>, std::allocator<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> > >::operator=(std::vector<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>, std::allocator<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> > > const &);  // 0x006741E0
template <> std::vector<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>, std::allocator<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> > >::vector(std::vector<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph>, std::allocator<std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> > > const &);  // 0x00673E10
template <> std::vector<CRandomAppearanceMorph::CBodyPartMesh, std::allocator<CRandomAppearanceMorph::CBodyPartMesh> > & std::vector<CRandomAppearanceMorph::CBodyPartMesh, std::allocator<CRandomAppearanceMorph::CBodyPartMesh> >::operator=(std::vector<CRandomAppearanceMorph::CBodyPartMesh, std::allocator<CRandomAppearanceMorph::CBodyPartMesh> > const &);  // 0x006755E0
template void __fastcall std::fill<CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh> >(CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh> *, CArray<CRandomAppearanceMorph::CBodyPartMesh> const &);
