#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTHITTHING_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTHITTHING_H
#include "engine/NEntityEvents_EEventType.h"
#include "engine/NEntityEvents_CEventHitBase.h"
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
private:
 CIntelligentPointer<CThing> PThingHit;
 bool HitEnemy,UsedMeleeWeapon,UsedRangedWeapon,Flourish,Decapitate;
};
}
FABLE_STATIC_ASSERT_AT(17, sizeof(NEntityEvents::CEventHitThing)==24);
#endif
