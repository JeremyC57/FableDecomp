// Leaf: ?CreateInternalPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): the manager onto engine/CEnginePrimitiveManagerAnimatedMeshesBase.h (declaration line 25, virtual, slot 1;
//   FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS) with the PDB parameter enum from engine/EEnginePrimitiveType.h; Ego_r.pdb / FableWin.pdb
//   ?CreateInternalPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@UAEPAVCEngineInternalPrimitiveBase@@W4EEnginePrimitiveType@@@Z. Second check (NF542-2): Ego_r's
//   twin 0x00A8CAD0 makes the same calls at the same points (operator new / ??0CEngineInternalPrimitiveBase@@QAE@JK@Z / five ??0CBaseClass@@QAE@XZ per mesh and the morph-info ctor). The primitive classes are the shared
//   engine headers since C_PRIMTAB_3 (they were row-local models). Was the row-local non-virtual ?CreateInternalPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@QAEPAVCEngineInternalPrimitiveBase@@J@Z.
// CEnginePrimitiveManagerAnimatedMeshesBase::CreateInternalPrimitive(EEnginePrimitiveType type) -- allocate and construct the internal primitive for an animated-mesh type: 9 = animated mesh, 0xb = morphed animated mesh, 0xd = animated mesh from file; null for any other type or when the allocation fails
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD6DF0, length 795 bytes (`ret 4`, `this` unused).
// Callees: operator new @ 0x00BFEA1A, CEngineInternalPrimitiveBase::CEngineInternalPrimitiveBase(long type, unsigned long flags)
// @ 0x00B8FF00 ((9, 0xa), (0xb, 0xa), (0xd, 8)), CBaseClass::CBaseClass @ 0x0099A2D0 (the interpolators' root), malloc @ 0x00BFEA0E (the
// cache map's header node), CEngineInternalPrimitiveMorphInfo::CEngineInternalPrimitiveMorphInfo @ 0x00BAA250 (manifest
// label "CTCOpinionSource::CTCOpinionSource" is propagated; it is the morphed mesh's Morph member at +0x128).
// Vtables (rtti-vtables.tsv): 0x012A79B4 CEngineInternalPrimitiveAnimatedMesh, 0x01239840 C3DAnimationInterpolator,
// 0x01239838 C3DAnimationBlendState, 0x0123981C C3DPositionInterpolator, 0x01239824 C3DOrientationInterpolator,
// 0x012A7C04 CEngineInternalPrimitiveMorphedAnimatedMesh, 0x012A7B74 CEngineInternalPrimitiveAnimatedMeshFromFile.
// Layout: the model of the sibling factory 0x00BD6B90 (same chunk): the `__declspec(novtable)` mesh base of the landed
// static-mesh factory 0x00BA7820, then PDB CEngineInternalPrimitiveAnimatedMesh: Anim +0x70, WorldPos +0x84, Orientation
// +0xa0, Cache +0xd4 (STLport map, header node from malloc(0x20)), RenderInfo from +0xe0 (+0x120 = 0, +0x124 = -1);
// retail sizes 0x128 / 0x160 / 0x128 (PDB 0x12c for the plain mesh). The switch lowers to `sub 9 / sub 2 / sub 2` with
// the case-0xd body first and the case-9 body last.
// Inline-budget: FABLE_FORCEINLINE on the constructors defined below, which retail expands at the factory's `new` expressions. As ordinary functions they are called
//   (/d2inlS230 expands them, but it also expands ~CEngineInternalPrimitiveAnimatedMesh in the deleting destructors of this object, where retail calls it).
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_CTORS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_CTOR_DECL
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEMORPHEDANIMATEDMESH
#define FABLE_RETAIL_VT_CENGINEINTERNALPRIMITIVEANIMATEDMESHFROMFILE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#include "engine/CEnginePrimitiveManagerAnimatedMeshesBase.h"
#include "engine/CEngineInternalPrimitiveMorphedAnimatedMesh.h"
#include "engine/CEngineInternalPrimitiveAnimatedMeshFromFile.h"

FABLE_FORCEINLINE CEngineInternalPrimitiveAnimatedMesh::CEngineInternalPrimitiveAnimatedMesh()        // 0x00BD92E0
    : CEngineInternalPrimitiveMeshBase(ENGINE_PRIMITIVE_ANIMATING_MESH, 10)
{
}

FABLE_FORCEINLINE CEngineInternalPrimitiveMorphedAnimatedMesh::CEngineInternalPrimitiveMorphedAnimatedMesh()        // 0x00BD9940
    : CEngineInternalPrimitiveAnimatedMesh(ENGINE_PRIMITIVE_MORPHED_ANIMATING_MESH, 10)
{
}

FABLE_FORCEINLINE CEngineInternalPrimitiveAnimatedMeshFromFile::CEngineInternalPrimitiveAnimatedMeshFromFile()        // 0x00BD9830
    : CEngineInternalPrimitiveAnimatedMesh(ENGINE_PRIMITIVE_ANIMATING_MESH_FROM_FILE, 8)
{
}

CEngineInternalPrimitiveBase* CEnginePrimitiveManagerAnimatedMeshesBase::CreateInternalPrimitive(EEnginePrimitiveType type)
{
    switch (type) {
    case ENGINE_PRIMITIVE_ANIMATING_MESH:
        return new CEngineInternalPrimitiveAnimatedMesh;
    case ENGINE_PRIMITIVE_MORPHED_ANIMATING_MESH:
        return new CEngineInternalPrimitiveMorphedAnimatedMesh;
    case ENGINE_PRIMITIVE_ANIMATING_MESH_FROM_FILE:
        return new CEngineInternalPrimitiveAnimatedMeshFromFile;
    }
    return 0;
}
