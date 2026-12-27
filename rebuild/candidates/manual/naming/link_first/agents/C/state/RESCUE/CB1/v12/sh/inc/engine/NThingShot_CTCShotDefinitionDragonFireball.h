#ifndef FABLE_ENGINE_NTHINGSHOT_CTC_SHOT_DEFINITION_DRAGON_FIREBALL_H
#define FABLE_ENGINE_NTHINGSHOT_CTC_SHOT_DEFINITION_DRAGON_FIREBALL_H
#if defined(FABLE_RETAIL_DRAGON_FIREBALL_MOVEMENT_PASS30) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
#include "engine/NThingShot_CTCShotDefinitionBase.h"
namespace NThingShot {
class CTCShotDefinitionDragonFireball : public CTCShotDefinitionBase {
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
public:
    CTCShotDefinitionDragonFireball(CThing&);
    static CTCBase* FABLE_FASTCALL Alloc(CThing&);
    static CCharString FABLE_FASTCALL StatGetClassTypeName() { return CCharString("CTCShotDefinitionDragonFireball", -1); }
    virtual CCharString GetClassTypeName() const;
#endif
protected:
    virtual void InitMovement();
};
FABLE_STATIC_ASSERT_AT(10, sizeof(CTCShotDefinitionDragonFireball) == sizeof(CTCShotDefinitionBase));
}
#endif
#endif
