// CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase*, const CCharString&) -- base CCombatActionBase(owner, 50, zeroed CSoundPair), FaceTarget and TurnRate cleared (shared zero register ebx), own vtable, then the animation name handed to the base setter
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F4CB0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0 (propagated
// manifest label "CTCInGameMenu::SetPDef"; every call site of the landed family passes an animation name).
// Vtable 0x01288544 (rtti-vtables.tsv; the manifest's class label was propagated from another body). Retail CCombatActionBase is 0x114 bytes (PDB 0x12c), so this class's
// members sit at +0x114.. (PDB +0x12c..) and `this` is modelled locally; member names are the Ego_r.pdb names.
// Label: the manifest says CCreatureAction_CastTimeSpell; the stored vtable 0x01288544 is CCreatureAction_DragonFlight's. `ret 8`: two arguments.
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


class CCreatureAction_DragonFlight : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual long GetAnimDelayTime() const;
    virtual bool IsToFaceTarget() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual void PerformAction();
 public:   // vtable 0x01288544
    unsigned char FaceTarget;               // +0x114 (PDB +0x12c, bool)
    float         TurnRate;                 // +0x118 (PDB +0x130)
    CCreatureAction_DragonFlight(CThingCreatureBase* owner, const CCharString& animName);
};

CCreatureAction_DragonFlight::CCreatureAction_DragonFlight(CThingCreatureBase* owner, const CCharString& animName)
    : CCombatActionBase(*owner, 50, CSoundPair())
    , FaceTarget(0)
    , TurnRate(0)
{
    SetCombatAnimation(animName);
}