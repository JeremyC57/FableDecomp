// CCreatureAction_DragonRetreat::CCreatureAction_DragonRetreat(CThingCreatureBase*, const CCharString&) -- base CCombatActionBase(owner, 250, zeroed CSoundPair), own vtable, then the animation name handed to the base setter; the class adds no data
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4EF0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x0128868C (rtti-vtables.tsv). Retail CCombatActionBase is 0x114 bytes (PDB 0x12c), so this class's
// members sit at +0x114.. (PDB +0x12c..) and `this` is modelled locally; member names are the Ego_r.pdb names.
// `ret 8`: two arguments.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;

class CThingCreatureBase;
class CThing;

class CSoundPair { public:                         // two sound ids, zeroed by the inline constructor (the register-zeroed
    long FirstSound;                        //   stack stores before the base call: an embedded object's inline ctor)
    long LastSound;
    CSoundPair() : FirstSound(0), LastSound(0) { }
};


class CCreatureAction_DragonRetreat : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual long GetAnimDelayTime() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
 public:   // vtable 0x0128868C
    CCreatureAction_DragonRetreat(CThingCreatureBase* owner, const CCharString& animName);
};

CCreatureAction_DragonRetreat::CCreatureAction_DragonRetreat(CThingCreatureBase* owner, const CCharString& animName)
    : CCombatActionBase(*owner, 250, CSoundPair())
{
    SetCombatAnimation(animName);
}