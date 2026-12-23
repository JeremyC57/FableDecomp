// Leaf: ?Clone@CCreatureAction_BanditKingUnstuck@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_BanditKingUnstuck::Clone() -- new CCreatureAction_BanditKingUnstuck(*this) with the implicit copy constructor inlined (base copy @ 0x0062F3B0 + 2 dword members)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C98E0, oracle length 71 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x118 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CBase_0062f3b0::CBase_0062f3b0(const CBase_0062f3b0&) ; mov dword ptr [esi],offset CCreatureAction_BanditKingUnstuck::`vftable' ; mov al,[edi+0x114] ; mov [esi+0x114],al ; mov al,[edi+0x115] ; mov [esi+0x115],al ; pop edi ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds 2 members to its base: the implicit copy constructor
// is inlined as the base copy constructor @ 0x0062F3B0, this class's vtable store (0x01281D9C,
// rtti-vtables.tsv) and the member copies. sizeof = 0x118. Member types are not recoverable
// beyond their size (`long` / `unsigned char`). One of 12 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_BanditKingUnstuck : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise();
    virtual long GetAnimationTransitionInTime() const;
    virtual bool IsKnockdownStrike() const;
    virtual bool IsToCauseRecoil() const;
    virtual CCreatureActionBase *Clone() const;
 public:
    unsigned char m_114;                // +0x114
    unsigned char m_115;                // +0x115
    
};
CCreatureActionBase * CCreatureAction_BanditKingUnstuck::Clone() const
{
    return new CCreatureAction_BanditKingUnstuck(*this);
}
