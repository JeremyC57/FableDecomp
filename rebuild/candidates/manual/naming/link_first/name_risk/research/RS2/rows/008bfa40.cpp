// CCreatureAction_GenericFireProjectileWeapon::CCreatureAction_GenericFireProjectileWeapon() -- base CBase_00857e40(150) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BFA40, oracle length 23 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x96 ; mov esi,ecx ; call CBase_00857e40::CBase_00857e40 ; mov dword ptr [esi],offset CCreatureAction_GenericFireProjectileWeapon::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 150 (0x96) to the base constructor @ 0x00857E40
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x0127F384, named through rtti-vtables.tsv). One of 11 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_GenericFireProjectileWeapon : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual void PerformAction();
    virtual void FinishAction();
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
 public:
    CCreatureAction_GenericFireProjectileWeapon();
};

CCreatureAction_GenericFireProjectileWeapon::CCreatureAction_GenericFireProjectileWeapon()
    : CCombatActionBase(150)
{
}