// CCreatureAction_CastWillRaiseDeadSpell::Clone() const -- new CCreatureAction_CastWillRaiseDeadSpell(*this): the implicit copy constructor inline (base copy, vtable, the class's own members)
// Leaf: ?Clone@CCreatureAction_CastWillRaiseDeadSpell@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008BE790, 83 bytes, thiscall, plain `ret`.
// Identity (proven): CCreatureAction_CastWillRaiseDeadSpell vtable 0x0127D41C slot 11 (the Clone slot); Ego_r.pdb ?Clone@CCreatureAction_CastWillRaiseDeadSpell@@UBEPAVCCreatureActionBase@@XZ
//   (donor 0x008F61E0); it allocates 0x120 bytes = Ego_r.pdb sizeof less the CCombatActionBase shrink (0x12C -> 0x114) and
//   copies the PDB members at their retail offsets.
// Callees: operator new 0x00BFEA1A, CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Shape (family K037, representative 0x008B8840): `return new X(*this);` with X's implicit copy constructor inlined
//   (the base copy constructor is out of line); the null-tested allocation returns 0 on failure.
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThing;
template <class T> class CIntelligentPointer;
class CCreatureAction_CastWillRaiseDeadSpell : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void PerformAction();
    virtual CCreatureActionBase *Clone() const;

public:
    CIntelligentPointer<CThing>* PUndeadFollower;        // +0x114 (PDB +300)
    long Health;                                         // +0x118
    unsigned long AppearanceSeed;                        // +0x11C
};
CCreatureActionBase* CCreatureAction_CastWillRaiseDeadSpell::Clone() const
{
    return new CCreatureAction_CastWillRaiseDeadSpell(*this);
}