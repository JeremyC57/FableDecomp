// NThingShot::CTCShotDefinitionBase::GetShotDamage() -- the shot def's HitThingDamage scaled by the definition's DamageMultiplier
// Leaf: ?GetShotDamage@CTCShotDefinitionBase@NThingShot@@UBEMXZ
// Renamed (fistp pass, 2026-10-24) from CTCPhysicsBase::GetAirResistance @ 00/7b/CTCPhysicsBase_GetAirResistance_007bee10.cpp: vtable slot 31 of NThingShot::CTCShotDefinitionBase; sole caller 0x007BDD6B is CTCShotDefinitionMultiArrow::GetShotDamage (the derived override calling its base); Ego_r.pdb CTCShotDefinitionBase PShotDef +0x3C / DamageMultiplier +0x48 = retail +0x38 / +0x44 (the usual -4 shift) and CThingShotDef::HitThingDamage +0x58 = retail +0x54
// (was: NThingShot::CTCShotDefinitionBase::GetShotDamage() -- the float at +0x54 of the object at +0x38 times the scale at +0x44)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BEE10, oracle length 10 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  mov eax, dword ptr [ecx + 0x38] ; fld dword ptr [eax + 0x54] ; fmul dword ptr [ecx + 0x44] ; ret 
// Tiny-body shape `GetScaledTargetValue` synthesised from the instruction pattern (the class comes from the
// manifest label when it is a plain class name, else the method is landed under a descriptive
// placeholder); member names are descriptive. 
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;
class CThingShotDef { public:
    unsigned char _pad1[0x54];
    float HitThingDamage;                         // +0x54
};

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
    unsigned char _pad2[0x2c];
    CThingShotDef* PShotDef;                     // +0x38
    unsigned char _pad3[0x8];
    float DamageMultiplier;                          // +0x44
    
};
}namespace NThingShot {

float CTCShotDefinitionBase::GetShotDamage() const
{
    return DamageMultiplier * PShotDef->HitThingDamage;
}
}
