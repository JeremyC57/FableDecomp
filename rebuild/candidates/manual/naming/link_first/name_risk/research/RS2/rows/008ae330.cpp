// CCombatAction_RecoverFromStunned::Clone() -- Allocate a copy of this creature action.
// Leaf: ?Clone@CCombatAction_RecoverFromStunned@@UBEPAVCCreatureActionBase@@XZ
// Layout: retail CCombatActionBase copy0062f3b0 covers0x114 bytes; fields begin+0x114. Generated headers flatten the vptr and omit the real polymorphic base chain. RTTI proves both base classes; local polymorphic model is required.
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTION_KNOCKDOWNRECOVER
#include "engine/CCombatAction_GenericStrikeResponseKnockdownRecoverBase.h"
class CCreatureActionBase;
class CCombatAction_RecoverFromStunned : public CCombatAction_GenericStrikeResponseKnockdownRecoverBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual CCreatureActionBase *Clone() const;

public:
};
CCreatureActionBase* CCombatAction_RecoverFromStunned::Clone() const { return new CCombatAction_RecoverFromStunned(*this); }