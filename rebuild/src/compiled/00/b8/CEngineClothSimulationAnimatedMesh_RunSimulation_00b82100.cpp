// CEngineClothSimulationAnimatedMesh::RunSimulation() -- update the cloth transform and run state (clearing the particle simulations when it should not run); fetch the best loaded LOD mesh, and for the mesh primitive with particle systems create one particle simulation per system on first use (set up against the owner blend state, animation manager and bone scalings; any failure clears them all), then save positions and step every simulation
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B82100, length 558 bytes (`ret`, virtual ?RunSimulation@CEngineClothSimulationAnimatedMesh@@UAEXXZ).
// Callees: UpdateTransform 0x00B81050, own slot 8 (+0x20) CalcAndSetRunState, ClearParticleSims 0x00B81D60, C3DMeshInfo::GetMesh 0x00A25E70,
//   the out-of-line counted-pointer destructor body 0x00A36EC0 (manifest "_Dest_val<...COptimisedPrimitive>" is a byte-identical COMDAT),
//   CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings 0x00B83750, the simulation vector resize 0x00B840A0, operator new 0x00BFEA1A,
//   CParticleSimulation ctor 0x00AE0600 (manifest "GetDefaultVal<CPhysicalPrimitiveInit>"), CCountedPointer::Reset 0x00B82A50,
//   CParticleProgram::SetupSimulation 0x00AE29D0 / SavePositions 0x00ADF5B0 / SimulationStep 0x00AE2D20, operator delete 0x00BFE9BC.
//   Global N3DMeshAllocators::ClothMemoryPool 0x013D2D70.
// Layout: retail CEngineClothSimulationMeshBase (ParticleSims 12-byte vector +0xc, MeshInfo +0xa8, PrimitiveIndex +0xac, Owner +0xb0) as the landed
//   CalcAndSetRunState 0x00B81230; C3DMeshInfo as GetMesh 0x00A25E70; C3DMesh2 primitives +0x94 (0xa0-byte entries, particle systems vector +0x20);
//   the owner blend state +0x7c and animation +0x50 -> +4 -> +0x3c0 manager. Modelled locally.
// Shape: the first failure exit releases the mesh pointer inline, the empty-primitive exit calls the out-of-line destructor; the set-up loop names
//   the simulation and the program before the call (a direct chained call interleaves the pushes and tail-merges the two inline releases).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NF166 (round 10, q4889): FableWin.pdb + Ego_r.pdb spellings (public const, references; `ret 1Ch` = 7 args / `ret 18h` = 6), the landed
//   self Leaves of 0x00AE29D0 / 0x00AE2D20. Were non-const all-pointer stand-ins (QAE ... PAV).
//   Name fix (agentNF27, 2026-11-12, FAM10 NAME_FIXES): the elements are the shared CCountedPointer<CParticleSimulation> and their
//   out-of-line Reset 0x00B82A50 is FableWin.pdb ?Reset@?$CCountedPointer@VCParticleSimulation@@@@QAEXPAVCParticleSimulation@@@Z
//   (stores DeleteData<CParticleSimulation> 0x00B825D0), was the stand-in ?Reset@CParticleSimPointer@@. Declared only
//   (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL).
//   Name-fix 2026-11-12: the simulation vector is the STLport std::vector<CCountedPointer<CParticleSimulation> > (12 bytes) and
//   0x00B840A0 is Ego_r.pdb 00bf9f40 + FableWin.pdb 02d7ef00 ?resize@?$vector@V?$CCountedPointer@VCParticleSimulation@@@@V?$allocator@V?$CCountedPointer@VCParticleSimulation@@@@@std@@@std@@QAEXI@Z
//   (the one-argument resize, declared only; landed 0x00B81F30 binds it so). Was the stand-in CParticleSimArray::resize.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00b82100 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
