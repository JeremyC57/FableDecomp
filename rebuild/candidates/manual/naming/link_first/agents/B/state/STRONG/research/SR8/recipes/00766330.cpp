// Leaf: ?GetStaminaToAddThisFrame@CTCObjectAugmentations@@QBEJXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CAUGMENTATIONDEF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_MEMBERS
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_QUERIES
#define FABLE_RETAIL_CTCOBJECTAUGMENTATIONS_DAMAGEMULTIPLIER
#define FABLE_RETAIL_WEAPON_ARROW_TRAIL_PASS26
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CAUGMENTATIONDEF_SIZE_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAugmentationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCObjectAugmentations.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/GFFloatToLongCeil.h"

extern const float DELTA_NOTIONAL_ZERO;
#pragma optimize("y", off)

long CTCObjectAugmentations::GetStaminaToAddThisFrame() const
{
    long total = 0;
    for (unsigned long i = 0; i < Augmentations.size(); ++i) {
        if (Augmentations[i].Get()) {
            CDefPointer<const CAugmentationDef> augmentation;
            Augmentations[i]->GetSubDef(&augmentation);
            if (augmentation->FrequencyToAddStaminaInSeconds > DELTA_NOTIONAL_ZERO) {
                long period = GFFloatToLongCeil(CMainGameComponent::GetConstantFPS() * augmentation->FrequencyToAddStaminaInSeconds);
                if (CWorld::GetFrame() % period == 0)
                    total += augmentation->StaminaToAddPerIncrease;
            }
        }
    }
    return total;
}
