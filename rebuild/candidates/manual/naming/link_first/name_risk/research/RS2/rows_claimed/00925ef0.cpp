// Leaf: ?Clone@CCreatureAction_KrakenRoarLoop@?A0xe2035276@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_KrakenRoarLoop::Clone() -- new CCreatureAction_KrakenRoarLoop(*this) with the implicit copy constructor inlined (base copy + one member at +0x114)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925EF0, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x118 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CBase_0062f3b0::CBase_0062f3b0(const CBase_0062f3b0&) ; mov dword ptr [esi],offset CCreatureAction_KrakenRoarLoop::`vftable' ; mov eax,[edi+0x114] ; mov [esi+0x114],eax ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds one dword member at +0x114 to its base: the implicit
// copy constructor is inlined as the base copy constructor @ 0x0062F3B0, this class's vtable
// store (0x01291494, named through rtti-vtables.tsv) and the member copy. sizeof = 0x118.
// The member's exact type is not recoverable from the body; `long` models its size. One of 35 bodies.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
namespace {
struct CCreatureAction_KrakenRoarLoop : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;

    long m_extra;                          // +0x114
    
};
CCreatureActionBase * CCreatureAction_KrakenRoarLoop::Clone() const
{
    return new CCreatureAction_KrakenRoarLoop(*this);
}
}
