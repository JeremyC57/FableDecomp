// Fable.exe (TLC, VC7.1) @ 0x00855D20
// Leaf: ??_GCCreatureAction_BlockBase@@UAEPAXI@Z
// Name: FableWin.pdb and the class table (was ?CCreatureAction_BlockBase_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_BlockBase@@HI@Z).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class C3DVector;
class CCreatureAction_BlockBase : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsOverrideableByActionOfSamePriority() const;
    virtual bool IsToFaceTarget() const;
    virtual long GetAnimationTransitionInTime() const;
    virtual void Initialise();
protected:
    virtual C3DVector GetNextPos() const;
private:
};

 CCreatureAction_BlockBase* Make_00855d20() { return new CCreatureAction_BlockBase; }          // scaffolding: writes the table and with it this function
