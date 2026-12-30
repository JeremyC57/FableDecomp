// CAnimSet::Update(const CAnimateThingUpdate& update) -- moves the animation on by time, by distance or to the given percentage, then updates the blend alphas
// Leaf: ?Update@CAnimSet@@AAEXABVCAnimateThingUpdate@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070D030, `ret 4`. Callees: UpdateTimePassed 0x0070C330, UpdateDistanceMoved 0x0070CE10, UpdateInternalAlphas 0x0070C2C0.
#define FABLE_RETAIL_CANIMSET_ANIMATETHING_UPDATE
#define FABLE_RETAIL_CANIMSET_UPDATE
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#include "stlport/fable_containers.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/CAnimateThingUpdate.h"
#include "engine/CAnimSet.h"
void CAnimSet::Update(const CAnimateThingUpdate& update)
{
    switch (UpdateMode) {
    case ANIM_UPDATE_FROM_SPEED:
        UpdateTimePassed(update.TimePassed);
        break;
    case ANIM_UPDATE_FROM_DIST:
        UpdateDistanceMoved(update.DistanceMoved);
        break;
    case ANIM_UPDATE_PERCENTAGE_COMPLETE:
    case ANIM_UPDATE_LOCKED_TO_MAIN:
        UpdatePercentageCompleteTo(update.PercentageComplete);
        break;
    }
    UpdateInternalAlphas();
}
