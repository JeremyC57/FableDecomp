#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTKILLEDCREATURE_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTKILLEDCREATURE_H
#ifdef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
// Ego_r and FableWin class layouts, with the native STLport container sizes.
#include "engine/NEntityEvents_CEventHitBase.h"
namespace NEntityEvents {
class CEventKilledCreature : public CEventBase {
public:
    CEventKilledCreature(const CThing& my_attacker, const CThing& killed);
private:
    unsigned long CreatureGroupOfKilledThing;
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventKilledCreature) == 0x0c);
#endif
#if defined(FABLE_RETAIL_CEVENTKILLEDCREATURE_CANONICAL_BASE) && !defined(FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31)
// LF12 opt-in (link-first, kit LF12_EVTCTOR_1, rows 0x00811190 ctor / 0x00811EC0 deleting destructor): NEntityEvents::CEventBase from the
// canonical event header (retail vtable 0x0124F2C4: five slots, the inline empty destructor; FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR,
// set here only while CEventBase is still undefined), as Kicked.h's FABLE_RETAIL_CEVENTKICKED_CANONICAL_BASE. The class: Ego_r.pdb layout
// (CreatureGroupOfKilledThing +0x08), FableWin.pdb ??0CEventKilledCreature@NEntityEvents@@QAE@ABVCThing@@0@Z and
// ?GetType@CEventKilledCreature@NEntityEvents@@UBE?AW4EEventType@2@XZ (slot 1, 0x00811EB0). No destructor is declared: retail's is implicit
// (the deleting destructor 0x00811EC0 stores only the CEventBase vtable). The PASS31 branch above wins when both are set.
#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED
#ifndef FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#define FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR
#endif
#endif
#include "engine/NEntityEvents_CEventCreatureCharging.h"
class CThing;
namespace NEntityEvents {
class CEventKilledCreature : public CEventBase {
public:
    CEventKilledCreature(const CThing& my_attacker, const CThing& killed);   // 0x00811190
    virtual EEventType GetType() const;                                      // slot 1, 0x00811EB0
private:
    unsigned long CreatureGroupOfKilledThing;                                // +0x08
};
}
FABLE_STATIC_ASSERT_AT(39, sizeof(NEntityEvents::CEventKilledCreature) == 0x0c);
#endif
#endif
