// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManager2DAnimatedMeshes@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): the manager onto engine/CEnginePrimitiveManager2DAnimatedMeshes.h (declaration line 16, virtual, slot 1;
//   FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS) with the PDB parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEnginePrimitiveManager2DAnimatedMeshes@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check (NF542-2): Ego_r's
//   twin 0x00A8CEA0 makes the same calls at the same points (operator new / ??0CEngineInternalPrimitiveBase@@QAE@JK@Z / five ??0CBaseClass@@QAE@XZ per mesh and the morph-info ctor). The primitive classes are the shared
//   engine headers since C_PRIMTAB_3 (they were row-local models). Was the row-local non-virtual ?CreateInternalPrimitive@CEnginePrimitiveManager2DAnimatedMeshes@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManager2DAnimatedMeshes::CreateInternalPrimitive(EEnginePrimitiveType type) -- allocate and construct the internal primitive for a 2D animated-mesh type: 0x25 = 2D animated mesh, 0x26 = 2D morphed animated mesh; null for any other type or when the allocation fails
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD6B90, length 601 bytes (`ret 4`, `this` unused).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long flags)
// @ 0x00B8FF00 ((0x25|0x26, 0x80000000)), CBaseClass::CBaseClass @ 0x0099A2D0 (the interpolators' root), malloc @ 0x00BFEA0E (the
// cache map's header node), CEngineInternalPrimitiveMorphInfo::CEngineInternalPrimitiveMorphInfo @ 0x00BAA250 (manifest
// label "CTCOpinionSource::CTCOpinionSource" is propagated; it is the morphed mesh's Morph member at +0x150).
// Vtables (rtti-vtables.tsv): 0x012A79B4 CEngineInternalPrimitiveAnimatedMesh, 0x01239840 C3DAnimationInterpolator,
// 0x01239838 C3DAnimationBlendState, 0x0123981C C3DPositionInterpolator, 0x01239824 C3DOrientationInterpolator,
// 0x012A7A44 CEngineInternalPrimitive2DAnimatedMesh, 0x012A7ADC CEngineInternalPrimitive2DMorphedAnimatedMesh.
// Layout: the `__declspec(novtable)` mesh base of the landed static-mesh factory 0x00BA7820 (zero words +0x48..+0x50,
// counted pointers +0x64/+0x68, theme-channel bytes +0x6c), then PDB CEngineInternalPrimitiveAnimatedMesh: Anim +0x70
// (CBase root + two blend states, each vptr + counted pointer), WorldPos +0x84, Orientation +0xa0, Cache +0xd4 (a
// 12-byte STLport map: header node from malloc(0x20), count), RenderInfo from +0xe0 (two words initialised: +0x120 = 0,
// +0x124 = -1), then the 2D part: bounding sphere +0x140; sizes 0x150 / 0x188 (PDB 0x154 / 0x19c: retail is narrower).
// Inline-budget: FABLE_FORCEINLINE on the constructors defined below, which retail expands at the factory's `new` expressions. As ordinary functions they are called
//   (/d2inlS257 expands them, but it also expands ~CEngineInternalPrimitiveAnimatedMesh in the deleting destructors of this object, where retail calls it).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_CTOR_DECL
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVE2DMORPHEDANIMATEDMESH
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEnginePrimitiveManager2DAnimatedMeshes.h"
#include "engine/CEngineInternalPrimitive2DMorphedAnimatedMesh.h"

FABLE_FORCEINLINE CEngineInternalPrimitive2DAnimatedMesh::CEngineInternalPrimitive2DAnimatedMesh()        // 0x00BD94E0
    : CEngineInternalPrimitiveAnimatedMesh(ENGINE_PRIMITIVE_2D_ANIMATING_MESH, 0x80000000)
{
}

FABLE_FORCEINLINE CEngineInternalPrimitive2DMorphedAnimatedMesh::CEngineInternalPrimitive2DMorphedAnimatedMesh()        // 0x00BD9710
    : CEngineInternalPrimitive2DAnimatedMesh(ENGINE_PRIMITIVE_2D_MORPHED_ANIMATING_MESH, 0x80000000)
{
}

CEngineInternalPrimitiveBase* CEnginePrimitiveManager2DAnimatedMeshes::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    switch (type) {
    case ENGINE_PRIMITIVE_2D_ANIMATING_MESH:
        return new CEngineInternalPrimitive2DAnimatedMesh;
    case ENGINE_PRIMITIVE_2D_MORPHED_ANIMATING_MESH:
        return new CEngineInternalPrimitive2DMorphedAnimatedMesh;
    }
    return 0;
}
