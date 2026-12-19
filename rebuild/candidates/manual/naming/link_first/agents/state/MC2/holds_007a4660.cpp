// 007a4660 CTCWillEnflame::FrameUpdate
// Leaf: ?FrameUpdate@CTCWillEnflame@@UAEXXZ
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
private:
    void PlaySoundW();                                              // 0x007A4520
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(offsetof(CTCWillEnflame, PDef) == 0x10 && offsetof(CTCWillEnflame, PTarget) == 0x21 && sizeof(CTCWillEnflame) == 0x2c);

void CTCWillEnflame::FrameUpdate()
{
    if (!Released) return;
    PlaySoundW();
    CThingCreatureBase* parent = GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
    CDefPointer<const CSpecialEffectsDef> pspecial_effects;
    long effect = 0;
    PDef->GetSubDef(&pspecial_effects);
    switch (SpellLevel) {
    case 0:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_1", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
        break;
    case 1:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_2", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
        break;
    case 2:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_3", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
        break;
    case 3:
        if (pspecial_effects->GetEffectFromString("ENFLAME_RING_RELEASE_LEVEL_4", effect)) CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
        break;
    }
    switch (SpellLevel) {
    case 0: CTCDRumble::Create(parent->GetPos(), QUAKE_STRENGTH_MEDIUM, QUAKE_LENGTH_SHORT, false); break;
    case 1: CTCDRumble::Create(parent->GetPos(), QUAKE_STRENGTH_STRONG, QUAKE_LENGTH_SHORT, false); break;
    case 2: CTCDRumble::Create(parent->GetPos(), QUAKE_STRENGTH_STRONG, QUAKE_LENGTH_MEDIUM, false); break;
    case 3: CTCDRumble::Create(parent->GetPos(), QUAKE_STRENGTH_MADNESS, QUAKE_LENGTH_MEDIUM, false); break;
    }
    float damage = PDef->Damage[SpellLevel];
    float radius = PDef->RadiusOfEffect[SpellLevel];
    C3DVector pos(parent->GetPos());
    C2DBoxI area(pos.ToC2DCoordI(), (long)radius);
    std::list<CThingCreatureBase*> creatures;
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area,
        GFFilter_Bind2(CThingFilter_OverlappingCircle(pos, radius), CThingFilter_CanBeHitByEpicSpell()), creatures);
    for (std::list<CThingCreatureBase*>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        CThingCreatureBase* creature = *it;
        if (creature == parent) continue;
        if (CTCWillResponse::IsThingNotBloodyWillableAtAll(creature)) continue;
        C3DVector direction(creature->GetPos() - parent->GetPos());
        direction.Normalise();
        CHitParameters hit_params(0, parent, 0, creature->GetPos() - direction, direction, true, false, false, false);
        hit_params.AddDamageWithAttribute((EDamageAttribute)3, damage);
        if (IS_THING_ALIVE(PTarget)) {
            if (IsZTargetting) {
                if (PTarget.Get() != creature && CTCEnemy::AreThingsEnemies(*PTarget, *creature)) continue;
            } else {
                if (!CTCEnemy::AreThingsEnemies(*parent, *creature)) continue;
            }
        } else {
            if (!CTCEnemy::AreThingsEnemies(*parent, *creature)) continue;
        }
        hit_params.SetCreateParticleEffectOnHit(false);
        creature->OnHit(hit_params);
        if (IS_THING_ALIVE(creature)) {
            CTCEntityEvents* ptc_entity_events;
            if (creature->GetTC(&ptc_entity_events))
                ptc_entity_events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit_params, HERO_ABILITY_ENFLAME_SPELL));
            CTCBurntEffect* ptc_burnt;
            if (creature->GetTC(&ptc_burnt)) ptc_burnt->Reset();
            else { CCharString class_name("CTCBurntEffect"); creature->AddTC(class_name, true, 0); }
            if (pspecial_effects.Get() && pspecial_effects->GetEffectFromString("EXPLODING", effect))
                CTCSpecialAbilities::CreateParticleEffect(effect, creature->GetPos());
        }
    }
    std::list<CThingObject*> objects;
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingObject>(area,
        GFFilter_Bind2(CThingFilter_In2DRange(pos, radius), CThingFilter_CanBeHitByEpicSpell()), objects);
    for (std::list<CThingObject*>::iterator oit = objects.begin(); oit != objects.end(); ++oit) {
        CThingObject* object = *oit;
        if (CTCWillResponse::IsThingNotBloodyWillableAtAll(object)) continue;
        C3DVector direction(object->GetPos() - parent->GetPos());
        direction.Normalise();
        CHitParameters hit_params(0, parent, 0, object->GetPos() - direction, direction, true, false, false, false);
        hit_params.AddDamageWithAttribute((EDamageAttribute)3, damage);
        hit_params.SetCreateParticleEffectOnHit(false);
        object->OnHit(hit_params);
        if (IS_THING_ALIVE(object)) {
            CTCEntityEvents* ptc_entity_events;
            if (object->GetTC(&ptc_entity_events))
                ptc_entity_events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit_params, HERO_ABILITY_ENFLAME_SPELL));
            if (pspecial_effects.Get() && pspecial_effects->GetEffectFromString("EXPLODING", effect))
                CTCSpecialAbilities::CreateParticleEffect(effect, object->GetPos());
        }
    }
    CTCSpecialAbilities* ptc_special_abilities;
    if (parent->GetTC(&ptc_special_abilities)) ptc_special_abilities->UnLockAbilitiyMutex();
    parent->RemoveTC(TCI_WILL_ENFLAME);
}
