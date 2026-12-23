// CRandomAppearanceMorph::~CRandomAppearanceMorph() -- destroy a random-appearance morph table: its general texture-morph map, its skeletal-morph map, its per-body-part texture-morph maps, then its body-part mesh arrays
// Leaf: ??1CRandomAppearanceMorph@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00675B10, length 77 bytes, plain `ret`.
// Name (NFB7 2026-12-08, run ondie): Ego_r.pdb 0x006A7B10 + FableWin.pdb 0x01FBFB20 ??1CRandomAppearanceMorph@@QAE@XZ; was the made-up
//   CVectorTriple_00675b10. Identity: its callers are the ??_G and CCountedPointer<CRandomAppearanceMorph>::DeleteData 0x00676720 (Ego_r 0x006A7C20 +
//   FableWin 0x01FBEB40), whose Reset 0x00676840 is the one CCreatureDef ctor 0x006765A0 calls for member +0xFC (Ego_r CCreatureDef
//   PRandomAppearanceMorph); the member destruction order is engine/CRandomAppearanceMorph.h's (Ego_r.pdb layout at the TLC 12-byte arrays):
//   GeneralTextureMorphs +0x28 and SkeletalMorphs +0x18 (trivially destructible elements: the block freed), BodyPartTextureMorphs +0x0C (the
//   out-of-line ~vector<CVectorMap<...CTextureMorph...> > 0x006753B0), BodyParts +0x00 (the range destroy 0x00675850, then the block freed).
// Shape: the implicit member destruction of the shared class, written out of line (FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL); the /Gr
//   range destroy (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL: first/last in ecx/edx, the tag homed in the `push ecx` slot) vanishes for the
//   trivially destructible map pairs and is called for the CArray<CBodyPartMesh> elements.
// Pick-any: this object also emits ??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ (called by the EQ __destroy_aux COMDAT
//   0x00675850) as a 5-byte jmp to ~vector<CBodyPartMesh> (EQ at 0x006755A0); retail's copy is folded into that 58-byte body. NEQ 5 v 58,
//   not leaf-bound, bound at HEAD as a folded alias of 0x006755A0 (witness 0x0086C4D0); landed 0x00675980's HEAD copy is also NEQ (14 v 58).
//   The one probe (FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE) makes that copy EQ but moves this leaf's 0x006753B0 call onto the unbound
//   ~CArray<CVectorMap<...> > spelling: debt, queued (EXTRA_RULES 2026-11-21).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"

inline CRandomAppearanceMorph::~CRandomAppearanceMorph()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceDestructor(CRandomAppearanceMorph& object) { object.CRandomAppearanceMorph::~CRandomAppearanceMorph(); }
#pragma inline_depth()
}
