// NParticleEngine::CPSCUpdateNormal::GetParticleCount() -- sums GetNoParticles() over the live, initialised decal emitters
// Leaf: ?GetParticleCount@CPSCUpdateNormal@NParticleEngine@@UAEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0C830, 97 bytes (+15 int3 padding). RELOCATION_MATCH.
// Name: Ego_r.pdb 0x00ACD1F0 + FableWin.pdb 0x02F3ED40.
// Port (account B link-first, B_PEMITTER_1; binder of 0x00AEDCA0): the row-local CParticleEmitter / CIntelligentPointer / list /
//   CPSCUpdateNormal models are replaced by engine/CPSCUpdateNormal.h (DecalEmitterList std::list<CIntelligentPointer<CParticleEmitter> >
//   +0x9c; the override declared under the new add-only opt-in FABLE_RETAIL_CPSCUPDATENORMAL_GETCOUNTS) + engine/CParticleEmitter.h
//   (IsDead / IsInitialised inline bit tests, GetNoParticles 0x00AEDCA0 now bound by its PDB spelling) + engine/CIntelligentPointer.h.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CPARTICLE_SPRITE
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GETINTERPOLATED
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_PASS22_GETINTERPOLATED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_PLAIN_INLINE_PASS23
#define FABLE_RETAIL_CMATRIX3X4_PARTICLE_ADD_SET
#define FABLE_RETAIL_CMATRIX3X4_INVERSE_NO_TRANSLATE_PASS23
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_PARTICLE_EMITTER_VISIBILITY
#define FABLE_RETAIL_CPARTICLEEMITTER_KILL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPSCUPDATENORMAL_GETCOUNTS
#include "engine/CParticleEmitter.h"
#include "engine/CPSCUpdateNormal.h"

namespace NParticleEngine {
long CPSCUpdateNormal::GetParticleCount()
{
    long count = 0;
    for (std::list<CIntelligentPointer<CParticleEmitter> >::iterator it = DecalEmitterList.begin(); it != DecalEmitterList.end(); ++it) {
        if (it->Get() && !it->Get()->IsDead() && it->Get()->IsInitialised())
            count += it->Get()->GetNoParticles();
    }
    return count;
}
}
