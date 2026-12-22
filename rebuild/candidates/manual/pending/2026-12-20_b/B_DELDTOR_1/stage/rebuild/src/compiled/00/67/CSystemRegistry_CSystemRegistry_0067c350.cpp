// CReactionMatch_Sphere::~CReactionMatch_Sphere() -- free the values of Centre (+8), then the base's inline empty destructor stores the vftable of CReactionMatch
// Leaf: ??1CReactionMatch_Sphere@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067C350. Callee: free 0x00BFEA14.
// Identity: called only by 0x0067C330, slot 0 of the vftable 0x0125B7C4 (RTTI .?AVCReactionMatch_Sphere@@); FableWin.pdb ??1CReactionMatch_Sphere@@UAE@XZ.
// Naming (2026-12-22, kit B_DELDTOR_1): was a stand-in CSystemRegistry::dtor.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_SERIALISE
#define FABLE_RETAIL_CREACTIONMATCH_RETAIL_VIRTUALS
#define FABLE_RETAIL_CREACTIONMATCH_SPHERE_CLASS
#define FABLE_RETAIL_CREACTIONMATCH_SPHERE_CTOR_NOINLINE
#include "engine/CReactionMatch_Sphere.h"

namespace {
// Fidelity: scaffolding, not retail: an explicit call makes VC7.1 emit the implicit destructor. Never called.
#pragma inline_depth(0)
void DestroyOne(CReactionMatch_Sphere& match)
{
    match.CReactionMatch_Sphere::~CReactionMatch_Sphere();
}
#pragma inline_depth()
}
