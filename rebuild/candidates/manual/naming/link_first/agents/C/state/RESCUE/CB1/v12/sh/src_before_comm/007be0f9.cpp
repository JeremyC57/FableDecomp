// NThingShot::CTCShotDefinitionForcePushBall::OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*) -- with a live shooter: spawn the impact effect, force-push a game-object thing away from the shooter (adding the pushed TC and a hit-by-ability event if needed), mark it attacked, post the attack message, make a perceiving thing indirectly aware, then fade the shield effect and kill the ball; with no shooter fall back to the base collision
// Leaf: OnCollision
// Plan phase 3 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Also: the empty local std::bitset stand-in is the STLport bitset<274> (36 bytes) of stlport/fable_containers.h, test() declared only under FABLE_RETAIL_STLP_BITSET_TEST_DECL (retail calls 0x00410DE0); bitset pad _pad21[0x44 - 0x21] removed. Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: g_InvSqrtMantissaTable is GFastOneOverSqrtTable (?GFastOneOverSqrtTable@@3PAKA); ChatGPT pass 10 audit, raw Ego_r public.
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Grade: RELOCATION_MATCH -- the inlined fast Normalise as `*this *= FastInvSqrt(X*X + Y*Y + Z*Z)` with an inline `operator*=(const float&)` (the landed 0x007AF0F0 / 0x008C0FB0 C3DVector model) gives retail's `fld st(2); fmul st(1)` component-first scaling; was one x87 instruction pair
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BE0F9, 743 bytes, `leave ; ret 10h` (optimize("y", off) + ("s", on) TU).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, the effect creator 0x006E0880 (__fastcall), CThing::GetPos
//   0x004C73D0, std::bitset::test 0x00410DE0, CThing::AddTC 0x004C9D60 ("CTCForcePushed" 0x0123C2AC), CCharString 0x0099EBF0 /
//   ~ 0x0099EAE0, LowerBound 0x0040F020, CHitParameters 0x007A3BC0 / SetHitter 0x008685F0 / ~ 0x00789358, operator new
//   0x00BFEA1A, CEventHitBySpecialAbility 0x00811830, CTCEntityEvents::AddEvent 0x008113C0, CTCForcePushed::SetUpForcePush
//   0x007986A0, CThingCreatureBase::SetAttackedByCreature 0x006624F0, CGameDefinitionManager::Get 0x0044C6B0 (catalog
//   "GFGetPreMainMemoryUsed") / GetDef<CMessageEventDef> 0x007923C0 ("STANDARD_MESSAGE_EVENT_ATTACK" 0x0126E140), CTCBase::
//   GetWorld 0x00686A70, CMessageEventManager::AddMessage 0x00687730, CTCPerceiveThing::GetPerceivedThing 0x007446A0 (catalog
//   "_Cons_val<...>") / SetAsIndirectlyAwareOfPerceivedThing 0x007449E0, IS_THING_ALIVE 0x0040DCE0, CTCSpecialAbilities::
//   FadeOrKillEffect 0x0072AC40, CThing::Kill 0x004C9B80, CTCShotDefinitionBase::OnCollision 0x007BF510.
//   Data: inverse-root mantissa table 0x013CE558, 3.0f 0x0122DED4, 0.5f 0x0122F59C.
// Layout: shot base PEffect +0x0c, PShooter +0x28, PShotDef +0x38 (impact effect +0x40); force-push ball push force +0xa4;
//   CThing presence bitset +0x20, interface map +0x44, type flags +0x6c; the world's message event manager +0x60.
// GetWorld (agentNF14 2026-11-11): the shot component now derives a local CTCBase (virtual dtor, ParentThing, the protected const
//   GetWorld returning CWorld&), so the call binds ?GetWorld@CTCBase@@IBEAAVCWorld@@XZ.
// Shape: the no-shooter base call is the else arm (placed last); the shooter position is a named copy (user copy
//   constructor) before the subtraction; both CCharString names are block-scoped named locals (constructed before the
//   other arguments, destroyed right after the call); the message manager is a named local; GetDef has a same-TU stand-in.
// Name fix (agentNF7 2026-11-10): the local CBaseIntelligentPointer stand-in replaced by the shared engine/CIntelligentPointer.h (Ego_r.pdb CBaseIntelligentPointer: GetPItem returns CBaseObject*, SetPItem takes CBaseObject*, virtual dtor), so the calls bind the PDB spellings.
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
