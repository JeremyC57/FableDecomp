#ifndef FABLE_ENGINE_CCOMBATACTION_RECOVERFROMDAZED_H
#define FABLE_ENGINE_CCOMBATACTION_RECOVERFROMDAZED_H
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CCreatureActionBase;
class CThing;
class CThingCreatureBase;
// CCombatAction_RecoverFromDazed: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x01285C94 (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x008E4E00 allocates it.
class CCombatAction_RecoverFromDazed : public CCombatActionBase {
public:
    CCombatAction_RecoverFromDazed(CThingCreatureBase&);                         // 0x008E43A0. In the class in retail as well; one home, called at 0x008DE62F
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x008E4E00
    virtual void Initialise();                                                   // 12 0x008ED8C0
    virtual bool IsOverrideableByActionOfSamePriority() const;                   // 24 0x008E4400
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x008E4BE0.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_RecoverFromDazed) == 0x114);
#endif
