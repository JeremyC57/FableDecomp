#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONSPREADSHOTPROJECTILE_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONSPREADSHOTPROJECTILE_H
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
class C3DVector; class CCharString; class CThing; enum ECollideType;
class CCharString;
// wf8 (row 0x007BBE34): NThingShot::CTCShotDefinitionSpreadShotProjectile -> CTCShotDefinitionProjectile -> CTCShotDefinitionBase
// (RTTI vtable 0x01240D84; Ego_r.pdb `@STRUCT CTCShotDefinitionSpreadShotProjectile 168 0`: no members of its own; retail size
// 0xA4, Alloc does operator new(0xA4)). CTCShotDefinitionProjectile comes from the Predictive header.
namespace NThingShot {
class CTCShotDefinitionSpreadShotProjectile : public CTCShotDefinitionProjectile {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitMovement();

#ifdef FABLE_RETAIL_SPREAD_SHOT_CTOR_PASS33
public:
    CTCShotDefinitionSpreadShotProjectile(CThing&);
#endif
protected:
};
#ifdef FABLE_RETAIL_SPREAD_SHOT_CTOR_PASS33
class CTCShotDefinitionQueenHornetShot : public CTCShotDefinitionSpreadShotProjectile {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);

public:
    CTCShotDefinitionQueenHornetShot(CThing&);
};
FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionQueenHornetShot)==0xa4);
#endif
FABLE_STATIC_ASSERT_AT(12, sizeof(CTCShotDefinitionSpreadShotProjectile)==0xa4);
}
#endif
