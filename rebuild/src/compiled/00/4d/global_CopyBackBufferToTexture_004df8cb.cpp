// std::map<EObjectAugmentationType, CWeaponTrailGraphicSet>::map() -- an empty map
// Leaf: ??0?$map@W4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@U?$less@W4EObjectAugmentationType@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DF8CB.
// Identity: the constructor of the owning class calls it for member CWeaponDef::WeaponTrails.
// Form of the landed 0x004DFAA7.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CWeaponDef.h"
template std::map<EObjectAugmentationType, CWeaponTrailGraphicSet>::map();
