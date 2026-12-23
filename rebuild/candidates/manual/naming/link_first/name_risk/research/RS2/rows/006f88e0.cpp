// Leaf: ?Clone@CCreatureAction_HobbeSpellcasterFire@@UBEPAVCCreatureActionBase@@XZ
// CCreatureAction_HobbeSpellcasterFire::Clone() -- new CCreatureAction_HobbeSpellcasterFire(*this) with the implicit copy constructor inlined
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F88E0, oracle length 47 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push edi ; push 0x114 ; mov edi,ecx ; call operator new ; mov esi,eax ; add esp,4 ; test esi,esi ; je N ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase(const CCombatActionBase&) ; pop edi ; mov dword ptr [esi],offset CCreatureAction_HobbeSpellcasterFire::`vftable' ; mov eax,esi ; pop esi ; ret ; N: pop edi ; xor eax,eax ; pop esi ; ret
// Virtual clone of a class that adds no data to its base: the implicit copy constructor is
// inlined as the base copy constructor @ 0x0062F3B0 plus this class's vtable store
// (0x01263E3C, named through rtti-vtables.tsv). sizeof = 0x114. One of 196 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_COPYCTOR
#define FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_VIRTUAL_MODEL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCreatureAction_GenericFireProjectileWeapon.h"
class CCreatureActionBase;
class CCreatureAction_HobbeSpellcasterFire : public CCreatureAction_GenericFireProjectileWeapon {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void PerformAction();
 public:
    
};
CCreatureActionBase * CCreatureAction_HobbeSpellcasterFire::Clone() const
{
    return new CCreatureAction_HobbeSpellcasterFire(*this);
}
