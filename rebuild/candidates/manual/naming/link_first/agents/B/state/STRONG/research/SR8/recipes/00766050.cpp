// Leaf: ?HasCombinationOfAugmentations@CTCObjectAugmentations@@QBE_NW4EObjectAugmentationType@@@Z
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
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CAugmentationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCObjectAugmentations.h"

bool CTCObjectAugmentations::HasCombinationOfAugmentations(EObjectAugmentationType types) const
{
    unsigned long result = 0;
    for (unsigned long i = 0; i < Augmentations.size(); ++i) {
        if (Augmentations[i].Get()) {
            CDefPointer<const CAugmentationDef> augmentation;
            Augmentations[i]->GetSubDef(&augmentation);
            result |= augmentation->Type;
        }
    }
    return (result & types) == types;
}
