// Leaf: ??$__destroy_aux@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@std@@YIXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// STLport destroys each live weapon-trail list in the vector range.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_WEAPON_TRAIL_LIST_BASE_DTOR_SIZE_BODY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
template void FABLE_FASTCALL std::__destroy_aux<Trail*>(Trail*,Trail*,const std::__false_type&);
