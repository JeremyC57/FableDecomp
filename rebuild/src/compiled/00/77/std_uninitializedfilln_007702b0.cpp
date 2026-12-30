// Leaf: ??$__uninitialized_fill_n@PAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@IV12@@std@@YIPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@PAV10@IABV10@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// STLport constructs count copies of the weapon-trail list in uninitialized storage.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
template Trail* FABLE_FASTCALL std::__uninitialized_fill_n<Trail*,unsigned int,Trail>(Trail*,unsigned int,const Trail&,const std::__false_type&);
