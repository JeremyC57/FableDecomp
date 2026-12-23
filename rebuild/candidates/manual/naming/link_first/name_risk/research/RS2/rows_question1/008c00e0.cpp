// Fable.exe (TLC, VC7.1) @ 0x008C00E0
// Leaf: ??_GCCreatureAction_Ambush@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_Ambush_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_Ambush@@HI@Z).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_Ambush : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual bool IsMovementUsingPhysics() const;
    virtual CCreatureActionBase *Clone() const;
private:
};

 CCreatureAction_Ambush* Make_008c00e0() { return new CCreatureAction_Ambush; }          // scaffolding: writes the table and with it this function
