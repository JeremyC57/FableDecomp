// Leaf: ?Clone@CCreatureAction_DragonFireBlastForward@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_DragonFireBlastForward::Clone() -- new CCreatureAction_DragonFireBlastForward(*this) with the implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953EB0, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x124 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCreatureAction_DragonFireBlastBase::CCreatureAction_DragonFireBlastBase(const CCreatureAction_DragonFireBlastBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_DragonFireBlastForward::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x00953D60 plus this class's vtable store
// (0x012940E4, named through rtti-vtables.tsv). sizeof = 0x124. One of 28 bodies of this shape.

#define FABLE_RETAIL_CCREATUREACTION_DRAGONFIREBLASTBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureAction_DragonFireBlastBase.h"
class CCreatureActionBase;
class CCreatureAction_DragonFireBlastForward : public CCreatureAction_DragonFireBlastBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
 public:
    
};
CCreatureActionBase * CCreatureAction_DragonFireBlastForward::Clone() const
{
    return new CCreatureAction_DragonFireBlastForward(*this);
}
