// CCreatureAction_GenericAimProjectileWeapon::CCreatureAction_GenericAimProjectileWeapon(CThingCreatureBase& owner, CThingCreatureBase& target) -- base CCombatActionBase(owner, thing, 50, zeroed CSoundPair)
// Leaf: ??0CCreatureAction_GenericAimProjectileWeapon@@QAE@AAVCThingCreatureBase@@0@Z
// PDB: Ego_r.pdb + FableWin.pdb ??0CCreatureAction_GenericAimProjectileWeapon@@QAE@AAVCThingCreatureBase@@0@Z (both parameters CThingCreatureBase&; the base is
//   ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@AAVCThing@@JABVCSoundPair@@@Z, Ego_r). R11 tier B + CALLMATCH 0x00906050.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BFB20, oracle length 55 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x32 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_GenericAimProjectileWeapon::`vftable' ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 50 (0x32) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x0127F614, rtti-vtables.tsv).
// One of 13 bodies of this shape.

#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
class CSoundPair;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;
class CThing;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};


class CCreatureAction_GenericAimProjectileWeapon : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsToFaceTarget() const;
    virtual float GetIsToFaceTargetCone() const;
    virtual void OnAnimationLoaded();
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
 public:
    CCreatureAction_GenericAimProjectileWeapon(CThingCreatureBase& owner, CThingCreatureBase& target);
};

CCreatureAction_GenericAimProjectileWeapon::CCreatureAction_GenericAimProjectileWeapon(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, (CThing&)target, 50, CSoundPair())
{
}