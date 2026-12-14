// Leaf: ?RunSimulation@CEngineClothSimulationAnimatedMesh@@UAEXXZ
// Flags: /O2 /Oy /W3
// Same detail-level selection and counted mesh as the static simulation at 00B81F30.
// The owner's animation ends at Anim.EndState (+0x7C), with the manager from its own mesh bank.
#define FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ANIM
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_GETBONETRANSFORMATIONS
#include "fable_compiler.h"
void __cdecl operator delete(void* p);                     // 0x00BFE9BC
void* __cdecl operator new(unsigned int size);             // 0x00BFEA1A
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_C3DPRIMITIVE2_CLOTHPRIMITIVES
#define FABLE_RETAIL_CPARTICLEPROGRAM
#define FABLE_RETAIL_CPARTICLEPROGRAM_UNSKINNED_SIMULATION
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CArray.h"
#include "engine/CMatrix3x4.h"
#include "engine/CBankFile.h"
#include "engine/CGraphicDataBank.h"
#include "engine/CMeshDataBank.h"
#include "engine/CParticleSimulation.h"
#include "engine/CParticleProgram.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DMesh2.h"
#include "engine/C3DClothPrimitive.h"
namespace N3DMeshAllocators { extern CMovableResourceMemoryPool* ClothMemoryPool; }   // 0x013D2D70: Ego_d.pdb ?ClothMemoryPool@N3DMeshAllocators@@3PAVCMovableResourceMemoryPool@@A (NF94, q11257; was g_ParticleMemoryPool)

#include "engine/CEngineClothSimulationMeshBase.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"

class CEngineClothSimulationAnimatedMesh : public CEngineClothSimulationMeshBase {
public:
    virtual void RunSimulation();
protected:
    virtual bool CalcAndSetRunState();
};

void CEngineClothSimulationAnimatedMesh::RunSimulation()
{
    UpdateTransform();
    if (!CalcAndSetRunState()) {
        ClearParticleSims();
        return;
    }
    CCountedPointer<const C3DMesh2> mesh;
    if (!MeshInfo->GetMesh(mesh, MeshInfo->GetBestCurrentDetailLevel(), 4))
        return;
    C3DPrimitive2& primitive = mesh->Primitives[PrimitiveIndex];
    if (primitive.ClothPrimitives.empty())
        return;
    CEngineInternalPrimitiveAnimatedMesh* owner = static_cast<CEngineInternalPrimitiveAnimatedMesh*>(Owner);
    const C3DAnimationBlendState& blend = owner->Anim.EndState;
    const C3DVector* scalings = owner->GetBoneScalings(*mesh);
    C3DAnimationManager& manager = owner->MeshInfo->GetAnimationManager();
    if (ParticleSims.empty()) {
        unsigned long count = primitive.ClothPrimitives.size();
        ParticleSims.resize(count);
        for (unsigned long i = 0; i < count; ++i) {
            ParticleSims[i].Reset(new CParticleSimulation);
            CParticleSimulation* simulation = ParticleSims[i].Data;
            CParticleProgram* program = primitive.ClothPrimitives[i]->ParticleProgram.Data;
            if (!program->SetupSimulation(*simulation, blend, manager, scalings, *mesh,
                                          *N3DMeshAllocators::ClothMemoryPool, *this)) {
                ClearParticleSims();
                break;
            }
        }
    }
    for (unsigned long i = 0; i < ParticleSims.size(); ++i) {
        C3DClothPrimitive* cloth = primitive.ClothPrimitives[i].Data;
        CParticleSimulation* simulation = ParticleSims[i].Data;
        cloth->ParticleProgram->SaveStateToInterpolateFrom(*simulation);
        cloth->ParticleProgram->SimulationStep(*simulation, *this, blend, manager, scalings, *mesh);
    }
}
