#ifndef FABLE_ENGINE_NENTITYEVENTS_CEVENTDIED_H
#define FABLE_ENGINE_NENTITYEVENTS_CEVENTDIED_H
#ifdef FABLE_RETAIL_EPIC_SPELL_FRAME_PASS31
// Ego_r and FableWin class layouts, with the native STLport container sizes.
#include "engine/NEntityEvents_CEventHitBase.h"
#include "engine/CIntelligentPointer.h"
namespace NEntityEvents {
class CEventDied : public CEventBase {
public:
    CEventDied(CThing* killed_by, CThing* dead_body);
private:
    CIntelligentPointer<CThing> PKilledBy;
    CIntelligentPointer<CThing> PDeadBody;
};
}
FABLE_STATIC_ASSERT(sizeof(NEntityEvents::CEventDied) == 0x18);
#endif
#endif
