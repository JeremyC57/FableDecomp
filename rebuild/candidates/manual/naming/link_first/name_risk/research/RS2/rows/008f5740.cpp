// CCreatureAction_DragonFlight::Clone() const -- new CCreatureAction_DragonFlight(*this): the implicit copy constructor inline (CCombatActionBase copy, vtable, FaceTarget, TurnRate)
// Leaf: ?Clone@CCreatureAction_DragonFlight@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008F5740, 71 bytes, thiscall, plain `ret`.
// Identity (proven): vtable 0x01288544 slot 11 (the Clone slot; 0x01288570 is this function's only reference), RTTI
//   .?AVCCreatureAction_DragonFlight@@ (rtti-vtables.tsv), and the body stores that same vtable into the copy. Ego_r.pdb /
//   FableWin.pdb ?Clone@CCreatureAction_DragonFlight@@UBEPAVCCreatureActionBase@@XZ. RTTI base: CCreatureAction_DragonFlight :
//   CCombatActionBase : CCreatureActionBase, so the base copy is ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 (bound so).
//   It allocates 0x11C bytes = the retail sizeof (engine/CCreatureAction_DragonFlight.h: Ego_r 0x134 less the
//   CCombatActionBase shrink 0x12C -> 0x114). The manifest label is right.
// Callees: operator new 0x00BFEA1A, CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Layout: Ego_r.pdb members FaceTarget (bool, retail +0x114: `mov al` byte copy) and TurnRate (float, retail +0x118: copied
//   through ecx by the implicit copy constructor). engine/CCreatureAction_DragonFlight.h and engine/CCreatureActionBase.h
//   flatten the vptr into a data member, so the
//   polymorphic base chain with its out-of-line copy constructor is modelled locally over the same offsets (the landed
//   CCreatureAction_TentacleStrikeLoop::Clone model, 0x008CFB70).
// Shape (family K037): `return new X(*this);` with X's implicit copy constructor inlined; null-tested allocation.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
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
   // vtable 0x01288544
public:
    bool  FaceTarget;                                        // +0x114
    float TurnRate;                                          // +0x118
};

CCreatureActionBase* CCreatureAction_DragonFlight::Clone() const
{
    return new CCreatureAction_DragonFlight(*this);
}