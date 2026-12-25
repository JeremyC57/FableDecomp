// CCreatureAction_PlayAnimationWithLookTurning::Clone() const -- a new action of this class, copied from this one
// Leaf: ?Clone@CCreatureAction_PlayAnimationWithLookTurning@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084C4E0, 47 bytes, thiscall; slot 11 of the class table 0x012740F4.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: operator new 0x00BFEA1A (0xB4 bytes) and the copy constructor of CCreatureAction_PlayAnimation 0x0084C340; the implicit copy
//   constructor of this class is expanded (its table store follows). engine/CCreatureAction_PlayAnimationWithLookTurning.h declares that
//   constructor, so with it Clone would call it; the class stays in the row.

#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION
#define FABLE_RETAIL_CCREATUREACTION_PLAYANIMATION_IMPLICIT_DTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CCreatureAction_PlayAnimation.h"
class CCreatureAction_PlayAnimationWithLookTurning : public CCreatureAction_PlayAnimation {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsPreventingLookTurning() const;
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
};
CCreatureActionBase * CCreatureAction_PlayAnimationWithLookTurning::Clone() const
{
    return new CCreatureAction_PlayAnimationWithLookTurning(*this);
}
