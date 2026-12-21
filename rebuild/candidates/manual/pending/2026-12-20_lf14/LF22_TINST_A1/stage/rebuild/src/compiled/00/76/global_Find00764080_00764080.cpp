// class C3DVector ** __fastcall std::__find<class C3DVector **, class C3DVector *>(class C3DVector **, class C3DVector **, class C3DVector *const &, struct std::random_access_iterator_tag const &)
// Leaf: ??$__find@PAPAVC3DVector@@PAV1@@std@@YIPAPAVC3DVector@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00764080; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x007621C0 (NShape::CShape::UpdateSelectedPoint) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Find_00764080@@YIPAJPAJ0ABJUCIteratorTag@@@Z.
// Model: the caller 0x007621C0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_NSHAPE_CSHAPE_UPDATESELECTEDPOINT
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/NShape_CClosedShapeBase.h"
#include "engine/GFWorldDistance.h"
template C3DVector ** __fastcall std::__find<C3DVector **, C3DVector *>(C3DVector **, C3DVector **, C3DVector *const &, std::random_access_iterator_tag const &);
