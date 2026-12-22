// CTCHeroMorph::AddParticles(EHeroMorphType type, float value) -- for every particle morph of the type whose [Min, Max] range (with epsilon) covers the value, creates the emitter (interpolated between two particle types when asked), attaches it to the hero by attach mode and records it
// Leaf: ?AddParticles@CTCHeroMorph@@AAEXW4EHeroMorphType@@M@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071C7C0, 548 bytes, `ret 8`.
// Callees: CDefClassBase::GetSubDef<CHeroMorphDef> @ 0x0071F930 (folded label), CParticleMorphs::GetAllMorphsOfType @ 0x0081B160,
//          CThing::GetPos @ 0x004C73D0, CTCDParticleEmitter::Create(long, long, float, const C3DVector&, bool) @ 0x006E11F0 /
//          Create(long, const C3DVector&, bool) @ 0x006E0880, CTCDParticleEmitter::AttachToThing @ 0x006E0BE0,
//          CCharString(const char*, long) @ 0x0099EBF0, CDefString::operator CCharString @ 0x00415DD0, ~CCharString @ 0x0099EAE0,
//          CBaseIntelligentPointer ctor/SetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01C10, the emitter list push_back
//          @ 0x004BA4E0, free @ 0x00BFEA14. Epsilon 1e-4f @ 0x0129BA3C; CIntelligentPointer vtable 0x01238C6C.
// Layout: retail CTCHeroMorph ParticleEmitters +0x14; CHeroMorphDef ParticleMorphs +0x48; the 0x24-byte morph entries are
//         pair<EHeroMorphType, CParticleMorphs::CEntry> (Interpolate +4, AttachMode +8, HelperName +0xC, HelperIndex +0x10,
//         particle types +0x14/+0x18, Min/Max +0x1C/+0x20); CThing caches its particle-emitter TC at +0x5C.
// Shape: the GetSubDef stand-in (same TU, auto_inline off) lets VC keep the def in ebx as retail's link-time codegen did;
//        the helper-name conversion binds to a const reference (a named copy adds a copy-ctor call and a frame word); the
//        local vector frees its storage directly (free(), CRT thunk 0x00BFEA14).
// B_SH_MORPHS (2026-12-22): the row-local models the notes above mention are replaced by the shared headers; the callees have their own names.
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
