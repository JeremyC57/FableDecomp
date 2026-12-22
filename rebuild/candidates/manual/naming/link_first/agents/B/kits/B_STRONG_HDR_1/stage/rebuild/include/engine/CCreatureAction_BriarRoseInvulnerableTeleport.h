#ifndef FABLE_ENGINE_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT_H
#define FABLE_ENGINE_CCREATUREACTION_BRIARROSEINVULNERABLETELEPORT_H
// CCreatureAction_BriarRoseInvulnerableTeleport : CCombatActionBase (Ego_r.pdb / FableWin.pdb ?Initialise@CCreatureAction_BriarRoseInvulnerableTeleport@@UAEXXZ,
// retail 0x008C1F70; the enemy handle at +0x114). Needs FABLE_RETAIL_CCREATUREACTIONBASE and FABLE_RETAIL_CINTELLIGENTPOINTER. Declarations only.
#include "engine/CCombatActionBase.h"
#include "engine/CIntelligentPointer.h"
class CCreatureAction_BriarRoseInvulnerableTeleport : public CCombatActionBase {
public:
    virtual void Initialise();                                           // 0x008C1F70
protected:
    CIntelligentPointer<CThingCreatureBase> PEnemy;                      // +0x114
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_BriarRoseInvulnerableTeleport) == 0x11c);
#endif
