#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONPROJECTILEPREDICTIVE_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONPROJECTILEPREDICTIVE_H
#include "engine/NThingShot_CTCShotDefinitionBase.h"
// RTTI01240ef4: Predictive -> Projectile -> Base at0; PDB sizes168/168/160.
#ifdef FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33
#include "engine/CEnginePrimitiveHandle.h"
#endif
class CCharString;
namespace NThingShot {
class CTCShotDefinitionProjectile : public CTCShotDefinitionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();
    virtual void UpdateMovement();

#ifdef FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33
public:
    CTCShotDefinitionProjectile(CThing&);
protected:
    CEnginePrimitiveHandle Line1;
#else
protected:
    unsigned char Line1[8]; // native9c, CEnginePrimitiveHandle
#endif
};
class CTCShotDefinitionProjectilePredictive : public CTCShotDefinitionProjectile {
protected:
#ifdef FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26
    virtual void OnSubShotTrigger();
#endif
    virtual void InitMovement(); // vtable01240ef4 slot33; Ego_r MAEXXZ
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CTCShotDefinitionProjectile)==0xa4);
FABLE_STATIC_ASSERT_AT(15, sizeof(CTCShotDefinitionProjectilePredictive)==0xa4);
}
#endif
