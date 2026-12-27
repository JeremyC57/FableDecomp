#ifndef FABLE_ENGINE_CCOMBATACTION_GENERICBREAKOFFDRAIN_H
#define FABLE_ENGINE_CCOMBATACTION_GENERICBREAKOFFDRAIN_H
// CCombatAction_GenericBreakOffDrain: the reaction of a creature when a drain spell on it is broken off.
// Base from the RTTI of Fable.exe (CCombatActionBase : CCreatureActionBase : CBaseObject : CBaseClass); functions, access and order from Ego_r.pdb and
// FableWin.pdb, which give the class no members of its own. Class table 0x0125BF6C (81 slots), own slots: 0 the deleting destructor 0x00690E10, 11, 12, 47.
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;

class CCombatAction_GenericBreakOffDrain : public CCombatActionBase {
public:
    virtual CCreatureActionBase* Clone() const;                          // slot 11, 0x00690E30
    CCombatAction_GenericBreakOffDrain(CThingCreatureBase& creature);    // 0x00690DB0
    virtual void Initialise();                                           // slot 12, 0x00867820
    virtual bool IsAbleToBeAttacked() const;                             // slot 47, 0x00690DF0
};
#endif // FABLE_ENGINE_CCOMBATACTION_GENERICBREAKOFFDRAIN_H
