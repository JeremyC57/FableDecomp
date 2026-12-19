// 007a56b0 CTCForcePushPower::FrameUpdate
// Leaf: ?FrameUpdate@CTCForcePushPower@@UAEXXZ
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORCEINLINE_PASS25
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_SQUARE_PAREN
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_GROUPED_SUM
#define FABLE_RETAIL_C3DVECTOR_SQUAREDMAGNITUDE_XYZ
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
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
#define FABLE_RETAIL_CSPECIALEFFECTSDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTCTARGETED_PASS22_TARGETABLE
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_COMBAT_SETSTRUCK_PASS29
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKER_UPDATE
#define FABLE_RETAIL_CMATERIALDEF_GETRANDOMWINDBLOWINGDUSTEFFECT
#define FABLE_RETAIL_CTCWILLRESPONSE_FORCEPUSHABLE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CSPECIALABILITIESFORCEPUSHDEF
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
#include "engine/CThingFilter_In3DRange.h"
#include "engine/CThingFilter_CanBeHitByEpicSpell.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CWorldMap.h"
#include "engine/CEngineThemeDef.h"
#include "engine/CMaterialDef.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCWillResponse.h"
#include "engine/CTCTargeted.h"
#include "engine/CTCEnemy.h"
#include "engine/ThingAlive.h"
#include "engine/CTCForcePushed.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CHitParameters.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/EHeroAbility.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CSpecialAbilitiesForcePushDef.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CGameDefinitionManager.h"
#include "stlport/fable_containers.h"

class CSpecialAbilitiesForcePushDataDef : public CSubDefClassBase {                    // RTTI .?AVCSpecialAbilitiesForcePushDataDef@@ : CSubDefClassBase
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CSpecialAbilitiesForcePushDataDef", -1); }   // ?StatGetTypeName@CSpecialAbilitiesForcePushDataDef@@SI?AVCCharString@@XZ (inline)
    virtual void Transfer(CPersistContext&);                      // ?Transfer@CSpecialAbilitiesForcePushDataDef@@UAEXAAVCPersistContext@@@Z
    virtual void Copy(const CDefClassBase*);                      // ?Copy@CSpecialAbilitiesForcePushDataDef@@UAEXPBVCDefClassBase@@@Z
    virtual unsigned long GetSizeofClass();                       // ?GetSizeofClass@CSpecialAbilitiesForcePushDataDef@@UAEKXZ
    float Damage;                                                 // +0x28
};
FABLE_STATIC_ASSERT(offsetof(CSpecialAbilitiesForcePushDataDef, Damage) == 0x28);

class CTCForcePushPower : public CTCBase { public:
    virtual void FrameUpdate();
    CDefPointer<const CSpecialAbilitiesForcePushDef> PDef;      // +0x0C
    long SpellLevel;                                            // +0x10
    CIntelligentPointer<CThing> PItemRemoved;                   // +0x14
    bool Casted;                                                // +0x1C
    long CurTimeDelayBetweenCastsFrames;                        // +0x20
    bool IgnoreFriendlies;                                      // +0x24
private:
    void PlayCastSound();                                       // 0x007A5580
};


void CTCForcePushPower::FrameUpdate()
{
    CThingCreatureBase* parent = GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
    if (Casted) {
        --CurTimeDelayBetweenCastsFrames;
        if (CurTimeDelayBetweenCastsFrames == 0)
            parent->RemoveTC(TCI_FORCE_PUSH_POWER);
        return;
    }
    Casted = true;

    CDefPointer<const CSpecialEffectsDef> pspecial_effects;
    long effect = 0;
    CCharString effect_name("LEVEL_1");
    CCharString particle_name("LEVEL_1_PARTICLE");
    long dust_effect = 0;
    long strength;
    CTCVolumeContainmentTracker* ptc_volume;
    if (parent->GetTC(&ptc_volume) && !ptc_volume->GetPThingInside()) {
        long theme = GetWorldMap().GetStrongestEngineThemeAt(parent->GetPos(), strength);
        CDefPointer<const CEngineThemeDef> ptheme;
        const CGameDefinitionManager& def_manager = parent->PeekDefinitionManager();
        if (def_manager.GetDef(theme, &ptheme) && ptheme->MaterialDef) {
            CDefPointer<const CMaterialDef> pmaterial;
            def_manager.GetDef(ptheme->MaterialDef, &pmaterial);
            dust_effect = pmaterial->GetRandomWindBlowingDustEffect();
        }
    }

    switch (SpellLevel) {
    case 1:
        effect_name = "LEVEL_2";
        particle_name = "LEVEL_2_PARTICLE";
        break;
    case 2:
        effect_name = "LEVEL_3";
        particle_name = "LEVEL_3_PARTICLE";
        break;
    case 3:
        effect_name = "LEVEL_4";
        particle_name = "LEVEL_4_PARTICLE";
        break;
    }

    PDef->GetSubDef(&pspecial_effects);
    if (pspecial_effects.Get()) {
        if (pspecial_effects->GetEffectFromString(effect_name, effect))
            CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
        if (pspecial_effects->GetEffectFromString(particle_name, effect))
            CTCSpecialAbilities::CreateParticleEffect(effect, parent->GetPos());
        if (parent->GetThingStandingOn())
            pspecial_effects->GetEffectFromString("GENERIC_DUST_EFFECT", dust_effect);
        if (dust_effect)
            CTCSpecialAbilities::CreateParticleEffect(dust_effect, parent->GetPos());
    }

    PlayCastSound();
    parent->MakeNoise("SIMPLE_NOISE");

    float radius = PDef->RadiusOfEffect[SpellLevel];
    C3DVector pos(parent->GetPos());
    C2DBoxI area(pos.ToC2DCoordI(), (long)radius);
    std::list<CThingPhysical*> things;
    PeekThingSearchTools().GetAllThingsInRoughArea<CThingPhysical>(area,
        GFFilter_Bind2(CThingFilter_In3DRange(pos, radius), CThingFilter_CanBeHitByEpicSpell()), things);

    for (std::list<CThingPhysical*>::iterator it = things.begin(); it != things.end(); ++it) {
        CThingPhysical* thing = *it;
        if (thing == parent)
            continue;
        if (!CTCWillResponse::IsThingForcePushable(thing))
            continue;
        const CTCTargeted* ptc_targeted;
        if (thing->PeekTC(&ptc_targeted) && !ptc_targeted->IsTargetable())
            continue;
        if (!IS_THING_ALIVE(thing))
            continue;
        if (IgnoreFriendlies && !CTCEnemy::AreThingsEnemies(*parent, *thing))
            continue;

        C3DVector direction(thing->GetPos() - parent->GetPos());
        direction.Normalise();

        CTCEntityEvents* ptc_entity_events;
        if (thing->GetTC(&ptc_entity_events)) {
            CHitParameters hit;
            hit.SetThingHitting(*parent);
            ptc_entity_events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit, HERO_ABILITY_FORCE_PUSH));
        }

        float distance = (thing->GetPos() - parent->GetPos()).GetMagnitude();
        const CTCCreatureModeManager* ptc_mode_manager;
        bool mode_active = thing->PeekTC(&ptc_mode_manager) && ptc_mode_manager->IsModeActive(0xd);

        if ((thing->GetTypeFlags() & 8) && !mode_active) {
            CTCForcePushed* ptc_force_pushed;
            if (!thing->GetTC(&ptc_force_pushed)) {
                CCharString class_name("CTCForcePushed");
                ptc_force_pushed = (CTCForcePushed*)thing->AddTC(class_name, true, 0);
            }
            ptc_force_pushed->SetUpForcePush(direction * PDef->PushSpeed, (radius - distance) + PDef->ExtraPush, *parent);
        } else if (thing->IsDamageable()) {
            CHitParameters hit_params(0, parent, 0, C3DVector(thing->GetPos()), direction, true, false, false, false);
            float scale = 1.0f - distance / radius;
            if (!mode_active)
                hit_params.SetGuaranteeHitResponse(true);
            float damage = PDef->ObjectDamage[SpellLevel];
            CDefPointer<const CSpecialAbilitiesForcePushDataDef> pdata;
            if (GetParentThing().GetPBaseDef()->GetSubDef(&pdata))
                damage = pdata->Damage;
            hit_params.AddDamageWithAttribute((EDamageAttribute)8, damage * scale);
            GFDebugPDynamicCast(thing, (CThingGameObject*)0)->OnHit(hit_params);
        }
    }
}
