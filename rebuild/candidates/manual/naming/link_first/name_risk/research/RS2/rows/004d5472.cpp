// NThingShot::CTCShotDefinitionBase::GetInterfaceType() const -- the component's interface type: 119 (0x77)
// Leaf: ?GetInterfaceType@CTCShotDefinitionBase@NThingShot@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D5472, 4 bytes (`push 77h; pop eax; ret`).
// Identity (sweep3 GetInterfaceType family; was "NThingShot::CTCShotDefinitionBase::vfunc_21"): slot 21 of the NThingShot::CTCShotDefinitionBase vtable 0x0123CDC4, directly before
//   GetClassTypeName (slot 22, named in 327 TC vtables): CTCBase declares GetInterfaceType then GetClassTypeName (Ego_r
//   0x007B0610 / 0x007B0620 for CTCAssassinRush); every one of the 244 slot-21 bodies returns a per-class constant
//   (CTCBoss = 0xAD agrees with the landed HasTC(0xad) / GetTC<CTCBoss>(0xad) callers). NThingShot::CTCShotDefinitionBase is not in the Ego_r/FableWin name sets (a class without a PDB symbol here), so the name rests on the slot and the body alone.
// The ETCInterfaceType enumerator names are not in the name sets, so the value is written as a cast.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;
#pragma optimize("s", on)                                    // the TU is size-optimised (push/pop for the constant), as landed
enum ETCInterfaceType { };

namespace NThingShot {
class CTCShotDefinitionBase : public CTCBase {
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
    
};
}namespace NThingShot {

ETCInterfaceType CTCShotDefinitionBase::GetInterfaceType() const
{
    return (ETCInterfaceType)0x77;
}
}
