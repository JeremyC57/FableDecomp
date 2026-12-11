#ifndef FABLE_ENGINE_CAISTATEGROUP_STAYNEARFOODHALL_H
#define FABLE_ENGINE_CAISTATEGROUP_STAYNEARFOODHALL_H
#include "engine/CAIStateGroupBase.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
class CThingBuilding;
// Retail RTTI lists CAIStateGroupBase as the immediate base. Ego_r supplies both fields.
class CAIStateGroup_StayNearFoodHall : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();
    virtual bool IsRunnable();
    virtual void Update();
private:
    bool IsMealTime() const;
    C3DVector GatherPos;
    CIntelligentPointer<CThingBuilding> PFoodHall;
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CAIStateGroup_StayNearFoodHall) == 0x28);
#endif
