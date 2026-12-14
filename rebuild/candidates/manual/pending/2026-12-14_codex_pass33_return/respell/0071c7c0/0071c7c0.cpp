// Leaf: ?AddParticles@CTCHeroMorph@@AAEXW4EHeroMorphType@@M@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_HERO_PARTICLE_MORPHS_PASS33
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include <math.h>
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CDefClassBase_GetSubDef.h"

void CTCHeroMorph::AddParticles(EHeroMorphType type, float strength)
{
    CDefPointer<const CHeroMorphDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    std::vector<CParticleMorphs::CEntry> entries;
    if (def->ParticleMorphs.GetAllMorphsOfType(type, entries)) {
        for (std::vector<CParticleMorphs::CEntry>::iterator it = entries.begin(); it != entries.end(); ++it) {
            if (it->StartAtMorphStrength - DELTA_NOTIONAL_ZERO <= strength &&
                it->EndAtMorphStrength + DELTA_NOTIONAL_ZERO >= strength) {
                CThing* particle;
                if (it->Blending && it->SecondParticleIndex > 0) {
                    float blend = 1.0f;
                    if (fabs(it->EndAtMorphStrength - it->StartAtMorphStrength) > DELTA_NOTIONAL_ZERO) {
                        blend = (strength - it->StartAtMorphStrength) /
                            (it->EndAtMorphStrength - it->StartAtMorphStrength);
                    }
                    particle = CTCDParticleEmitter::Create(it->ParticleIndex, it->SecondParticleIndex,
                        blend, GetParentThing().GetPos(), false);
                } else {
                    particle = CTCDParticleEmitter::Create(it->ParticleIndex, GetParentThing().GetPos(), false);
                }
                if (particle && !particle->IsDead()) {
                    CTCDParticleEmitter* emitter = 0;
                    particle->GetTCDriver(&emitter);
                    if (it->Location == MESH_LOCATION_POS) {
                        CCharString empty("");
                        emitter->AttachToThing(GetParentThing(), 8, empty, 0, 0.0f);
                    } else if (it->Location == MESH_LOCATION_DUMMY) {
                        const CCharString& name = it->LocationName;
                        emitter->AttachToThing(GetParentThing(), 10, name, it->LocationIndex, 0.0f);
                    } else if (it->Location == MESH_LOCATION_HELPER) {
                        const CCharString& name = it->LocationName;
                        emitter->AttachToThing(GetParentThing(), 12, name, it->LocationIndex, 0.0f);
                    }
                    ParticleEmitters.push_back(CIntelligentPointer<CThing>(particle));
                }
            }
        }
    }
}
