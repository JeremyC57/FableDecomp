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
#endif
