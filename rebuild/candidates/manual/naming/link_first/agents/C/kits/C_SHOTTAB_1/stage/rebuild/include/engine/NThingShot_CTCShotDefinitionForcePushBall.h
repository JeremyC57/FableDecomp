#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONFORCEPUSHBALL_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONFORCEPUSHBALL_H
// NThingShot::CTCShotDefinitionForcePushBall: class table 0x01240FAC, base CTCShotDefinitionProjectile; one member of its own (Ego_r.pdb, four bytes lower in Fable.exe).
// Virtual functions, access and signatures: the class records of Ego_r.pdb and FableWin.pdb. Needs FABLE_RETAIL_SHOT_DEFINITION_CLASSES (kit C_SHOTTAB_1).
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionProjectilePredictive.h"
namespace NThingShot {
class CTCShotDefinitionForcePushBall : public CTCShotDefinitionProjectile {
public:
    CTCShotDefinitionForcePushBall(CThing&);
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionForcePushBall", -1); }
    virtual CCharString GetClassTypeName() const;
protected:
    virtual void InitAttachedEffects();                                  // slot 34, 0x007BE3E0
    virtual void OnCollision(ECollideType, const C3DVector&, const C3DVector&, CThing*);   // slot 28, 0x007BE0F9
    float DistanceToPush;                                                // +0xa4
};
FABLE_STATIC_ASSERT(sizeof(CTCShotDefinitionForcePushBall)==0xa8);
}
#endif
#endif
