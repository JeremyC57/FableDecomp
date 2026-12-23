// Fable.exe (TLC, VC7.1) @ 0x008E4C80
// Leaf: ??_GCCreatureAction_ScorpionTailWithdraw@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_ScorpionTailWithdraw_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionTailWithdraw@@HI@Z).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_ScorpionTailWithdraw : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
private:
};

 CCreatureAction_ScorpionTailWithdraw* Make_008e4c80() { return new CCreatureAction_ScorpionTailWithdraw; }          // scaffolding: writes the table and with it this function
