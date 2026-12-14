// CParticleEmitterManager::StartFrame(CEnginePrimitivePrepareInfo*) -- walk the active emitters: drop (and release) the dead ones and start the frame of every initialised one, with the normal interpolation for always-updating emitters and the bullet-time one for the rest
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data are the header CCountedPointer's (same offsets); the local CCPPointerInfo members m_count->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AEB550, length 176 bytes (`ret 4`).
// Callees: CParticleEmitter::StartFrame(float, CEnginePrimitivePrepareInfo*) @ 0x00AEEBA0; free @ 0x00BFEA14 (list node),
//          operator delete @ 0x00BFE9BC (count block).
// Layout: as Update 0x00AEB4A0; the prepare info starts with CInterpolationInfo (Current.WFInterpolate +4,
// BulletTimeCurrent.WFInterpolate +0x24).
// Shape: the two StartFrame calls (if/else) tail-merge into one call with the info pushed first; both interpolation values are read into locals before the loop (one homed in the dead argument
// slot), `this` is kept in a frame slot for the end() test; erase() inline as in Update.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CParticleEmitter at retail offsets (as the landed GetParticleStats 0x00AEB000): the ushort flag word at +0x40,
//   the uchar flag byte at +0x44 (PDB +0x4c / +0x50).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/00aeb550 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_LIST_POPBACK
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CPARTICLEEMITTER_GETPRIORITY
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
// Leaf: ?StartFrame@CParticleEmitterManager@NParticleEngine@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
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
void CParticleEmitterManager::StartFrame(const CEnginePrimitivePrepareInfo& info)
{
    float interpolate = info.Interpolate.Current.WFInterpolate;
    float bulletTimeInterpolate = info.Interpolate.BulletTimeCurrent.WFInterpolate;
    CParticleEmitterList::EmitterList::iterator it = ActiveEmitters.Begin();
    while (it != ActiveEmitters.End()) {
        CParticleEmitter* emitter = (*it).Get();
        if (emitter->IsDead()) {
            it = ActiveEmitters.Erase(it);
            continue;
        }
        if (emitter->IsInitialised()) {
            if (emitter->GetAlwaysUpdate())
                emitter->StartFrame(interpolate,info);
            else
                emitter->StartFrame(bulletTimeInterpolate,info);
        }
        ++it;
    }
}
}
