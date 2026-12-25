#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CCharString; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;
#pragma optimize("s",on)
// NThingShot::CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball(CThing*) -- base CTCShotDefinitionBase(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D5575, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCShotDefinitionBase::CTCShotDefinitionBase ; mov dword ptr [esi],offset CTCShotDefinitionDragonFireball::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x007BF460; the compiler then stores this class's vtable (0x0123D0CC, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

namespace NThingShot {
struct CTCShotDefinitionBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCShotDefinitionBase();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnRemove();
    virtual void OnKill();
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);
    virtual void OnHitByMelee(CThing &, CThing *, const C3DVector &, const C3DVector &, bool, bool);
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory &);
    virtual float GetShotDamage() const;
    virtual long GetWeaponTrailGraphic() const;
protected:
    virtual void InitMovement();
    virtual void InitAttachedEffects();
    virtual void UpdateMovement();
    virtual void UpdateFacingDirection();
    virtual void UpdateCollision(bool &);
    virtual void UpdateEffects();
    virtual void UpdateCreatureAwarenessOfMe();
    virtual void OnSubShotTrigger();
    virtual void OnPassingTarget();
    virtual bool IsNegatedHit() const;
    virtual bool IsCreateParticleEffectOnHit() const;
public:
    CTCShotDefinitionBase(CThing* argument);            // 0x007BF460
};

struct CTCShotDefinitionDragonFireball : CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();
public:
    CTCShotDefinitionDragonFireball(CThing* argument);
};

CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball(CThing* argument)
    : CTCShotDefinitionBase(argument)
{
}
}
