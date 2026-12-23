#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHITTHING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHITTHING_H
#include "engine/NEntityEvents_EEventType.h"
#ifdef FABLE_RETAIL_CEVENTHITTHING_CANONICAL_BASE
// LF12 opt-in (link-first, kit LF12_EVTGDEL_2, row 0x00811D10): NEntityEvents::CEventBase from the canonical event header (retail vtable
// 0x0124F2C4: five slots, the inline empty destructor; FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, set here only while CEventBase is still
// undefined), as Kicked.h's FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE, in place of NEntityEvents_CEventHitBase.h's base: retail's ~CEventHitThing
// destructor is implicit (its deleting destructor destroys the intelligent pointer member, then stores only the CEventBase vtable).
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
class CThing;
#else
#include "engine/NEntityEvents_CEventHitBase.h"
#endif
#include "engine/CIntelligentPointer.h"
namespace NEntityEvents {
// Original complete own-field set; native heap24bytes and both PDBs.
class CEventHitThing:public CEventBase {
public:
 CEventHitThing(const CThing&,CThing&,bool,bool,bool,const CThing*,bool,bool);
 virtual EEventType GetType()const;
#ifdef FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
 // FableWin IsDecapitate reads the byte at +0x14. The event type is 29 in both GetEvent bodies.
 bool IsDecapitate() const { return Decapitate; }
 static EEventType FABLE_FASTCALL StatGetType() { return EVENT_HIT_THING; }
#endif
#ifdef FABLE_RETAIL_NENTITYEVENTS_CEVENTHITTHING_FLOURISH
 // Opt-in (row 0x008D4E30): FableWin.pdb ?IsFlourish@CEventHitThing@NEntityEvents@@QBE_NXZ 0x02B0A300 (the byte at +0x13, inline in retail) and StatGetType 0x025A9650 (29).
 bool IsFlourish() const { return Flourish; }
#ifndef FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
 static EEventType FABLE_FASTCALL StatGetType() { return EVENT_HIT_THING; }
#endif
#endif
private:
 CIntelligentPointer<CThing> PThingHit;
 bool HitEnemy,UsedMeleeWeapon,UsedRangedWeapon,Flourish,Decapitate;
};
}
FABLE_STATIC_ASSERT_AT(17, sizeof(NEntityEvents::CEventHitThing)==24);
#endif
