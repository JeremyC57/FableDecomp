// Leaf: ?Clone@CCreatureAction_KrakenLowAttackInto@?A0xe2035276@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_KrakenLowAttackInto::Clone() -- new CCreatureAction_KrakenLowAttackInto(*this) with the implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925D60, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x114 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_KrakenLowAttackInto::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x0062F3B0 plus this class's vtable store
// (0x01290B0C, named through rtti-vtables.tsv). sizeof = 0x114. One of 196 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
namespace {
struct CCreatureAction_KrakenLowAttackInto : CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void OnAnimationLoaded();
    virtual void FinishAction();
    virtual void PerformAction();
    virtual bool IsUsingAnimationMovement() const;

    
};
CCreatureActionBase * CCreatureAction_KrakenLowAttackInto::Clone() const
{
    return new CCreatureAction_KrakenLowAttackInto(*this);
}
}
