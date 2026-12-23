// NParticleEngine::CPSCDecalRenderer::Update(CParticleSystem&, const CParticleUpdateParameters<unsigned long,unsigned long>&, bool&) -- age the particle system's decals: give fresh decals their life (or pool them into an existing one), delete expired and inactive decals, reset a decal's collision state on its update tick, and report whether any decal is still alive
// Leaf: ?Update@CPSCDecalRenderer@NParticleEngine@@UAEXAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AA_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B1DB00, 219 bytes (+ int3 padding; `ret 0Ch`). Slot 9 of the vftable 0x012A09BC, its only reference.
// Name: Ego_r.pdb + FableWin.pdb. Was ?Update@CPSCDecalRenderer@@QAEXPAVCParticleSystem@@MAA_N@Z over local models of the four classes (the unread second parameter taken for a float).
// Shape: FableWin.pdb's /Od body 0x02F57730, statement for statement. The CDecal members (GetMaxLife, SetMaxLife, IsActive, GetLifetimer, Update, IncrementLifetimer) are expanded.
// Callees: NParticleEngine::GetTickRate 0x00AEA9F0, PoolDecal 0x00B1D790, CParticleSystem::DeleteDecal 0x00AF5690 (hidden result pointer), _ftol2 0x00BFEA70.
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CPARTICLESYSTEM
#define FABLE_RETAIL_CPARTICLESYSTEM_GETDECALLIST
#define FABLE_RETAIL_CDECAL
#define FABLE_RETAIL_CDECAL_PREPARE
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVE_ID_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLESYSTEM_UPDATE
#define FABLE_RETAIL_CPARTICLESYSTEM_CLEARDECAL
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CGRAPHICINFO_SPRITE
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_CDECAL_ISACTIVE_MAXLIFE
#define FABLE_RETAIL_CDECAL_GETSIZEFACTOR_NOARG
#define FABLE_RETAIL_CDECAL_POOLING
#define FABLE_RETAIL_CDECAL_UPDATE
#define FABLE_RETAIL_CPSCDECALRENDERER_DECALCOLLIDES
#define FABLE_RETAIL_CPSCDECALRENDERER_POOLDECAL
#define FABLE_RETAIL_CPSCDECALRENDERER_OVERRIDES
#define FABLE_RETAIL_CDECAL_AGE
#define FABLE_RETAIL_CPARTICLESYSTEM_DECAL_OWNERS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPSCDecalRenderer.h"
#include "engine/CDecal.h"
#include "engine/CParticleSystem.h"
#include "engine/CParticleEmitterManager.h"

namespace NParticleEngine {

long FABLE_FASTCALL GetTickRate();   // 0x00AEA9F0 ?GetTickRate@NParticleEngine@@YIJXZ

void CPSCDecalRenderer::Update(CParticleSystem& system, const CParticleUpdateParameters<unsigned long, unsigned long>&, bool& alive)
{
    const long max_life = (long)(GetTickRate() * DecalLifeSecs);
    for (std::list<CDecal*>::iterator it_decal = system.GetDecalList().begin(); it_decal != system.GetDecalList().end(); ) {
        CDecal* decal = *it_decal;
        if (decal->GetMaxLife() < 0) {
            if (PoolingEnable && PoolDecal(system, it_decal)) {
                it_decal = system.DeleteDecal(it_decal);
                continue;
            }
            decal->SetMaxLife(max_life);
        }
        if (decal->IsActive()) {
            if (decal->GetLifetimer() >= decal->GetMaxLife()) {
                it_decal = system.DeleteDecal(it_decal);
                continue;
            }
            decal->Update();
            decal->IncrementLifetimer();
            ++it_decal;
            alive = true;
        } else
            it_decal = system.DeleteDecal(it_decal);
    }
}

}
