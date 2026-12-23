// std::__uninitialized_fill_n<TElement*,unsigned int,TElement> for TElement -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAVCBodyPartMesh@CRandomAppearanceMorph@@IV12@@std@@YIPAVCBodyPartMesh@CRandomAppearanceMorph@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086D8C0, 63 bytes, __fastcall (first ecx, n edx; x and the empty tag on the stack, `ret 8`).
// Callers: 0x0086DA1A, 0x0086E461 (the vector's insert-grow 0x0086E3B0, landed) and 0x0086E68F (its _M_fill_insert
//   0x0086E5C0, landed, whose 24-byte element it left unnamed).
// Element: Ego_r.pdb CRandomAppearanceMorph::CBodyPartMesh -- long MeshIndex +0x0, long Priority +0x4, CVectorMap<unsigned long,
//   CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<...> > TextureMorphs +0x8; retail STLport vectors are 12
//   bytes, so the map is vector +0x8, the empty comparator +0x14 and bool Dirty +0x15 (24 bytes in all; the PDB's 0x1C is
//   the Ego_r 16-byte vector). Implicit copy constructors throughout: the two longs, the map's vector through STLport's
//   out-of-line vector copy constructor 0x00673E10 (landed), nothing for the empty comparator, then Dirty.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CRandomAppearanceMorph::CBodyPartMesh TElement;
template TElement* std::__uninitialized_fill_n<TElement*,unsigned int,TElement>(TElement*, unsigned int, const TElement&, const std::__false_type&);