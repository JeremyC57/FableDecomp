// Leaf: ?Clone@CCombatAction_StrikeResponseScorpionKing@@EBEPAVCCreatureActionBase@@XZ
// CCombatAction_StrikeResponseScorpionKing::Clone() -- new CCombatAction_StrikeResponseScorpionKing(*this) with the implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F8500, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x148 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatAction_GenericStrikeResponseBase::CCombatAction_GenericStrikeResponseBase(const CCombatAction_GenericStrikeResponseBase&) ; pop edi ; mov dword ptr [esi],offset CCombatAction_StrikeResponseScorpionKing::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x006F83C0 plus this class's vtable store
// (0x01262874, named through rtti-vtables.tsv). sizeof = 0x148. One of 196 bodies of this shape.

#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatAction_GenericStrikeResponseBase.h"
class CCreatureActionBase;
class CCombatAction_StrikeResponseScorpionKing : public CCombatAction_GenericStrikeResponseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
private:
    virtual CCreatureActionBase *Clone() const;
public:
    virtual bool AllowsCombinationAnims() const;
    virtual void Initialise();
 public:
    
};
CCreatureActionBase * CCombatAction_StrikeResponseScorpionKing::Clone() const
{
    return new CCombatAction_StrikeResponseScorpionKing(*this);
}
