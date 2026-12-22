// CReactionMatch_Sphere::`scalar deleting destructor'(unsigned int) -- calls the destructor 0x0067C350, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCReactionMatch_Sphere@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C330, thiscall `ret 4`.
// Identity: slot 0 of vftable 0x0125B7C4, RTTI .?AVCReactionMatch_Sphere@@; Ego_r.pdb ??_GCReactionMatch_Sphere@@UAEPAXI@Z (FableWin.pdb has the ??_E alias).
// Naming (2026-12-22, kit B_DELDTOR_1): was the behavioural __fastcall CReactionMatch_Sphere_scalar_deleting_destructor.
// Pick-any: the file also emits a 19-byte copy of ??0COpinionSet@@QAE@ABV0@@Z, the implicit copy constructor; reloc_bindings.tsv had the name at 0x00477428 (95 bytes, the vector copy it calls) for 0x0067C2F0. Identical to the copy in 0x00678760 at HEAD, unreached.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY     // the copy of Centre.OpinionValues is 0x00477428, out of line; the implicit COpinionSet copy expands to it, as in 0x00678760
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SPHERE_CLASS
#define FABLE_RETAIL_CREACTIONMATCH_SPHERE_CTOR_NOINLINE
#include "engine/CReactionMatch_Sphere.h"

namespace {
// Fidelity: scaffolding, not retail: building one makes VC7.1 emit the header constructor, the vftable and the deleting destructor. Never called.
void* MakeOne(EOpinionReactionType type, const COpinionSet& centre, float radius)
{
    return new CReactionMatch_Sphere(type, centre, radius);
}
}
