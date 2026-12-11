// Leaf: ?Dispatch@CActionEventTriggerParticle@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z
// Ego_r 00812650, FableWin 028364A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCCARRYING_REMOVETHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_ASSERT_DEAD_ARM

#define FABLE_RETAIL_ACTION_EVENT_PARTICLE_PASS32
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_TINT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_HELPERNAMES
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "fable_assert.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCCarrying.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCreatureActionEvents.h"
#include "engine/ThingAlive.h"

#include "engine/CCreatureActionBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCWeapon.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase_GetSubDef.h"

void NCreatureAction::CActionEventTriggerParticle::Dispatch(CCreatureActionBase& action)
{
    CThingCreatureBase& thing = GetThing();
    CThing* pattach_to_thing = &thing;
    if (Weapon) {
        const CTCCarrying* ptc_carrying;
        if (thing.PeekTC(&ptc_carrying)) {
            CThing* pcarried_thing = ptc_carrying->GetThingInPrimarySlot();
            const CTCWeapon* ptc_weapon;
            if (IS_THING_ALIVE(pcarried_thing) && pcarried_thing->PeekTC(&ptc_weapon))
                pattach_to_thing = pcarried_thing;
        }
    }
    CDefPointer<const CSpecialEffectsDef> peffects;
    long effect;
    if (!pattach_to_thing->PeekBaseDef().GetSubDef(&peffects) || !peffects->GetEffectFromString(EffectName, effect))
        return;
    if (effect <= 0)
        return;
    if ((AttachmentFlags & CTCDParticleEmitter::AF_ATTACH_HELPER)
        && !pattach_to_thing->GetTCGraphicAppearance()->HasHelperPoint(AttachmentObject)) {
        // The editor reports the missing attachment helper here.
    } else if ((AttachmentFlags & CTCDParticleEmitter::AF_ATTACH_DUMMY)
        && !pattach_to_thing->GetTCGraphicAppearance()->HasDummyObject(AttachmentObject)) {
        // The editor reports the missing dummy object here.
    }
    CThing* pemitter_thing = CTCDParticleEmitter::Create(effect, pattach_to_thing->GetPos(), false);
    if (pemitter_thing) {
        action.AddDependentThing(*pemitter_thing);
        CTCDParticleEmitter* tcd_particle_emitter = 0;
        pemitter_thing->GetTCDriver(&tcd_particle_emitter);
        if (DropRatherThanAttach) {
            if (AttachmentFlags & CTCDParticleEmitter::AF_ATTACH_HELPER) {
                C3DVector pos;
                if (pattach_to_thing->GetTCGraphicAppearance()->GetHelperPoint(AttachmentObject, 0, 0, pos, 1.0f))
                    tcd_particle_emitter->SetEmitterPosition(pos);
            } else if (AttachmentFlags & CTCDParticleEmitter::AF_ATTACH_DUMMY) {
                C3DVector pos;
                CRightHandedSet rhset;
                if (pattach_to_thing->GetTCGraphicAppearance()->GetDummyObject(AttachmentObject, 0, 0, pos, rhset, 1.0f)) {
                    tcd_particle_emitter->SetEmitterPosition(pos);
                    tcd_particle_emitter->SetEmitterOrientation(rhset);
                }
            } else {
                CTCPhysicsBase* ptc_phys = pattach_to_thing->GetPhysicsTC();
                C3DVector pos(ptc_phys->GetPosition());
                tcd_particle_emitter->SetEmitterPosition(pos);
                CRightHandedSet rhset(ptc_phys->GetRHSet());
                tcd_particle_emitter->SetEmitterOrientation(rhset);
            }
        } else {
            AttachmentFlags |= CTCDParticleEmitter::AF_USE_THING_ORIENTATION;
            tcd_particle_emitter->AttachToThing(*pattach_to_thing, AttachmentFlags, AttachmentObject, 0, 0.0f);
        }
    }
}
