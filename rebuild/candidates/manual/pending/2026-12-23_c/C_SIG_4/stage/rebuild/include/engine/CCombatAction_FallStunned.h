#ifndef FABLE_ENGINE_CCOMBATACTION_FALLSTUNNED_H
#define FABLE_ENGINE_CCOMBATACTION_FALLSTUNNED_H
#include <stddef.h>
#include "rebuild_abi.h"
#include "engine/CCombatActionBase.h"
class CCharString;
// Class table 0x012880E4 in Fable.exe (81 slots): the own functions carry their slot below, the others are those of CCombatActionBase.
// Virtual functions and constructor as in Ego_r.pdb and FableWin.pdb. No member of its own (Ego_r.pdb: the class has the size of its base).
class CCombatAction_FallStunned : public CCombatActionBase {
public:
    CCombatAction_FallStunned(CThingCreatureBase& owner, CThingCreatureBase* other, const CCharString& animationName);   // 0x008EDA90
    virtual CCreatureActionBase* Clone() const;   // slot 11 0x008EDC10
    virtual void Initialise();                    // slot 12 0x008ED950
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_FallStunned) == 0x114);
#endif // FABLE_ENGINE_CCOMBATACTION_FALLSTUNNED_H
