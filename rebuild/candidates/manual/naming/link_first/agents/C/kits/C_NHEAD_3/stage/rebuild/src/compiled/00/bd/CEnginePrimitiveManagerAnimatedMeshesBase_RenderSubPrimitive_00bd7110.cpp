// CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive(CEngineSubPrimitiveBase&, ERenderPassType) -- a cloth-simulated sub-primitive is rendered by its simulation (found by the first cloth primitive's index) with the animation blend states and the bullet-time or interpolation-set time; any other goes to RenderMeshPrimitive
// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManagerAnimatedMeshesBase@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD7110, length 146 bytes (+ int3 padding). Vtable 0x012A78DC slot 5.
// Callees: 0x00B812C0 CEnginePrimitiveSimulationInfo::FindSimulation(unsigned long) (bounds-checked lookup in its
// 8-byte entry array), CEngineClothSimulationAnimatedMesh::Render 0x00B814B0 (virtual slot 9, +0x24), 0x00BD3070
// CEnginePrimitiveManagerAnimatedMeshesBase::RenderMeshPrimitive(CEngineSubPrimitiveAnimatedMesh&, ERenderPassType).
// Globals: 0x0143B918 / 0x0143B934 are CEngineInternalPrimitiveBase::CurrentInterpolationInfo (0x0143B8E0, CEngineInterpolationInfo)
// .BulletTimeCurrent.WFInterpolate (+0x38) and .InterpolationSetList[set].WFInterpolate (+0x4C + set*12 + 8).
// NF52 (round 7): the made-up globals g_bulletTimeClock / g_interpolationTimes (and their SInterpolationTime record) are replaced by the
//   static ?CurrentInterpolationInfo@CEngineInternalPrimitiveBase@@0VCEngineInterpolationInfo@@A (private in the PDBs) of the shared
//   engine/CEngineInternalPrimitiveBase.h, read through FableWin.pdb's inline GetCurrentBulletTimeInterpolate() / GetCurrentInterpolate().
// Classes: all from the shared headers. The simulations of an animated mesh are CEngineClothSimulationAnimatedMesh; FindSimulation returns the base.
// Layout: CEngineSubPrimitiveAnimatedMesh = CEngineSubPrimitiveBase (PDB 0x18: Parent +0xc) + MeshPrimitive (C3DPrimitive2*)
// +0x18, RenderMode +0x1c, IsCloth +0x20 (PDB constructor (parent, C3DPrimitive2*, ERenderMode, bool)).
// CEngineInternalPrimitiveAnimatedMesh (PDB): InterpolationSet +0x2c, BulletTimeAffectsCloth +0x60, SimulationInfo
// +0x64 (CIVCountedPointer: the object), Anim +0x70 (StartState +0x74, EndState +0x7c), RenderInfo +0xe0 (its Mesh
// +0xe4 and ObjectTransform +0xec are passed). C3DPrimitive2 (PDB): ClothPrimitives (CArray of counted pointers) at
// +0x20; C3DClothPrimitive's PrimitiveIndex at +0xc.
// Shape: the time is a named float local homed in the dead `subPrimitive` argument slot (the bullet-time global is
// copied with integer moves, the table entry through the x87); the simulation's vtable is fetched into ebx before
// the eight argument pushes; the cloth primitive is reached through the counted pointer's `operator->` (a direct
// `.Data->` read loads the index into edx instead of eax).

#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_PASS22_ANIMATED_MESH_RENDER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_BULLETTIMEINTERPOLATE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_WORLDPOS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ACCESSORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_ACCESSORS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEMESHBASE_PUBLICMEMBERS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEANIMATEDMESH_ACCESSORS
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_C3DPRIMITIVE2_CLOTHPRIMITIVES
#define FABLE_RETAIL_C3DCLOTHPRIMITIVE_GETPRIMITIVEINDEX
#define FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_FINDSIMULATION
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONANIMATEDMESH
#include "stlport/fable_containers.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/CEnginePrimitiveManagerAnimatedMeshesBase.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/CEngineSubPrimitiveAnimatedMesh.h"
#include "engine/C3DClothPrimitive.h"
#include "engine/C3DPrimitive2.h"
#include "engine/CEnginePrimitiveSimulationInfo.h"
#include "engine/CEngineClothSimulationAnimatedMesh.h"

void CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive(CEngineSubPrimitiveBase& subPrimitive, ERenderPassType passType)
{
    CEngineSubPrimitiveAnimatedMesh& mesh = static_cast<CEngineSubPrimitiveAnimatedMesh&>(subPrimitive);
    if (mesh.IsCloth) {
        if (mesh.GetParent()->SimulationInfo.Get()) {
            C3DPrimitive2* primitive = mesh.MeshPrimitive;
            CEngineClothSimulationAnimatedMesh* simulation = static_cast<CEngineClothSimulationAnimatedMesh*>(
                mesh.GetParent()->SimulationInfo->FindSimulation(primitive->ClothPrimitives[0]->GetPrimitiveIndex()));
            if (simulation) {
                CEngineInternalPrimitiveAnimatedMesh* parent = mesh.GetParent();
                float time;
                if (parent->BulletTimeAffectsCloth)
                    time = parent->GetCurrentBulletTimeInterpolate();
                else
                    time = parent->GetCurrentInterpolate();
                simulation->Render(*primitive, mesh, parent->PeekMesh(), parent->Anim.StartState, parent->Anim.EndState, time,
                                   parent->PeekRenderInfo()->ObjectTransform, passType);
            }
        }
    }
    else
        RenderMeshPrimitive(mesh, passType);
}
