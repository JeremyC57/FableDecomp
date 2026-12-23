// Leaf: ?Clone@CCreatureAction_NymphGetHitDie@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_NymphGetHitDie::Clone() -- new CCreatureAction_NymphGetHitDie(*this) with the implicit copy constructor inlined (base copy + one member at +0x148)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F8980, oracle length 59 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x14c ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CBase_006f83c0::CBase_006f83c0(const CBase_006f83c0&) ; mov dword ptr [esi],offset CCreatureAction_NymphGetHitDie::`vftable' ; mov eax,[edi+0x148] ; mov [esi+0x148],eax ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds one dword member at +0x148 to its base: the implicit
// copy constructor is inlined as the base copy constructor @ 0x006F83C0, this class's vtable
// store (0x012640CC, named through rtti-vtables.tsv) and the member copy. sizeof = 0x14c.
// The member's exact type is not recoverable from the body; `long` models its size. One of 35 bodies.

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
class CCreatureActionBase;
class CCreatureAction_NymphGetHitDie : public CCombatAction_GenericStrikeResponseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual void FrameUpdate();
    virtual bool IsUsingAnimationMovement() const;
 public:
    long m_extra;                          // +0x148
    
};
CCreatureActionBase * CCreatureAction_NymphGetHitDie::Clone() const
{
    return new CCreatureAction_NymphGetHitDie(*this);
}
