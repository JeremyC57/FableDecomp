#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
// Leaf: ?OnCreate@CTCSkeletalMorph@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_CTCSKELETALMORPH_RANDOM_PASS26
#define FABLE_RETAIL_CTCSKELETALMORPH_GETTER_PASS32
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#include "engine/CDefString.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSkeletalMorphDef.h"
#include "engine/CTCSkeletalMorph.h"

#include "engine/CDefClassBase_GetSubDef.h"

void CTCSkeletalMorph::OnCreate()
{
    if (GetParentThing().HasBaseDef()) {
        CDefPointer<const CSkeletalMorphDef> def;
        if (GetParentThing().PeekBaseDef().GetSubDef(&def)) {
            for (unsigned long i=0; i<def->SkeletalMorphs.size(); ++i)
                AddSkeletalMorph(0x534b454c, def->SkeletalMorphs[i], 1.0f);
            CalculateSkeletalMorph();
        }
    }
}
