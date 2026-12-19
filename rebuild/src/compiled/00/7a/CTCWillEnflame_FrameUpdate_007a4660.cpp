// CTCWillEnflame::FrameUpdate() -- one frame of the enflame (fire ring) spell once released: play the cast sound, spawn the ENFLAME_RING_RELEASE_LEVEL_n effect and the level's rumble at the caster, then burn the creatures in the spell radius: each willable one that is an enemy of the caster (or, when Z-targetting a live target, the target itself and every creature that is not hostile to the target) takes fire damage (attribute 3, Damage[SpellLevel]) with a hit event, a CTCBurntEffect (reset, or added) and the EXPLODING effect; each willable object in 2D range takes the same hit; finally the ability mutex is unlocked and the component removes itself
// Inline-budget: the FableWin donor's text of the two vector inlines, through existing C3DVector.h opt-ins: Normalise as GFFastOneOverSqrt(GFSqr(X)+GFSqr(Y)+GFSqr(Z)) (FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER; FableWin 0x01ACDFD0 with GFSqr 0x01ACE080) and GFFastOneOverSqrt as the TFloatIntUnion seed / n / r body (FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION + FABLE_RETAIL_MESH_DUMMY_INVERSE_STEP_PASS26; FableWin 0x01ACE0A0). Both expand once per loop (the object loop's reciprocal root is 0x007A4C82..0x007A4CE2, between the willable test and the setter). With the default bodies VC7.1 schedules the object loop's OnHit argument `lea ecx,[esp+7Ch]` after the CreateParticleEffectOnHit store and the vtable load; with these it goes first, as retail 0x007A4D4D. FITTED: a no-code spelling that moves VC7.1's scheduling (the NEWTON_* opt-in mechanism), same instructions otherwise (MCHd, HOLD_007a4660 h6/k6 A4-A8).
// Leaf: ?FrameUpdate@CTCWillEnflame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A4660, 2284 bytes, thiscall, plain `ret`; no EH frame; two SpellLevel jump tables inside the row.
// Identity: Ego_r.pdb 0x007A97D0 / FableWin.pdb 0x026BC6E0 ?FrameUpdate@CTCWillEnflame@@UAEXXZ (module tc_will_enflame.obj, source lines
//   86..299), the CTCBase::FrameUpdate override. Statement order, scopes and local names from FableWin.pdb (S_BLOCK32 / S_BPREL32) and the
//   FableWin /Od donor: function block {damage, objects, effect, targetpos, creatures, search_radius, parent_creature, ptc_spec_abils,
//   pspecial_effects, search_area}; creature loop {it, endit} > {something, direction, point_of_hit, hit_param} > {ptc_entity_events,
//   ptc_burnt_effect}; object loop {it, endit} > {something, direction, point_of_hit, hit_param, pobjectsomething} > {ptc_entity_events}.
//   `class_name` (the AddTC string) is descriptive.
// Callees (retail, all landed rows): CTCWillEnflame::PlaySoundW 0x007A4520; CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580;
//   CSpecialEffectsDef::GetEffectFromString 0x00669D30; CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0; CTCSpecialAbilities::
//   CreateParticleEffect 0x0072AB70; CThing::GetPos 0x004C73D0; CTCDRumble::Create 0x007F1B70; __ftol2 0x00BFEA70; malloc 0x00BFEA0E /
//   free 0x00BFEA14 (list nodes); CTCBase::PeekThingSearchTools 0x00686D90; CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase>
//   0x00792E50 / <CThingObject> 0x007A5190; CTCWillResponse::IsThingNotBloodyWillableAtAll 0x007E45D0; CBaseIntelligentPointer::GetPItem
//   0x00A01B50; CTCEnemy::AreThingsEnemies 0x0076D2F0; CHitParameters ctor 0x00789238 / dtor 0x00789358; CHitParameters::
//   AddDamageWithAttribute 0x00868CA0; CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (the expanded GetTC); operator new
//   0x00BFEA1A; NEntityEvents::CEventHitBySpecialAbility 0x00811830; CTCEntityEvents::AddEvent 0x008113C0; CTCBurntEffect::Reset 0x007CDD10;
//   CThing::AddTC 0x004C9D60; CThing::RemoveTC 0x004C9840. OnHit is CThingGameObject vtable +0x104 (retail; +0x110 in both PDB builds).
// Layout: Ego_r.pdb CTCWillEnflame, 0x2C bytes, #pragma pack(1) (PTarget at +0x21); no shared header, local class as the landed siblings.
// Retail bug: none found.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTHINGPHYSICAL_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CHITPARAMETERS_DAMAGEMAP
#define FABLE_RETAIL_CHITPARAMETERS_AUGMENTATIONS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_CHITPARAMETERS
#define FABLE_RETAIL_CHITPARAMETERS_HIT_CTOR
#define FABLE_RETAIL_FLASH_HIT_CTOR_OWNER_PASS30
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CHITPARAMETERS_EPICSPELL_SETTERS
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CTCWILLRESPONSE_THINGQUERIES
#define FABLE_RETAIL_CTC_BURNT_EFFECT_FLASH_PASS30
#define FABLE_RETAIL_CTCBURNTEFFECT_RESET
#define FABLE_RETAIL_RUMBLE_CREATE_PASS31
#define FABLE_RETAIL_CTCSPECIALABILITIES_TURNCOAT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_MESH_DUMMY_INVERSE_STEP_PASS26
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#include "engine/Win32Types.h"
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/C2DBoxI.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/C2DExtentsI.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_OverlappingCircle.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingObject.h"
#include "engine/CThingFilter_CanBeHitByEpicSpell.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CTCWillResponse.h"
#include "engine/CTCEnemy.h"
#include "engine/ThingAlive.h"
#include "engine/CHitParameters.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/EHeroAbility.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CSpecialAbilitiesEnflameDef.h"
#include "engine/CTCBurntEffect.h"
#include "engine/CTCDRumble.h"
#include "stlport/fable_containers.h"

#pragma pack(push, 1)
class CTCWillEnflame : public CTCBase { public:                    // Ego_r.pdb layout, 0x2C (PTarget packed at +0x21)
    virtual void FrameUpdate();
    bool EnflameActionInitialised;                                  // +0x0C
    bool Released;                                                  // +0x0D
    char _pad0e[2];
    CDefPointer<const CSpecialAbilitiesEnflameDef> PDef;            // +0x10
    long SpellLevel;                                                // +0x14
    CIntelligentPointer<CThing> PItemRemoved;                       // +0x18
    bool IsZTargetting;                                             // +0x20
    CIntelligentPointer<CThing> PTarget;                            // +0x21
    char _pad29[3];
    void PlaySoundW();                                              // 0x007A4520 (public: ?PlaySoundW@CTCWillEnflame@@QAEXXZ)
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(offsetof(CTCWillEnflame, PDef) == 0x10 && offsetof(CTCWillEnflame, PTarget) == 0x21 && sizeof(CTCWillEnflame) == 0x2c);

void CTCWillEnflame::FrameUpdate()
{
    if (!Released) return;
    PlaySoundW();
    CThingCreatureBase* parent_creature = GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
    CDefPointer<const CSpecialEffectsDef> pspecial_effects;
    long effect = 0;
    PDef->GetSubDef(&pspecial_effects);
    switch (SpellLevel) {
    case 0:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_1", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent_creature->GetPos());
        break;
    case 1:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_2", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent_creature->GetPos());
        break;
    case 2:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_3", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent_creature->GetPos());
        break;
    case 3:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_4", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent_creature->GetPos());
        break;
    }
    switch (SpellLevel) {
    case 0: CTCDRumble::Create(parent_creature->GetPos(), QUAKE_STRENGTH_MEDIUM, QUAKE_LENGTH_SHORT, false); break;
    case 1: CTCDRumble::Create(parent_creature->GetPos(), QUAKE_STRENGTH_STRONG, QUAKE_LENGTH_SHORT, false); break;
    case 2: CTCDRumble::Create(parent_creature->GetPos(), QUAKE_STRENGTH_STRONG, QUAKE_LENGTH_MEDIUM, false); break;
    case 3: CTCDRumble::Create(parent_creature->GetPos(), QUAKE_STRENGTH_MADNESS, QUAKE_LENGTH_MEDIUM, false); break;
    }
    float damage = PDef->Damage[SpellLevel];
    float search_radius = PDef->RadiusOfEffect[SpellLevel];
    C3DVector targetpos(parent_creature->GetPos());
    C2DBoxI search_area(targetpos.ToC2DCoordI(), (long)search_radius);
    std::list<CThingCreatureBase*> creatures;
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(search_area,
        GFFilter_Bind2(CThingFilter_OverlappingCircle(targetpos, search_radius), CThingFilter_CanBeHitByEpicSpell()), creatures);
    for (std::list<CThingCreatureBase*>::iterator it = creatures.begin(), endit = creatures.end(); it != endit; ++it) {
        CThingCreatureBase* something = *it;
        if (something == parent_creature) continue;
        if (CTCWillResponse::IsThingNotBloodyWillableAtAll(something)) continue;
        C3DVector direction(something->GetPos() - parent_creature->GetPos());
        direction.Normalise();
        C3DVector point_of_hit = something->GetPos() - direction;
        CHitParameters hit_param(0, parent_creature, 0, point_of_hit, direction, true, false, false, false);
        hit_param.AddDamageWithAttribute((EDamageAttribute)3, damage);
        if (IS_THING_ALIVE(PTarget)) {
            if (IsZTargetting) {
                if (PTarget.Get() != something && CTCEnemy::AreThingsEnemies(*PTarget, *something)) continue;
            } else {
                if (!CTCEnemy::AreThingsEnemies(*parent_creature, *something)) continue;
            }
        } else {
            if (!CTCEnemy::AreThingsEnemies(*parent_creature, *something)) continue;
        }
        hit_param.SetCreateParticleEffectOnHit(false);
        something->OnHit(hit_param);
        if (IS_THING_ALIVE(something)) {
            CTCEntityEvents* ptc_entity_events;
            if (something->GetTC(&ptc_entity_events))
                ptc_entity_events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit_param, HERO_ABILITY_ENFLAME_SPELL));
            CTCBurntEffect* ptc_burnt_effect;
            if (something->GetTC(&ptc_burnt_effect)) ptc_burnt_effect->Reset();
            else { CCharString class_name("CTCBurntEffect"); something->AddTC(class_name, true, 0); }
            if (pspecial_effects.Get() && pspecial_effects->GetEffectFromString("EXPLODING", effect))
                CTCSpecialAbilities::CreateParticleEffect(effect, something->GetPos());
        }
    }
    std::list<CThingObject*> objects;
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingObject>(search_area,
        GFFilter_Bind2(CThingFilter_In2DRange(targetpos, search_radius), CThingFilter_CanBeHitByEpicSpell()), objects);
    for (std::list<CThingObject*>::iterator it = objects.begin(), endit = objects.end(); it != endit; ++it) {
        CThingObject* something = *it;
        if (CTCWillResponse::IsThingNotBloodyWillableAtAll(something)) continue;
        C3DVector direction(something->GetPos() - parent_creature->GetPos());
        direction.Normalise();
        C3DVector point_of_hit = something->GetPos() - direction;
        CHitParameters hit_param(0, parent_creature, 0, point_of_hit, direction, true, false, false, false);
        hit_param.AddDamageWithAttribute((EDamageAttribute)3, damage);
        CThingGameObject* pobjectsomething = something;
        hit_param.SetCreateParticleEffectOnHit(false);
        pobjectsomething->OnHit(hit_param);
        if (IS_THING_ALIVE(something)) {
            CTCEntityEvents* ptc_entity_events;
            if (something->GetTC(&ptc_entity_events))
                ptc_entity_events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit_param, HERO_ABILITY_ENFLAME_SPELL));
            if (pspecial_effects.Get() && pspecial_effects->GetEffectFromString("EXPLODING", effect))
                CTCSpecialAbilities::CreateParticleEffect(effect, something->GetPos());
        }
    }
    CTCSpecialAbilities* ptc_spec_abils;
    if (parent_creature->GetTC(&ptc_spec_abils)) ptc_spec_abils->UnLockAbilitiyMutex();
    parent_creature->RemoveTC(TCI_WILL_ENFLAME);
}
