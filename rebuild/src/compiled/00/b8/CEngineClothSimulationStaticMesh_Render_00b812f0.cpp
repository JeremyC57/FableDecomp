// CEngineClothSimulationStaticMesh::Render(const C3DPrimitive2& primitive, const CEngineSubPrimitiveStaticMesh& subPrimitive, ERenderPassType passType) -- render every cloth simulation of a static mesh: fade it out by the distance of the owner-transformed mesh bounding-sphere centre, interpolate the particle program's render positions into the cloth renderer's position buffer, then hand the simulation and its cloth primitive to the cloth renderer
// Leaf: ?Render@CEngineClothSimulationStaticMesh@@QAEXABVC3DPrimitive2@@ABVCEngineSubPrimitiveStaticMesh@@W4ERenderPassType@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetMagnitude replaced by the header GetMagnitude (same computation).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B812F0, length 343 bytes, `ret 0Ch`.
// Name: Ego_r.pdb `?Render@CEngineClothSimulationStaticMesh@@QAEXABVC3DPrimitive2@@ABVCEngineSubPrimitiveStaticMesh@@W4ERenderPassType@@@Z`
//   (public, non-virtual; the two animated-mesh siblings 0x00B814B0 / 0x00B81640 are the virtual overloads).
// Callees: CEngineClothSimulationMeshBase::CalculateFadeOut 0x00B806E0 (same TU, defined first: retail keeps edx live across
//   the call, which VC7.1 does only for a callee compiled earlier in the translation unit -- the body below is the landed
//   0x00B806E0 one, kept out of line), CEngineClothRenderer::GetPositionBuffer 0x00BB1E30, CParticleProgram::PrepareForRendering
//   0x00AE1600, CEngineClothRenderer::RenderClothPrimitive 0x00BB3E80 (Ego_r.pdb
//   `?RenderClothPrimitive@CEngineClothRenderer@@QAEXABVCParticleSimulation@@ABVC3DClothPrimitive@@ABVC3DPrimitive2@@ABVCEngineSubPrimitiveMeshBase@@AAVCEngineInternalPrimitiveMeshBase@@ABVCMatrix3x4@@W4ERenderPassType@@_N@Z`).
// Globals: 0x01436E80 the engine primitive renderer (CEnginePrimitiveRenderer: BlockOnLoad +0x04 from
//   CEnginePrimitiveRendererSharedData, ClothRenderer +0x2F0 = PDB +0x2F4 less the 8-byte shorter retail CArray/map members);
//   spelling NEngineInternal::GPPrimitiveRenderer is descriptive (the bound CEnginePrimitiveRenderer* spelling; see NOTES).
//   CEngineInternalPrimitiveBase::CurrentInterpolationInfo 0x0143B8E0 (private static in the PDBs), read through the inline GetCurrentInterpolate():
//   InterpolationSetList[set].WFInterpolate is the fixup 0x0143B934 (+0x4C list, +8 WFInterpolate, 12-byte sets).
// Layout: CEngineClothSimulationMeshBase (landed 0x00B81180 model): ParticleSims +0x0C (CArray of 8-byte counted
//   pointers), MeshInfo +0xA8, Owner +0xB0; C3DPrimitive2::ClothPrimitives +0x20 (CArray<CCountedPointer<C3DClothPrimitive> >,
//   PDB); C3DClothPrimitive::ParticleProgram +0x04 (PDB); CEngineInternalPrimitiveBase::InterpolationSet +0x2C (PDB);
//   CEngineInternalPrimitiveStaticMesh::ObjectTransform +0x70; CEngineSubPrimitiveBase::Parent +0x0C (PDB).
// Shape: the cloth primitive is fetched before the simulation; the owner pointer is one local; the centre is transformed in
//   one C3DVector constructor call with each component written X-term, Y-term, Z-term, translation (VC7.1 then evaluates the
//   Z term first as retail does); the vertex count is the FableWin inline CParticleProgram::GetVertexPositionCount().
// Classes: all from the shared headers but CEngineSimulationManager: the members that CalculateFadeOut reads are private in its retail class, so the
//   generated layout stands in under the class's name.
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_RENDERACCESS
#define FABLE_RETAIL_CPARTICLEPROGRAM_PREPAREFORRENDERING
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CENGINECLOTHRENDERER_MEMBERS
#define FABLE_RETAIL_CENGINECLOTHRENDERER_RENDER
#define FABLE_RETAIL_CENGINECLOTHRENDERER_GETPOSITIONBUFFER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_VT_CENGINECLOTHSIMULATIONSTATICMESH
#define FABLE_RETAIL_CENGINECLOTHSIMULATIONSTATICMESH_RENDER
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CPARTICLESIMULATION
#define FABLE_RETAIL_C3DPRIMITIVE2_CLOTHPRIMITIVES
#define FABLE_RETAIL_C3DPRIMITIVE2_GETCLOTHPRIMITIVE
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CURRENTINTERPOLATE_PRIVATE
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_ACCESSORS
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVESTATICMESH
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#include <math.h>
#define CEngineSimulationManager CEngineSimulationManagerLayout
#include "engine/CEngineSimulationManager.h"
#undef CEngineSimulationManager
#include "engine/CEngineCamera.h"

#include "engine/C3DVector.h"
#include "engine/C4DVector.h"
#include "engine/CMatrix3x4.h"
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"
#include "engine/CParticleSimulation.h"
#include "engine/CParticleProgram.h"
#include "engine/C3DClothPrimitive.h"
#include "engine/C3DBoundingSphere.h"
#include "engine/C3DPrimitive2.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "stlport/fable_containers.h"
#include "engine/CEngineInternalPrimitiveBase.h"
#include "engine/CEngineInternalPrimitiveStaticMesh.h"
#include "engine/CEngineSubPrimitiveStaticMesh.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/CEngineClothRenderer.h"
#include "engine/CEnginePrimitiveRenderer.h"
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80 (the engine's primitive-renderer component; Codex name fix 2026-11-10)
class CEngineSimulationManager : public CEngineSimulationManagerLayout { };
namespace NEngineInternal { extern CEngineSimulationManager* GPSimulationManager; }   // 0x01436E68
namespace NEngineInternal { extern CEngineCamera* GPCamera; }      // 0x01436EA0

#include "engine/CEngineClothSimulationStaticMesh.h"

// the landed 0x00B806E0 body (a real retail callee of this TU, out of line)
__declspec(noinline) float CEngineClothSimulationMeshBase::CalculateFadeOut(const C3DVector& position) const
{
    float fade = 0.0f;
    float distance = (position - NEngineInternal::GPCamera->PeekCameraPos()).GetMagnitude();
    const CEngineSimulationManager* manager = NEngineInternal::GPSimulationManager;
    float fadeBegin = manager->SimFadeBegin * manager->Zoom;
    fadeBegin *= manager->SimRadius;
    if (distance > fadeBegin) {
        float radius = manager->Zoom * manager->SimRadius;
        fade = (distance - fadeBegin) / (radius - fadeBegin);
        if (fade > 1.0f)
            fade = 1.0f;
    }
    return fade;
}

void CEngineClothSimulationStaticMesh::Render(const C3DPrimitive2& primitive, const CEngineSubPrimitiveStaticMesh& subPrimitive, ERenderPassType passType)
{
    for (unsigned long i = 0; i < ParticleSims.size(); ++i) {
        const C3DClothPrimitive* clothPrimitive = primitive.GetClothPrimitive(i);
        CParticleSimulation* simulation = ParticleSims[i].Get();
        CEngineInternalPrimitiveStaticMesh* owner = static_cast<CEngineInternalPrimitiveStaticMesh*>(Owner);
        C3DVector centre = MeshInfo->GetBoundingSphere().Center;
        float fade = CalculateFadeOut(C3DVector(
            centre.X * owner->ObjectTransform.E11 + centre.Y * owner->ObjectTransform.E21 + centre.Z * owner->ObjectTransform.E31 + owner->ObjectTransform.E41,
            centre.X * owner->ObjectTransform.E12 + centre.Y * owner->ObjectTransform.E22 + centre.Z * owner->ObjectTransform.E32 + owner->ObjectTransform.E42,
            centre.X * owner->ObjectTransform.E13 + centre.Y * owner->ObjectTransform.E23 + centre.Z * owner->ObjectTransform.E33 + owner->ObjectTransform.E43));
        CParticleProgram* program = clothPrimitive->ParticleProgram.Get();
        C4DVector* buffer = NEngineInternal::GPPrimitiveRenderer->ClothRenderer->GetPositionBuffer(program->GetVertexPositionCount());
        program->PrepareForRendering(buffer, *simulation, owner->GetCurrentInterpolate(), fade);
        NEngineInternal::GPPrimitiveRenderer->ClothRenderer->RenderClothPrimitive(*simulation, *clothPrimitive, primitive, subPrimitive, *owner,
            subPrimitive.PeekObjectTransform(), passType, NEngineInternal::GPPrimitiveRenderer->GetBlockOnLoad());
    }
}
