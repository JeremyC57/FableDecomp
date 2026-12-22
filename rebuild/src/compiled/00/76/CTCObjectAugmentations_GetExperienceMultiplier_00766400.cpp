// CTCObjectAugmentations::GetExperienceMultiplier() const -- product of the ExperienceMultiplier of every augmentation def attached to the object (1.0 with none)
// Leaf: ?GetExperienceMultiplier@CTCObjectAugmentations@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00766400, length 113 bytes. Catalog label "GetDamageMultiplier" is a byte-twin
// propagation: this copy multiplies ExperienceMultiplier (+0x38); the real GetDamageMultiplier is 0x00766140 (same TU text).
// Callees: CDefClassBase::GetSubDef<CAugmentationDef> @ 0x0042B248 (catalog <CAbilityDef> is a byte twin), the def's slot-1 release.
// Layout: PDB CTCObjectAugmentations: Augmentations +0x14 (vector<CDefPointer<CThingBaseDef const>>, one word each); CAugmentationDef
// Type +0x2C, DamageMultiplier +0x34, ExperienceMultiplier +0x38.
// Shape: `for (unsigned i = 0; i < size(); ++i)`, skip null defs, a zeroed CDefPointer<CAugmentationDef> per pass filled by
// GetSubDef and released by its inline dtor without a null test; the product a float local kept in the frame.
// Model: the shared engine headers with their opt-ins; the shared GetSubDef<CAugmentationDef> body is visible, as retail's template is.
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

float CTCObjectAugmentations::GetExperienceMultiplier() const
{
    float multiplier = 1.0f;
    for (unsigned long i = 0; i < Augmentations.size(); ++i) {
        if (Augmentations[i].Get()) {
            CDefPointer<const CAugmentationDef> augmentation;
            Augmentations[i]->GetSubDef(&augmentation);
            multiplier *= augmentation->ExperienceMultiplier;
        }
    }
    return multiplier;
}
