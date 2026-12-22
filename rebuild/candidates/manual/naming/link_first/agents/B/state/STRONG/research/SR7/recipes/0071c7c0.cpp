// Leaf: ?AddParticles@CTCHeroMorph@@AAEXW4EHeroMorphType@@M@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_CONVERSION
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPH_CTORS
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET_ADDTEXTUREMORPH_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_CURSOR_COPY_INLINE_PASS22
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_OWNER_PASS26
#define FABLE_RETAIL_CCOMPOSITEBLENDDESC_COPY_NOINLINE
#define FABLE_RETAIL_CTCHEROMORPH_TEXTURELAYERS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCHeroMorph.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/C3DVector.h"
#include <math.h>
extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C

void CTCHeroMorph::AddParticles(EHeroMorphType type, float strength)
{
    CDefPointer<const CHeroMorphDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    std::vector<CParticleMorphs::CEntry> entries;
    if (def->ParticleMorphs.GetAllMorphsOfType(type, entries)) {
        for (std::vector<CParticleMorphs::CEntry>::iterator entry = entries.begin(); entry != entries.end(); ++entry) {
            if (entry->StartAtMorphStrength - DELTA_NOTIONAL_ZERO <= strength && DELTA_NOTIONAL_ZERO + entry->EndAtMorphStrength >= strength) {
                CThing* particle;
                if (entry->Blending && entry->SecondParticleIndex > 0) {
                    float t = 1.0f;
                    if (fabs(entry->EndAtMorphStrength - entry->StartAtMorphStrength) > DELTA_NOTIONAL_ZERO)
                        t = (strength - entry->StartAtMorphStrength) / (entry->EndAtMorphStrength - entry->StartAtMorphStrength);
                    particle = CTCDParticleEmitter::Create(entry->ParticleIndex, entry->SecondParticleIndex, t, ParentThing->GetPos(), false);
                } else {
                    particle = CTCDParticleEmitter::Create(entry->ParticleIndex, ParentThing->GetPos(), false);
                }
                if (particle && !particle->IsDead()) {
                    CTCDParticleEmitter* emitter = 0;
                    particle->GetTCDriver(&emitter);
                    if (entry->Location == MESH_LOCATION_POS) {
                        CCharString helper("");
                        emitter->AttachToThing(*ParentThing, 8, helper, 0, 0.0f);
                    } else if (entry->Location == MESH_LOCATION_DUMMY) {
                        const CCharString& helper = entry->LocationName;
                        emitter->AttachToThing(*ParentThing, 0xa, helper, entry->LocationIndex, 0.0f);
                    } else if (entry->Location == MESH_LOCATION_HELPER) {
                        const CCharString& helper = entry->LocationName;
                        emitter->AttachToThing(*ParentThing, 0xc, helper, entry->LocationIndex, 0.0f);
                    }
                    ParticleEmitters.push_back(CIntelligentPointer<CThing>(particle));
                }
            }
        }
    }
}
