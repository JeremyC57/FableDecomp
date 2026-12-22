// Leaf: ?GetWeaponTrailGraphic@CTCShotDefinitionMultiArrow@NThingShot@@UBEJXZ
#pragma optimize("y", off)
#pragma optimize("s", on)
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
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_MULTIARROW_GRAPHICS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingMultiArrowShotDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"

long NThingShot::CTCShotDefinitionMultiArrow::GetWeaponTrailGraphic() const
{
    CDefPointer<const CThingMultiArrowShotDef> def;
    GetShotDef().GetSubDef(&def);
    return def->MultiArrowWeaponTrail;
}
