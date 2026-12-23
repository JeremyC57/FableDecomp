// Fable.exe (TLC, VC7.1) @ 0x008E4CA0
// Leaf: ??_GCCreatureAction_ScorpionTailPlunge@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_ScorpionTailPlunge_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_ScorpionTailPlunge@@HI@Z).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_ScorpionTailPlunge : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual void FinishAction();
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;
private:
};

 CCreatureAction_ScorpionTailPlunge* Make_008e4ca0() { return new CCreatureAction_ScorpionTailPlunge; }          // scaffolding: writes the table and with it this function
