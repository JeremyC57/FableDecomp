// NParticleEngine::CParticleEmitterList::FindVisible(list<CCountedPointer<CParticleEmitter> >& visible, long maxCount,
// const CEnginePrimitivePrepareInfo& info) -- walk every emitter: drop dead ones, initialise new ones, and insert the
// visible ones into the caller's sorted list (trimming it back to maxCount from the far end, whose decals and particles
// are cleared); an invisible emitter that dies offscreen is killed and erased, otherwise its decals and particles clear
// Leaf: ?FindVisible@CParticleEmitterList@NParticleEngine@@QAEXAAV?$list@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@JABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEB2D0, 0x1C5 bytes (padded to 464), `ret 0Ch`.
// Callees: CParticleEmitter::IsVisible(float, const CEnginePrimitivePrepareInfo&) 0x00AED2F0, CParticleEmitterList's sorted
//   insert 0x00AEB190, CParticleEmitter::ClearAllParticles(CIEngine*) 0x00AED140 and ClearAllDecals(CIEngine*) 0x00AED1E0,
//   CParticleEmitter::Kill 0x00AEE8C0, CParticleEmitter::Initialise(CIEngine*) 0x00AEE240,
//   the out-of-line list erase 0x00AEC7C0 (ICF-shared with list<CHoverAnim>::erase), operator delete 0x00BFE9BC,
//   free 0x00BFEA14 (the list node allocator).
// Callee identity (advisor t03 audit, kit t05, 2026-12-15): each clear pair calls ClearAllParticles (0x00AED140) first, then
//   ClearAllDecals (0x00AED1E0). Two sources: Ego_r.pdb and FableWin.pdb both order CParticleEmitter's ClearAllPrimitives,
//   ClearAllParticles, ..., ClearAllDecals (Ego_r 0x00AB2680 / 0x00AB2700 / 0x00AB2790), and retail 0x00AED140 sets emitter flag bit
//   0x08 after calling CParticleSystem::ClearAllParticles 0x00AF58A0 (the +0x1C list), 0x00AED1E0 bit 0x10 after ClearAllDecals 0x00AF58D0
//   (+0x20; both PDBs order the CParticleSystem pair Particles, Decals). The landed rows 0x00AED140 / 0x00AED1E0 already carry these
//   names; this row's model had them crossed (relocation-masked call bytes). Bytes unchanged; the two call relocations swap names.
// Layout: STLport list nodes {next, prev, data}; the emitter flag word at +0x40 (bit 5 Dead, bit 7 ContinuousEmitter,
//   bit 8 Initialised) and flag byte at +0x44 (bit 4 AlwaysUpdate, bit 5 DieIfOffscreen) are the PDB bitfields 0xC
//   lower (12-byte vectors in retail). The prepare info keeps two distances at +0x4/+0x24 and the engine at +0x34.
// Shape: the two distances are read into locals up front; the visibility test is an if/else of two IsVisible calls that
//   the compiler tail-merges into one call (a ternary argument spills a temp); the iterator is a class with a user copy
//   constructor (passed by value through `push ecx; mov eax,esp`, returned through a hidden slot), and the out-of-line
//   erase result is named before assignment (assigning directly reads through eax instead of the slot); each clear pair
//   shares one `CIEngine* engine` local.
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
// Leaf: ?PreparePrimitives@CParticleEmitterManager@NParticleEngine@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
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
#define FABLE_RETAIL_EMITTER_LIST_FIND_VISIBLE_OWNER_PASS32
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
