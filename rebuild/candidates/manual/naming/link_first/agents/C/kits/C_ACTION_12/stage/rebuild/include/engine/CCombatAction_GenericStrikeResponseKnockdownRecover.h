#ifndef FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWNRECOVER_H
#define FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWNRECOVER_H
// CCombatAction_GenericStrikeResponseKnockdownRecover : CCombatAction_GenericStrikeResponseKnockdownRecoverBase. Class table 0x0127191C (81 slots), 0x118 bytes; Ego_r.pdb 0x130.
// Names and signatures: Ego_r.pdb and FableWin.pdb. The bodies stand in the class: both PDBs have them in the objects of the users
// (tc_resurrection_item), while the class's own source file is combat_action_generic_response.
// The copy constructor and the destructor are the compiler's in both PDBs and are not declared.
#include "rebuild_abi.h"
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER_ALL_SLOTS
#ifndef FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#endif
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h"
class CCombatAction_GenericStrikeResponseKnockdownRecover : public CCombatAction_GenericStrikeResponseKnockdownRecoverBase {
public:
    CCombatAction_GenericStrikeResponseKnockdownRecover(CThingCreatureBase& creature, bool flip) : CCombatAction_GenericStrikeResponseKnockdownRecoverBase(creature, flip) { }   // 0x007F05C0
    virtual CCreatureActionBase* Clone() const { return new CCombatAction_GenericStrikeResponseKnockdownRecover(*this); }   // slot 11 0x007F0660
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_GenericStrikeResponseKnockdownRecover) == 0x118);

#endif // FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWNRECOVER_H
