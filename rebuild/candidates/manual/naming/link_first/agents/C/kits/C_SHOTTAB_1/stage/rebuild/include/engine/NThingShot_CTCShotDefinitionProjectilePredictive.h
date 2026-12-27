#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONPROJECTILEPREDICTIVE_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONPROJECTILEPREDICTIVE_H
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
// The primitive handle at +0x9C, read before the base class: its destructor is expanded in the compiler-made ~CTCShotDefinitionProjectile (0x004DC9D2).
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
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "engine/CEnginePrimitiveHandle.h"
#endif
#include "engine/NThingShot_CTCShotDefinitionBase.h"
// RTTI01240ef4: Predictive -> Projectile -> Base at0; PDB sizes168/168/160.
#if defined(FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
#include "engine/CEnginePrimitiveHandle.h"
#endif
namespace NThingShot {
class CTCShotDefinitionProjectile : public CTCShotDefinitionBase {
#if defined(FABLE_RETAIL_SHOT_PROJECTILE_CTOR_PASS33) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
public:
    CTCShotDefinitionProjectile(CThing&);
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionProjectile", -1); }
#endif
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void UpdateMovement();
    CEnginePrimitiveHandle Line1;
#else
protected:
    unsigned char Line1[8]; // native9c, CEnginePrimitiveHandle
#endif
#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONPROJECTILE_INITMOVEMENT) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    // Retail opt-in (hand2b, row 0x007BBB3B): Ego_r.pdb ?InitMovement@CTCShotDefinitionProjectile@NThingShot@@MAEXXZ (vtable 0x01240CCC
    // slot 33) (GetInitialVelocity: see NThingShot_CTCShotDefinitionBase.h).
    virtual void InitMovement();
#endif
};
class CTCShotDefinitionProjectilePredictive : public CTCShotDefinitionProjectile {
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
public:
    CTCShotDefinitionProjectilePredictive(CThing&);
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionProjectilePredictive", -1); }
    virtual CCharString GetClassTypeName() const;
#endif
protected:
#if defined(FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    virtual void OnSubShotTrigger();
#endif
    virtual void InitMovement(); // vtable01240ef4 slot33; Ego_r MAEXXZ
};
FABLE_STATIC_ASSERT_AT(14, sizeof(CTCShotDefinitionProjectile)==0xa4);
FABLE_STATIC_ASSERT_AT(15, sizeof(CTCShotDefinitionProjectilePredictive)==0xa4);
}
#endif
