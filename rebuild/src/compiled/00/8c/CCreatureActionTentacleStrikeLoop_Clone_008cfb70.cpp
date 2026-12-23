// CCreatureAction_TentacleStrikeLoop::Clone() const -- new CCreatureAction_TentacleStrikeLoop(*this): the implicit copy constructor inline (base copy, vtable, the class's own members)
// Leaf: ?Clone@CCreatureAction_TentacleStrikeLoop@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CFB70, 83 bytes, thiscall, plain `ret`.
// Identity (proven): CCreatureAction_TentacleStrikeLoop vtable 0x01284EF4 slot 11 (the Clone slot); Ego_r.pdb ?Clone@CCreatureAction_TentacleStrikeLoop@@UBEPAVCCreatureActionBase@@XZ
//   (donor 0x00906D50); it allocates 0x120 bytes = Ego_r.pdb sizeof less the CCombatActionBase shrink (0x12C -> 0x114) and
//   copies the PDB members at their retail offsets.
// Callees: operator new 0x00BFEA1A, CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Shape (family K037, representative 0x008B8840): `return new X(*this);` with X's implicit copy constructor inlined
//   (the base copy constructor is out of line); the null-tested allocation returns 0 on failure.
#define FABLE_RETAIL_CCOMBATACTIONBASE_ALLOWSCOMBINATIONANIMS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
class CCreatureAction_TentacleStrikeLoop : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FrameUpdate();
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;

public:
    long StartTick;                                      // +0x114 (PDB +300)
    bool Interrupt;                                      // +0x118
    float StartHealth;                                   // +0x11C
};
CCreatureActionBase* CCreatureAction_TentacleStrikeLoop::Clone() const
{
    return new CCreatureAction_TentacleStrikeLoop(*this);
}
