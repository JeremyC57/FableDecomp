// NThingShot::CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow(CThing*) -- CTCShotDefinitionBase(parent), zero acceleration, not a straight arrow, and the base's multi-arrow shot-type flag set
// Leaf: ??0CTCShotDefinitionMultiArrow
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCShotDefinitionMultiArrow@NThingShot@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCShotDefinitionMultiArrow@NThingShot@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007BBC65, length 58 bytes.
// Callee: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing*) @ 0x007BF460. Vtable 0x0126DF34 =
// NThingShot::CTCShotDefinitionMultiArrow (rtti-vtables.tsv).
// PDB CTCShotDefinitionMultiArrow (0xb8): Acceleration C3DVector +0xa0, MaxCosAngleToTurn +0xac, MaxAngleToTurn +0xb0,
// StraightArrow +0xb4; base CTCShotDefinitionBase.MultiArrowShotType +0x9c. The retail base is 0x9c bytes (12-byte
// HitThingsList vector, as in the landed DrainLife constructor 0x004DB15E), so everything sits 4 lower: +0x9c, +0xb0, +0x98.
// Shape: size TU (`push dword ptr [esp+8]`) = `#pragma optimize("s", on)`; the C3DVector member has an inline
// (x, y, z) constructor (`lea eax,[esi+9Ch]` before the vtable store, three `fldz ; fstp`); StraightArrow is an
// initialiser; the base's MultiArrowShotType is a body assignment, stored last.
#define FABLE_RETAIL_CTCBASE
#pragma optimize("s", on)
class CThing;

#include "engine/C3DVector.h"
#include "engine/CTCBase.h"
class C3DVector; class CCharString; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;

namespace NThingShot {

class CTCShotDefinitionBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual ~CTCShotDefinitionBase();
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
    unsigned char _body[0x8c];           // CTCBase + the shot fields (retail 0x9c bytes)
    bool          MultiArrowShotType;        // +0x98 (PDB +0x9c)
    unsigned char _pad99[3];
    CTCShotDefinitionBase(CThing* parent);   // 0x007BF460
};

class CTCShotDefinitionMultiArrow : public CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual long GetWeaponTrailGraphic() const;
    virtual float GetShotDamage() const;
protected:
    virtual void InitMovement();
    virtual void UpdateMovement();
    virtual void InitAttachedEffects();
 public:
    C3DVector     Acceleration;              // +0x9c
    float         MaxCosAngleToTurn;         // +0xa8
    float         MaxAngleToTurn;            // +0xac
    bool          StraightArrow;             // +0xb0
    CTCShotDefinitionMultiArrow(CThing& parent);
};

CTCShotDefinitionMultiArrow::CTCShotDefinitionMultiArrow(CThing& parent)
    : CTCShotDefinitionBase(&parent)
    , Acceleration(0.0f, 0.0f, 0.0f)
    , StraightArrow(false)
{
    MultiArrowShotType = true;
}

}