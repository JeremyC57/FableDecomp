#ifndef FABLE_ENGINE_CCREATUREACTION_DRAGONLANDFIREBALL_H
#define FABLE_ENGINE_CCREATUREACTION_DRAGONLANDFIREBALL_H
// CCreatureAction_DragonLandFireball : CCombatActionBase (Ego_r.pdb / FableWin.pdb ?PerformAction@CCreatureAction_DragonLandFireball@@UAEXXZ, retail
// 0x008F3100, no vtable left in retail; PShot CIntelligentPointer<CThing> +0x114). Needs FABLE_RETAIL_CCREATUREACTIONBASE and FABLE_RETAIL_CINTELLIGENTPOINTER. Declarations only.
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CCreatureAction_DragonLandFireball : public CCombatActionBase {
public:
    virtual void PerformAction();                                        // slot 3, 0x008F3100
protected:
    CIntelligentPointer<CThing> PShot;                                   // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_DragonLandFireball) == 0x11c);
#endif
