// CCreatureAction_BalverineLungeAttack::CCreatureAction_BalverineLungeAttack() -- base CBase_00857e40(150) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CCC50, oracle length 23 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x96 ; mov esi,ecx ; call CBase_00857e40::CBase_00857e40 ; mov dword ptr [esi],offset CCreatureAction_BalverineLungeAttack::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 150 (0x96) to the base constructor @ 0x00857E40
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x01283A54, named through rtti-vtables.tsv). One of 11 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_PRIORITYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_PRIORITYCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CCreatureAction_BalverineLungeAttack : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsKnockdownStrike() const;
    virtual bool IsToFaceTargetAtStart() const;
    virtual bool IsToRetainSafeDistance() const;
 public:
    CCreatureAction_BalverineLungeAttack();
};

CCreatureAction_BalverineLungeAttack::CCreatureAction_BalverineLungeAttack()
    : CCombatActionBase(150)
{
}