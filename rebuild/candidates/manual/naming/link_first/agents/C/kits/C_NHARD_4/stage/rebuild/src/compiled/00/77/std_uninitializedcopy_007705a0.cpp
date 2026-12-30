// Leaf: ??$__uninitialized_copy@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@PAV12@@std@@YIPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@PAV10@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// STLport copy-constructs weapon-trail lists from the vector range.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
template Trail* FABLE_FASTCALL std::__uninitialized_copy<Trail*,Trail*>(Trail*,Trail*,Trail*,const std::__false_type&);
