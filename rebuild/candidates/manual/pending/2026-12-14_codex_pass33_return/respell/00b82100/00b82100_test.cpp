#define FABLE_TEST_LINK_SUBJECT
#ifdef FABLE_TEST_BONE_CACHE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_BONESCALINGS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#endif
#include <assert.h>
#include <stdio.h>
#include <string.h>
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


typedef CCountedPointer<CParticleSimulation> SimPtr;
typedef CCountedPointer<C3DClothPrimitive> ClothPtr;
static unsigned long object[64], info[64], lodData[16], manager[8], mesh[128], owner[128], bankData[512];
static unsigned long programs[5][128], primitives[3][40], pool[64], scales[8];
static C3DClothPrimitive pieces[5];
static ClothPtr cloth[5];
static SimPtr sims[5];
static void* slots[9];
static unsigned phase, n, setups, steps, clears, saved, loads, releases, resetCount, level, fail;
static bool run, loaded;
namespace N3DMeshAllocators {
    CMovableResourceMemoryPool* ClothMemoryPool = reinterpret_cast<CMovableResourceMemoryPool*>(pool);
}
static void __fastcall wrong() { assert(false); }
static bool __fastcall calc(void* p)
{
    assert(p==object && phase==1);
    phase=2;
    return run;
}
static void __fastcall releaseMesh(void* p)
{
    assert(p==mesh && !releases);
    ++releases;
}
void CEngineClothSimulationMeshBase::UpdateTransform()
{
    assert(static_cast<void*>(this)==object && !phase);
    phase=1;
}
static void freeSims()
{
    for (unsigned j=0;j<5;++j) {
        delete sims[j].Data;
        sims[j].Data=0;
    }
    object[4]=object[3];
}
void CEngineClothSimulationMeshBase::ClearParticleSims()
{
    assert(static_cast<void*>(this)==object && !clears);
    assert((!run && phase==2) || (phase==4 && setups==fail+1));
    ++clears;
    freeSims();
}
bool C3DMeshInfo::GetMesh(CCountedPointer<const C3DMesh2>& out,unsigned long lod,unsigned long flags) const
{
    assert(static_cast<const void*>(this)==info && phase==2 && lod==level && flags==4);
    assert(!out.Info && !out.Data);
    ++loads;
    phase=3;
    out.Data=reinterpret_cast<const C3DMesh2*>(mesh);
    out.Info=new CCPPointerInfo(1,releaseMesh,mesh);
    return loaded;
}
#ifdef FABLE_TEST_BONE_CACHE
static unsigned long startState[16], cacheHeader[4], record[8], morph[4];
void CEngineInternalPrimitiveAnimatedMesh::InitialiseBoneScalings(const C3DMesh2& arg) const
{
    assert(static_cast<const void*>(this)==owner && static_cast<const void*>(&arg)==mesh && phase==3);
    cacheHeader[1]=reinterpret_cast<unsigned long>(record);
    phase=4;
}
#else
const C3DVector* CEngineInternalPrimitiveAnimatedMesh::GetBoneScalings(const C3DMesh2& arg) const
{
    assert(static_cast<const void*>(this)==owner && static_cast<const void*>(&arg)==mesh && phase==3);
    phase=4;
    return reinterpret_cast<const C3DVector*>(scales);
}
#endif
template<> void std::vector<SimPtr>::resize(unsigned int count)
{
    assert(count==n && static_cast<void*>(this)==object+3 && phase==4 && empty());
    object[4]=reinterpret_cast<unsigned long>(sims+n);
}
template<> void SimPtr::Reset(CParticleSimulation* p)
{
    assert(this==sims+resetCount && !Data && p && phase==4);
    ++resetCount;
    Data=p;
}
inline bool CMovableResource::CanRelocateData(long) const { assert(false); return false; }
inline unsigned long CMovableResource::Verify() const { assert(false); return 0; }
#ifndef FABLE_TEST_REAL_PARTICLE
CParticleSimulation::CParticleSimulation() {}
#endif
inline CParticleSimulation::~CParticleSimulation() {}
inline void CParticleSimulation::RelocateData(long,void*,void*,long) { assert(false); }
static void checkArgs(unsigned i,const CParticleProgram* program,CParticleSimulation& simulation,
    const C3DAnimationBlendState& blend,C3DAnimationManager& anim,const C3DVector* vectors,
    const C3DMesh2& data,const CParticleContext& ctx)
{
    assert(i<n && phase==4 && static_cast<const void*>(program)==programs[i]);
    assert(&simulation==sims[i].Data && static_cast<const void*>(&blend)==owner+31);
    assert(static_cast<void*>(&anim)==manager && static_cast<const void*>(vectors)==scales);
    assert(static_cast<const void*>(&data)==mesh && static_cast<const void*>(&ctx)==object);
}
bool CParticleProgram::SetupSimulation(CParticleSimulation& simulation,const C3DAnimationBlendState& blend,
    C3DAnimationManager& anim,const C3DVector* vectors,const C3DMesh2& data,
    CMovableResourceMemoryPool& mem,const CParticleContext& ctx) const
{
    assert(resetCount==setups+1 && static_cast<void*>(&mem)==pool);
    checkArgs(setups,this,simulation,blend,anim,vectors,data,ctx);
    return setups++!=fail;
}
void CParticleProgram::SaveStateToInterpolateFrom(CParticleSimulation& simulation)
{
    assert(saved==steps && saved<n && static_cast<void*>(this)==programs[saved]);
    assert(&simulation==sims[saved].Data);
    ++saved;
}
void CParticleProgram::SimulationStep(CParticleSimulation& simulation,const CParticleContext& ctx,
    const C3DAnimationBlendState& blend,C3DAnimationManager& anim,const C3DVector* vectors,const C3DMesh2& data) const
{
    assert(saved==steps+1);
    checkArgs(steps,this,simulation,blend,anim,vectors,data,ctx);
    ++steps;
}
int main()
{
    for (unsigned j=0;j<9;++j) slots[j]=reinterpret_cast<void*>(&wrong);
    slots[8]=reinterpret_cast<void*>(&calc);
    object[0]=reinterpret_cast<unsigned long>(slots);
    object[3]=reinterpret_cast<unsigned long>(sims);
    object[5]=reinterpret_cast<unsigned long>(sims+5);
    object[42]=reinterpret_cast<unsigned long>(info);
    object[43]=1;
    object[44]=reinterpret_cast<unsigned long>(owner);
#ifdef FABLE_TEST_BONE_CACHE
    owner[30]=reinterpret_cast<unsigned long>(startState);
    startState[6]=reinterpret_cast<unsigned long>(morph);
    owner[53]=reinterpret_cast<unsigned long>(cacheHeader);
    mesh[58]=record[4]=407;
    record[1]=reinterpret_cast<unsigned long>(cacheHeader);
    record[5]=reinterpret_cast<unsigned long>(scales);
    record[6]=record[7]=reinterpret_cast<unsigned long>(scales+3);
#endif
    owner[20]=reinterpret_cast<unsigned long>(info);
    info[1]=reinterpret_cast<unsigned long>(bankData);
    bankData[240]=reinterpret_cast<unsigned long>(manager);
    mesh[37]=reinterpret_cast<unsigned long>(primitives);
    primitives[1][8]=reinterpret_cast<unsigned long>(cloth);
    primitives[1][10]=reinterpret_cast<unsigned long>(cloth+5);
    for (unsigned c=0;c<5;++c) {
        pieces[c].ParticleProgram.Data=reinterpret_cast<CParticleProgram*>(programs[c]);
        cloth[c].Data=pieces+c;
    }
    CEngineClothSimulationAnimatedMesh* subject=reinterpret_cast<CEngineClothSimulationAnimatedMesh*>(object);
    unsigned count=0;
    for (unsigned i=0;i<8;++i) for (unsigned l=0;l<6;++l)
    for (n=0;n<=5;++n) for (fail=0;fail<6;++fail) {
#ifdef FABLE_TEST_BONE_CACHE
        cacheHeader[1]=0;
#endif
        run=(i&1)!=0;
        loaded=(i&2)!=0;
        const bool previous=(i&4)!=0;
        phase=setups=steps=clears=saved=loads=releases=resetCount=0;
        info[3]=l==5?0:reinterpret_cast<unsigned long>(lodData);
        level=l<4?l:~0u;
        for (unsigned k=0;k<4;++k) {
            info[20+k]=1;
            lodData[2+k]=l==k?reinterpret_cast<unsigned long>(mesh):0;
        }
        primitives[1][9]=reinterpret_cast<unsigned long>(cloth+n);
        object[4]=reinterpret_cast<unsigned long>(sims+(previous?n:0));
        if (previous) for (unsigned s=0;s<n;++s) sims[s].Data=new CParticleSimulation;
        subject->CEngineClothSimulationAnimatedMesh::RunSimulation();
        const bool active=run && loaded && n;
        const bool failed=active && !previous && fail<n;
        assert(loads==unsigned(run) && releases==loads && clears==unsigned(!run || failed));
        assert(setups==(!active || previous?0:failed?fail+1:n) && resetCount==setups);
        assert(saved==steps && steps==(active && !failed?n:0));
        assert(phase==(!run?2u:active?4u:3u));
        freeSims();
        ++count;
    }
    printf("00b82100_TEST PASS %u cloth cases\n",count);
    return 0;
}
