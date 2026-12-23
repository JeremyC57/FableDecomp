// Leaf: ?Clone@CCreatureAction_KrakenLowChargeLoop@?A0xe2035276@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_KrakenLowChargeLoop::Clone() -- new CCreatureAction_KrakenLowChargeLoop(*this) with the implicit copy constructor inlined (base copy @ 0x0062F3B0 + 2 dword members)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925D10, oracle length 71 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x11c ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CBase_0062f3b0::CBase_0062f3b0(const CBase_0062f3b0&) ; mov dword ptr [esi],offset CCreatureAction_KrakenLowChargeLoop::`vftable' ; mov eax,[edi+0x114] ; mov [esi+0x114],eax ; mov eax,[edi+0x118] ; mov [esi+0x118],eax ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds 2 members to its base: the implicit copy constructor
// is inlined as the base copy constructor @ 0x0062F3B0, this class's vtable store (0x012909C4,
// rtti-vtables.tsv) and the member copies. sizeof = 0x11c. Member types are not recoverable
// beyond their size (`long` / `unsigned char`). One of 12 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
namespace {
struct CCreatureAction_KrakenLowChargeLoop : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void FrameUpdate();
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;

    long m_114;                         // +0x114
    long m_118;                         // +0x118
    
};
CCreatureActionBase * CCreatureAction_KrakenLowChargeLoop::Clone() const
{
    return new CCreatureAction_KrakenLowChargeLoop(*this);
}
}
