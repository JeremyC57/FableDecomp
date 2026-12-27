#ifndef FABLE_ENGINE_CCOMBATACTION_WILLHEALRELEASE_H
#define FABLE_ENGINE_CCOMBATACTION_WILLHEALRELEASE_H
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CCreatureActionBase;
class CThing;
class CThingCreatureBase;
// CCombatAction_WillHealRelease: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x01280644 (81 slots; the other slots are those of CCombatActionBase).
// Size 0x114: Clone 0x008C3CB0 allocates it.
class CCombatAction_WillHealRelease : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x008C3CB0
public:
    CCombatAction_WillHealRelease(CThingCreatureBase&);                          // 0x008C3930. In the class in retail as well; one home, called at 0x008C2C0F
    virtual void Initialise();                                                   // 12 0x008C05A0
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x008C3B70.
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_WillHealRelease) == 0x114);
#endif
