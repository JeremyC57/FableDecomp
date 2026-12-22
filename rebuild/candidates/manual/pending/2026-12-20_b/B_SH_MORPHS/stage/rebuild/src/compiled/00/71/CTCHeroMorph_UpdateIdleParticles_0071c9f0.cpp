// CTCHeroMorph::UpdateIdleParticles() -- prunes dead idle emitters; when the hero has stood still long enough spawns the idle particle morphs, otherwise kills them
// Leaf: ?UpdateIdleParticles@CTCHeroMorph@@AAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the shared const float 1e-4f at 0x0129BA3C is ?DELTA_NOTIONAL_ZERO@@3MB (raw Ego_r public + typed data record; was EPSILON).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071C9F0, 832 bytes, `ret`.
// Callees: CPlayerManager/GetMainPlayer folded getters @ 0x00686D50/0x00449960, CPlayer::PeekPControlledCreature @ 0x00487DD0,
//          GFGetCurrentFrame, CDefClassBase::GetSubDef<CHeroMorphDef> @ 0x0071F930 (folded label), CParticleMorphs::GetAllMorphsOfType
//          @ 0x0081B160, GetMorphStrength @ 0x0071BA60, IS_THING_ALIVE @ 0x0040DCE0, CThing::GetTCDriver @ 0x004ACB50,
//          CTCDParticleEmitter::Create / AttachToThing, CIntelligentPointer(T*) @ 0x004A96F0, KillIdleParticles @ 0x0071C1F0,
//          free @ 0x00BFEA14. Idle delay global 0x013BAD24; epsilon 1e-4f @ 0x0129BA3C.
// Layout: CTCHeroMorph IdleParticleEmitters +0x18 (STLport list of CIntelligentPointer<CThing>, Ego_r), FrameHeroBecameIdle +0x38,
//         IdleParticlesAdded +0x3C; CHeroMorphDef IdleParticleMorphs +0x58; CMovement velocity +0x10C.
// Shape: same GetSubDef stand-in and helper-name reference binding as AddParticles (0x0071C7C0); the emitter is held as a const
//        CThing* and IS_THING_ALIVE takes an explicit (CThing*) cast so the temporary is stored before the call; the list item
//        is a named local pushed by reference.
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
#define FABLE_RETAIL_CTHING_REGIONLOAD_TCS
#define FABLE_RETAIL_CTHINGCREATUREBASE_PEEKMOVEMENTVECTOR
#define FABLE_RETAIL_CTCBASE_PEEKPLAYERMANAGER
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
#include "engine/CWorld.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/ThingAlive.h"
#include <math.h>
extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C
extern long g_HeroIdleParticleDelay;          // 0x013BAD24
typedef std::list<CIntelligentPointer<CThing> > TEmitters;
void CTCHeroMorph::UpdateIdleParticles()
{
    for (TEmitters::iterator it = IdleParticleEmitters.begin(); it != IdleParticleEmitters.end(); ) {
        if (!it->Get())
            it = IdleParticleEmitters.erase(it);
        else
            ++it;
    }
    long mode = PeekPlayerManager().GetMainPlayer().GetCurrentMode();
    const CThingPlayerCreature* creature = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (mode == 1 && !(creature->PeekMovementVector().X * creature->PeekMovementVector().X + creature->PeekMovementVector().Y * creature->PeekMovementVector().Y
                       + creature->PeekMovementVector().Z * creature->PeekMovementVector().Z > DELTA_NOTIONAL_ZERO * DELTA_NOTIONAL_ZERO)) {
        if (!FrameHeroBecameIdle) {
            FrameHeroBecameIdle = CWorld::GetFrame();
            IdleParticlesAdded = false;
            return;
        }
        if (CWorld::GetFrame() - FrameHeroBecameIdle >= g_HeroIdleParticleDelay && !IdleParticlesAdded) {
            CDefPointer<const CHeroMorphDef> def;
            ParentThing->PeekBaseDef().GetSubDef(&def);
            std::vector<CParticleMorphs::CEntry> entries;
            if (def->IdleParticleMorphs.GetAllMorphsOfType(HERO_MORPH_GOOD, entries)) {
                float strength = GetMorphStrength(HERO_MORPH_GOOD);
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
                        if (IS_THING_ALIVE<CThing*>(particle)) {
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
                            CIntelligentPointer<CThing> item(particle);
                            IdleParticleEmitters.push_back(item);
                        }
                    }
                }
            }
            IdleParticlesAdded = true;
        }
    } else if (IdleParticlesAdded) {
        FrameHeroBecameIdle = 0;
        IdleParticlesAdded = false;
        KillIdleParticles();
    }
}
