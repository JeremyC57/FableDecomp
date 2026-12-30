#ifndef FABLE_ENGINE_CPARTICLESIMULATION_H
#define FABLE_ENGINE_CPARTICLESIMULATION_H
// CParticleSimulation (Ego_r TPI, struct_layouts_egor.tsv; RTTI base CMovableResource): RenderData +0x04
// (CCountedPointer<CParticleSimulationRenderData>), Timestep +0x0C, TimestepChanged +0x10, TimestepMultiplier +0x14, Size +0x18,
// Positions +0x1C, LastPositions +0x20, SavedPositions +0x24, Accelerations +0x28, SimulationAlphas +0x2C, MaximumAdjustment +0x30,
// GravityStrength +0x34, WindStrength +0x38, DraggingEnable +0x3C, DraggingRotational +0x3D, DraggingStrength +0x40,
// AccelerationEnable +0x44, GlobalDamping +0x48, CurrentTime +0x50, BoundingBox +0x58, BoundingBoxValid +0x70, MemoryHandle +0x74,
// MemoryPool +0x78; sizeof 0x80 (no container members, so the Ego_r offsets are retail's; 0x00AE0070 reads Size +0x18 /
// Positions +0x1C of CParticleProgram::InitialSimulation at +0x08). Inline accessors (FableWin): GetParticleCount
// ?GetParticleCount@CParticleSimulation@@QBEKXZ, GetParticlePosition ?GetParticlePosition@CParticleSimulation@@QBE?AVC3DVector@@K@Z,
// PeekParticlePositions, SetParticlePosition. CParticleProgram reads the protected members (OptimiseSpringOrder, Size /
// SimulationAlphas): friend.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CMOVABLERESOURCE
#endif
#include "engine/CMovableResource.h"
#include "engine/CCountedPointer.h"
#include "engine/C4DVector.h"
#include "engine/C3DBoundingBox.h"
class CParticleSimulationRenderData;
#ifdef FABLE_RETAIL_CPARTICLESIMULATION
class CParticleDistanceConstraint;
#endif
class CMovableResourceMemoryPool;
#ifdef FABLE_RETAIL_CPARTICLESIMULATION_READFROMFILE
class CDataInputStream;
#endif
class CParticleSimulation : public CMovableResource {
    friend class CParticleProgram;
public:
    CParticleSimulation();
    CParticleSimulation(const CParticleSimulation&);
    virtual ~CParticleSimulation();
    virtual void RelocateData(long,void*,void*,long);
    unsigned long GetParticleCount() const { return Size; }
    C3DVector GetParticlePosition(unsigned long index) const { return Positions[index].ToC3DVector(); }
    const C4DVector* PeekParticlePositions() const { return Positions; }
    void SetParticlePosition(unsigned long index,const C3DVector& vect) { Positions[index].Initialise(vect,1.0f); }
#ifdef FABLE_RETAIL_CPARTICLESIMULATION
    // Chunk 748: FableWin.pdb ?CopyFrom@CParticleSimulation@@QAE_NABV1@AAVCMovableResourceMemoryPool@@@Z, retail 0x00ADF610
    // (called by CParticleProgram::SetupSimulation 0x00AE29D0 with the program's InitialSimulation).
    bool CopyFrom(const CParticleSimulation& other, CMovableResourceMemoryPool& pool);
private:
    // FableWin.pdb ?SatisfyDistanceConstraints@CParticleSimulation@@AAEXPBVCParticleDistanceConstraint@@K@Z, retail 0x00ADF960.
    void SatisfyDistanceConstraints(const CParticleDistanceConstraint* constraints, unsigned long count);
#ifdef FABLE_RETAIL_PARTICLE_EXECUTE_PASS32
    void SatisfyMinMaxDistanceConstraints(const class CParticleMinMaxDistanceConstraint*, unsigned long) {}
    void SatisfyUnbendConstraints(const class CParticleUnbendConstraint*, unsigned long) {}
    void SatisfySphereCollisionConstraints(const class CParticleSphereCollisionConstraint*, unsigned long) {}
#endif
public:
#endif
#ifdef FABLE_RETAIL_CPARTICLESIMULATION_READFROMFILE
    // Overlay opt-in (chunkQ24, row 0x00AE1BC0): FableWin.pdb / Ego_r.pdb
    // ?ReadFromFile@CParticleSimulation@@QAE_NAAVCDataInputStream@@AAVCMovableResourceMemoryPool@@@Z (retail 0x00AE1BC0),
    // ?AllocateArrays@CParticleSimulation@@AAE_NAAVCMovableResourceMemoryPool@@@Z (private, 0x00ADF2A0) and
    // ?ReadVectorArray@CParticleSimulation@@KIXPAVC4DVector@@KAAVCDataInputStream@@M@Z (protected static __fastcall, 0x00AE1730);
    // the landed rows 0x00ADF2A0 / 0x00AE1730 bind both callees.
    bool ReadFromFile(CDataInputStream& in, CMovableResourceMemoryPool& pool);
private:
    bool AllocateArrays(CMovableResourceMemoryPool& pool);
protected:
    static void __fastcall ReadVectorArray(C4DVector* vectors, unsigned long count, CDataInputStream& in, float w);
public:
#endif
#ifdef FABLE_RETAIL_CPARTICLESIMULATION_WRITEVECTORARRAY
    // Opt-in (row 0x00AE18C0): Ego_r.pdb / FableWin.pdb ?WriteVectorArray@CParticleSimulation@@KIXPBVC4DVector@@KAAVCDataOutputStream@@@Z
    // (protected static). Declaration only.
protected:
    static void FABLE_FASTCALL WriteVectorArray(const C4DVector* vectors, unsigned long count, class CDataOutputStream& out);   // 0x00AE18C0
public:
#endif
#ifdef FABLE_RETAIL_CPARTICLESIMULATION_MUTABLE_RENDERDATA
    // Overlay opt-in (wfA4, row 0x00BB2540): the renderer's cache, created / released through a const CParticleSimulation&
    // (CEngineClothRenderer::RenderPolygons calls Reset 0x00BB64A0 and the inline ReleaseData on it). No layout change.
    mutable CCountedPointer<CParticleSimulationRenderData> RenderData;
#else
    CCountedPointer<CParticleSimulationRenderData> RenderData;
#endif
protected:
    float Timestep;
    bool TimestepChanged;
    float TimestepMultiplier;
    unsigned long Size;
    C4DVector* Positions;
    C4DVector* LastPositions;
    C4DVector* SavedPositions;
    C4DVector* Accelerations;
    float* SimulationAlphas;
    float MaximumAdjustment;
    float GravityStrength;
    float WindStrength;
    bool DraggingEnable;
    bool DraggingRotational;
    float DraggingStrength;
    bool AccelerationEnable;
    float GlobalDamping;
private:
    double CurrentTime;
    C3DBoundingBox BoundingBox;
    bool BoundingBoxValid;
    long MemoryHandle;
    CMovableResourceMemoryPool* MemoryPool;
};
FABLE_STATIC_ASSERT_AT(88, sizeof(CParticleSimulation)==0x80);
#endif
