#ifndef FABLE_ENGINE_CCOMBATACTION_RECOVERFROMSTUNNED_H
#define FABLE_ENGINE_CCOMBATACTION_RECOVERFROMSTUNNED_H
// CCombatAction_RecoverFromStunned : CCombatAction_GenericStrikeResponseKnockdownRecoverBase. Class table 0x0127851C (81 slots), 0x118 bytes; Ego_r.pdb 0x130.
// Names and signatures: Ego_r.pdb and FableWin.pdb. The bodies stand in the class: both PDBs have them in the objects of the users
// (creature_modes), while the class's own source file is combat_action_generic_response.
// The copy constructor and the destructor are the compiler's in both PDBs and are not declared.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER_ALL_SLOTS
#ifndef FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#endif
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h"
class CCombatAction_RecoverFromStunned : public CCombatAction_GenericStrikeResponseKnockdownRecoverBase {
public:
    CCombatAction_RecoverFromStunned(CThingCreatureBase& creature, bool flip) : CCombatAction_GenericStrikeResponseKnockdownRecoverBase(creature, flip) { }   // 0x008AE1B0
    virtual void Initialise();                                 // slot 12 0x00866CE0
    virtual CCreatureActionBase* Clone() const { return new CCombatAction_RecoverFromStunned(*this); }   // slot 11 0x008AE330
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_RecoverFromStunned) == 0x118);

#endif // FABLE_ENGINE_CCOMBATACTION_RECOVERFROMSTUNNED_H
