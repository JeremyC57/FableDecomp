// NParticleEngine::CParticleEmitterManager::PreparePrimitives(const CEnginePrimitivePrepareInfo& info) -- with particles enabled: start the frame, collect the visible emitters, record their count and let each prepare its primitives (always-update emitters at the real interpolation time, the rest at the bullet-time one); with particles disabled: clear every active emitter's primitives once
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AEB990, 242 bytes, `ret 4`. PDB: ?PreparePrimitives@CParticleEmitterManager@NParticleEngine@@QAEXABVCEnginePrimitivePrepareInfo@@@Z.
// Callees: CParticleEmitterManager::StartFrame 0x00AEB550, CParticleEmitterList::FindVisible(list&, long, const info&)
//   0x00AEB2D0, CParticleEmitter::PreparePrimitives(float, const info&) 0x00AEE560, CParticleEmitter::ClearAllPrimitives
//   (CIEngine*) 0x00AEE940, list<CCountedPointer<CParticleEmitter> >::clear 0x00AEC840 (catalogued as a propagated
//   remove_if), malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport list head node). The enable flag is the byte global
//   0x0139950C (descriptive name).
// Layout: CEnginePrimitivePrepareInfo (Ego_r.pdb): Interpolate.Current.WFInterpolate +4, Interpolate.BulletTimeCurrent
//   .WFInterpolate +0x24, Engine +0x34. CParticleEmitterManager (retail, 8 bytes below the PDB after the 4-byte STLport list
//   in CParticleEmitterList): ActiveEmitters +0, PerlinNoise +8, MaxVisibleEmitters +0x1008, VisibleEmitterCount +0x100C,
//   Cleared / EnableDecals bits +0x1010. CParticleEmitter: AlwaysUpdate is bit 4 of the byte at retail +0x44 (PDB +0x50).
// Shape: stand-in same-TU callee bodies above (see there); the visible list is a local STLport list (malloc'd self-linked head) homed in the dead `info` argument slot; both
//   times are copied to locals before StartFrame; the time choice is an if/else of two complete PreparePrimitives calls
//   (VC merges them: `push info` hoisted, one push per arm, one call; a ternary argument goes through a frame temporary).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU callees compiled ahead of PreparePrimitives (retail keeps the visible list's head node in esi across both calls,
//   i.e. VC7.1 knew neither writes the list object itself): list::clear is the real 0x00AEC840 body (release each counted
//   pointer, free the node, relink the head); FindVisible 0x00AEB2D0 is a STAND-IN that keeps only its contract (filter the
//   active list into `result` with an inline push_back, the visibility test opaque) -- it is not graded.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/00aeb990 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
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
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"
#include "engine/CParticleEmitterManager.h"
namespace NParticleEngine {
void CParticleEmitterManager::PreparePrimitives(const CEnginePrimitivePrepareInfo& info)
{
    typedef std::list<CCountedPointer<CParticleEmitter> > EmitterList;
    if (IsRenderingEnabled()) {
        Cleared = false;
        float currentTime = info.Interpolate.Current.WFInterpolate;
        float bulletTime = info.Interpolate.BulletTimeCurrent.WFInterpolate;
        StartFrame(info);
        EmitterList visible;
        ActiveEmitters.FindVisible(visible,MaxVisibleEmitters,info);
        VisibleEmitterCount = visible.size();
        for (EmitterList::iterator it = visible.begin(); it != visible.end(); ++it) {
            if ((*it)->GetAlwaysUpdate())
                (*it)->PreparePrimitives(currentTime,info);
            else
                (*it)->PreparePrimitives(bulletTime,info);
        }
    } else if (!Cleared) {
        for (EmitterList::iterator it = ActiveEmitters.Begin(); it != ActiveEmitters.End(); ++it)
            (*it)->ClearAllPrimitives(info.Engine);
        Cleared = true;
    }
}
}
