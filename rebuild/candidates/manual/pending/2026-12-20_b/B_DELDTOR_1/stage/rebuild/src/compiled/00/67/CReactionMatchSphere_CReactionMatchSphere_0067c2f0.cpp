// CReactionMatch_Sphere::CReactionMatch_Sphere(EOpinionReactionType type, const COpinionSet& centre, float radius) -- store the reaction type, copy the centre opinion set and keep the squared radius
// Leaf: ??0CReactionMatch_Sphere@@QAE@W4EOpinionReactionType@@ABVCOpinionSet@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067C2F0, length 46 bytes (`ret 0Ch`).
// Vtable: CReactionMatch_Sphere 0x0125B7C4 (the inline CReactionMatch base store 0x0125B6D0 precedes it). Callees: the copy constructor of vector<float> @ 0x00477428 (Centre.OpinionValues).
// Names: Ego_r.pdb + FableWin.pdb. The constructor is header inline (engine/CReactionMatch_Sphere.h): retail's copy stands behind the functions of the unit that calls it (0x00678B0A).
// Model (2026-12-22, kit B_DELDTOR_1): the shared classes with their retail slots; was a local CReactionMatch with GetMatchType in slot 0, which put a wrong entry into the table 0x0125B6D0.
// Shape: `radius * radius` is computed after the member's copy constructor call, straight from the argument slot.
// Pick-any: the file also emits a 19-byte copy of ??0COpinionSet@@QAE@ABV0@@Z, the implicit copy constructor; reloc_bindings.tsv had the name at 0x00477428 (95 bytes, the vector copy it calls) for this row. Identical to the copy in 0x00678760 at HEAD, unreached.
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
