// NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile(CThing*) -- CTCShotDefinitionBase(parent), own vtable, then the default-constructed Line1 primitive handle (+0x9c)
// Leaf: ??0CTCShotDefinitionProjectile@NThingShot@@QAE@PAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC991, length 49 bytes.
// Callees: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing*) @ 0x007BF460, CBaseClass::CBaseClass @
// 0x0099A2D0 (the handle's base). Vtables 0x01240CCC = NThingShot::CTCShotDefinitionProjectile, 0x0122F598 =
// CEnginePrimitiveHandle (rtti-vtables.tsv). Callers: the FireballSpell (0x004DCAE9) and five sibling constructors.
// Layout: engine/CTCShotDefinitionProjectile.h (PDB) puts Line1 at +0xa0; the retail base CTCShotDefinitionBase is 0x9c
// bytes (12-byte HitThingsList vector, see the landed DrainLife constructor 0x004DB15E), so Line1 sits at +0x9c and the
// class is modelled locally.
// Shape: size TU (`push dword ptr [esp+0Ch]`, `and dword ptr [edi+4],0`) = `#pragma optimize("s", on)`; the handle is a
// member object with a `__forceinline` default constructor (a plain inline one is called out of line under "s"; CBaseClass() out of line, its own vtable, a null counted pointer from
// the embedded CIVCountedPointer's inline constructor), addressed through edi.
#define FABLE_RETAIL_CTCBASE
#include "fable_compiler.h"
// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
class CThing;

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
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
    unsigned char _body[0x90];           // CTCBase + the shot fields (retail 0x9c bytes)
    CTCShotDefinitionBase(CThing& parent);   // 0x007BF460
};

struct CTCShotDefinitionProjectile : CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();
    virtual void UpdateMovement();
public:
    CEnginePrimitiveHandle Line1;            // +0x9c (PDB +0xa0)
    CTCShotDefinitionProjectile(CThing& parent);
};

CTCShotDefinitionProjectile::CTCShotDefinitionProjectile(CThing& parent)
    : CTCShotDefinitionBase(parent)
{
}

}