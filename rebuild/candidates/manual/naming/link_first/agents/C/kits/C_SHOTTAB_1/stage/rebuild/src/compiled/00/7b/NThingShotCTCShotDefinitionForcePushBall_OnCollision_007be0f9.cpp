// NThingShot::CTCShotDefinitionForcePushBall::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing) -- pushes a creature
//   away from the shooter, tells it of the hit and the attacker, sends the attack message; then the shot ends; without a shooter the base's version
// Leaf: ?OnCollision@CTCShotDefinitionForcePushBall@NThingShot@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z
// Retail: Fable.exe 0x007BE0F9, 743 bytes. Slot 28 of the class table 0x01240FAC (CTCShotDefinitionForcePushBall).
// Name: Ego_r.pdb and FableWin.pdb.
// Calls: CBaseIntelligentPointer::GetPItem 0x00A01B50, CTCDParticleEmitter::Create 0x006E0880, CThing::GetPos 0x004C73D0, CCharString::CCharString 0x0099EBF0,
//   CThing::AddTC 0x004C9D60, CCharString::~CCharString 0x0099EAE0, CHitParameters::CHitParameters 0x007A3BC0, CHitParameters::SetThingHitting 0x008685F0,
//   NEntityEvents::CEventHitBySpecialAbility::CEventHitBySpecialAbility 0x00811830, CTCEntityEvents::AddEvent 0x008113C0, CHitParameters::~CHitParameters
//   0x00789358, CTCForcePushed::SetUpForcePush 0x007986A0, CThingCreatureBase::SetAttackedByCreature 0x006624F0, CGameDefinitionManager::Get 0x0044C6B0,
//   CTCBase::GetWorld 0x00686A70, CMessageEventManager::AddMessage 0x00687730, CTCPerceiveThing::GetPerceivedThing 0x007446A0,
//   CTCPerceiveThing::SetAsIndirectlyAwareOfPerceivedThing 0x007449E0, IS_THING_ALIVE 0x0040DCE0, CTCSpecialAbilities::FadeOrKillEffect 0x0072AC40, CThing::Kill
//   0x004C9B80, NThingShot::CTCShotDefinitionBase::OnCollision 0x007BF510.
// Size mode with a frame pointer (`#pragma optimize("y", off)` and `("s", on)`), as the entry at an odd address and `leave` show.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETATTACKEDBYCREATURE
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CHITPARAMETERS_CTOR
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ADDFROMDEF
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_ALERTNEARBY_PASS24
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSPECIALABILITIES_TURNCOAT
#define FABLE_RETAIL_C3DVECTOR_NORMALISE
#define FABLE_RETAIL_CCLASS
#include "fable_string.h"
class CRGBColour;
#include "engine/CThingCreatureBase.h"
#include "engine/CTCForcePushed.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitBy.h"
#include "engine/CHitParameters.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMessageEventDef.h"
#include "engine/CMessageEventManager.h"
#include "engine/CWorld.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/NThingShot_CTCShotDefinitionForcePushBall.h"
template <class T> bool __fastcall IS_THING_ALIVE(const T& thing);   // 0x0040DCE0 (CThing*)

#pragma optimize("y", off)
#pragma optimize("s", on)
void NThingShot::CTCShotDefinitionForcePushBall::OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing)
{
    CThing* shooter = GetPShooter();
    if (shooter) {
        if (thing) {
            if (GetShotDef().PrimaryEffect)
                CTCDParticleEmitter::Create(GetShotDef().PrimaryEffect, position, false);
            if (thing->GetTypeFlags() & 8) {
                C3DVector shooter_pos = shooter->GetPos();
                C3DVector away = shooter_pos - thing->GetPos();
                away.Normalise();
                if (!thing->HasTC(TCI_FORCE_PUSHED)) {
                    CTCForcePushed* pushed;
                    {
                        CCharString name("CTCForcePushed");
                        pushed = static_cast<CTCForcePushed*>(thing->AddTC(name, false, 0));
                    }
                    CTCEntityEvents* events;
                    if (thing->GetTC(TCI_ENTITY_EVENTS, &events)) {
                        CHitParameters hit;
                        hit.SetThingHitting(*shooter);
                        events->AddEvent(new NEntityEvents::CEventHitBySpecialAbility(hit, HERO_ABILITY_FORCE_PUSH));
                    }
                    pushed->SetUpForcePush(-away, DistanceToPush, *shooter);
                }
                static_cast<CThingCreatureBase*>(thing)->SetAttackedByCreature(static_cast<CThingCreatureBase*>(shooter));
                CDefPointer<const CMessageEventDef> def;
                bool found;
                {
                    CCharString name("STANDARD_MESSAGE_EVENT_ATTACK");
                    found = CGameDefinitionManager::Get().GetDef(name, &def);
                }
                if (found) {
                    CMessageEventManager& manager = GetWorld().GetMessageEventManager();
                    manager.AddMessage(*def, thing->GetPos(), shooter, thing, 1);
                }
                CTCPerceiveThing* perceive;
                if (thing->GetTC(TCI_PERCEIVE_THING, &perceive)) {
                    if (perceive->GetPerceivedThing() == shooter)
                        perceive->SetAsIndirectlyAwareOfPerceivedThing();
                }
            }
        }
        if (IS_THING_ALIVE(PEffect.Get()))
            CTCSpecialAbilities::FadeOrKillEffect(PEffect.Get());
        ParentThing->Kill(true);
    } else
        CTCShotDefinitionBase::OnCollision(type, position, normal, thing);
}
#pragma optimize("", on)
