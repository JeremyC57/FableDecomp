// Leaf: ?Clone@CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@EBEPAVCCreatureActionBase@@XZ
// CCreatureAction_SummonerChargeSuccess::Clone() -- new CCreatureAction_SummonerChargeSuccess(*this) with the implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00970530, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x114 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_SummonerChargeSuccess::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x0062F3B0 plus this class's vtable store
// (0x0129733C, named through rtti-vtables.tsv). sizeof = 0x114. One of 28 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
namespace {
struct CCreatureAction_SummonerChargeSuccess : CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual bool IsKnockdownStrike() const;
    virtual bool IsBlockable() const;
    virtual void Initialise();
    virtual bool IsToFaceTargetAtStart() const;

    
};
CCreatureActionBase * CCreatureAction_SummonerChargeSuccess::Clone() const
{
    return new CCreatureAction_SummonerChargeSuccess(*this);
}
}
