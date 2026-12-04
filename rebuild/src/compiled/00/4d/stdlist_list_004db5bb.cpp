#define FABLE_RETAIL_WEAPON_TRAIL_NODE_DEALLOCATE
// Leaf: ??1?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#include "fable_string.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
#include "stlport/fable_containers.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Geometry;
#pragma optimize("s", on)
template std::list<Entry>::~list();
