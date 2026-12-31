// NParticleEngine::CParticleEmitterList::FindVisible(list<CCountedPointer<CParticleEmitter> >& visible, long maxCount,
// const CEnginePrimitivePrepareInfo& info) -- walk every emitter: drop dead ones, initialise new ones, and insert the
// visible ones into the caller's sorted list (trimming it back to maxCount from the far end, whose decals and particles
// are cleared); an invisible emitter that dies offscreen is killed and erased, otherwise its decals and particles clear
// Leaf: ?FindVisible@CParticleEmitterList@NParticleEngine@@QAEXAAV?$list@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@JABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEB2D0, 0x1C5 bytes (padded to 464), `ret 0Ch`.
// Callees: CParticleEmitter::IsVisible(float, CEnginePrimitivePrepareInfo*) 0x00AED2F0, CParticleEmitterList's sorted
//   insert 0x00AEB190, CParticleEmitter::ClearAllParticles(CIEngine*) 0x00AED140 and ClearAllDecals(CIEngine*) 0x00AED1E0,
//   CParticleEmitter::Kill 0x00AEE8C0, CParticleEmitter::Initialise(CIEngine*) 0x00AEE240,
//   the out-of-line list erase 0x00AEC7C0 (ICF-shared with list<CHoverAnim>::erase), operator delete 0x00BFE9BC,
//   free 0x00BFEA14 (the list node allocator).
// Callee identity (advisor t03 audit, kit t05, 2026-12-15): each clear pair calls ClearAllParticles (0x00AED140) first, then
//   ClearAllDecals (0x00AED1E0). Two sources: Ego_r.pdb and FableWin.pdb both order CParticleEmitter's ClearAllPrimitives,
//   ClearAllParticles, ..., ClearAllDecals (Ego_r 0x00AB2680 / 0x00AB2700 / 0x00AB2790), and retail 0x00AED140 sets emitter flag bit
//   0x08 after calling CParticleSystem::ClearAllParticles 0x00AF58A0 (the +0x1C list), 0x00AED1E0 bit 0x10 after ClearAllDecals 0x00AF58D0
//   (+0x20; both PDBs order the CParticleSystem pair Particles, Decals). The landed rows 0x00AED140 / 0x00AED1E0 already carry these
// The body stands in engine/CParticleEmitterList.h, where the rows that expand it use it.
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#define FABLE_RETAIL_EMITTER_LIST_INSERT_DECL_ONLY
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterList.h"
namespace {
void (NParticleEngine::CParticleEmitterList::*ReferenceFindVisible())(NParticleEngine::CParticleEmitterList::EmitterList&, long, const CEnginePrimitivePrepareInfo&)
{
    return &NParticleEngine::CParticleEmitterList::FindVisible;
}
}
