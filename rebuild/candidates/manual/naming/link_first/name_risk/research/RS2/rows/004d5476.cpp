// NThingShot::CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory& category) -- a thrown shot trains stat category 1; returns true
// Leaf: ?GetStatToModifyOnHit@CTCShotDefinitionBase@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D5476, length 12 bytes, `ret 4`. CTCShotDefinitionBase vtable 0x0123CDC4
// slot 30 (also inherited by the derived shot vtables). Slot 30 is CTCShotDefinitionBase's virtual
// ?GetStatToModifyOnHit@CTCShotDefinitionBase@NThingShot@@UAE_NAAW4EHeroExperienceStatCategory@@@Z (Ego_r.pdb): the
// base override in CTCShotDefinitionDrainLife's slot 30 (0x004DB19B) is `xor al,al ; ret 4` and the fireball's
// (0x004DCB11) stores 2 and returns `mov al,1` -- an out-parameter category plus a bool, as the PDB signature says.
// Shape: size-optimised TU (packed address): the constant 1 is built once as `xor eax,eax ; inc eax` and serves both
// as the stored category and as the `true` in al.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class C3DVector; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;
#pragma optimize("s", on)
class CThing;
enum EHeroExperienceStatCategory { EHERO_EXPERIENCE_STAT_CATEGORY_0 = 0, EHERO_EXPERIENCE_STAT_CATEGORY_1 = 1 };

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
       // slot 30 (+0x78)
    CThing* ParentThing;                        // +0x04 (CTCBase)
};

} // namespace NThingShot
namespace NThingShot {
bool CTCShotDefinitionBase::GetStatToModifyOnHit(EHeroExperienceStatCategory & category)
{
    category = EHERO_EXPERIENCE_STAT_CATEGORY_1;
    return true;
}

}