// CEngineMeshEffectDistanceFade::CEngineMeshEffectDistanceFade(float, float, float, float) -- a distance-fade mesh effect (effect type 2) with its near-clip, near-fade, far-fade and far-clip distances
// Leaf: ??0CEngineMeshEffectDistanceFade@@QAE@MMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077C210, length 53 bytes. No callees.
// The manifest label "CQuestInfoElementCounterList::CQuestInfoElementCounterList" is propagated and rejected: the
// vtable stored is 0x0126ADE0, CEngineMeshEffectDistanceFade's (rtti-vtables.tsv). PDB: CEngineMeshEffect is 12
// bytes (a counted root's word at +4, MeshEffect +8), CEngineMeshEffectDistanceFade adds NearClipDistance +0xc,
// NearFadeDistance +0x10, FarFadeDistance +0x14, FarClipDistance +0x18 (28 bytes).
// Shape: the root and base constructors are inline (their vtable stores are dead): +4 = 1 (the reference count)
// and +8 = 2 (the effect type) sit before the derived vtable store; the four float arguments are copied with
// integer moves, interleaved with those stores by the scheduler; `ret 10h`.
// Shared headers (P4A round 23, the CIVCountedPointeeBase unit): the row-local root / base models give way to engine/CEngineMeshEffect.h with
//   its INLINE_CTORS opt-in (inline CEngineMeshEffect constructor over the inline CIVCountedPointeeBase one; the "counted root" is
//   CIVCountedPointeeBase). Same bytes. This TU now emits ??_7 / ??_G of CEngineMeshEffectDistanceFade: the deleting destructor at 0x0077C280
//   (RTTI vftable 0x0126ADE0 slot 0) is its thin row.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CENGINEMESHEFFECT
#define FABLE_RETAIL_PASS22_STATIC_MESH_RENDER
#define FABLE_RETAIL_CENGINEMESHEFFECT_INLINE_CTORS
#include "engine/CEngineMeshEffect.h"

CEngineMeshEffectDistanceFade::CEngineMeshEffectDistanceFade(float nearClipDistance, float nearFadeDistance, float farFadeDistance,
                                                             float farClipDistance)
    : CEngineMeshEffect(MESH_EFFECT_DISTANCE_FADE)
    , NearClipDistance(nearClipDistance)
    , NearFadeDistance(nearFadeDistance)
    , FarFadeDistance(farFadeDistance)
    , FarClipDistance(farClipDistance)
{
}
