// Leaf: ?insert@?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAE?AU?$_List_iterator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@U?$_Nonconst_traits@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@U32@ABVCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@Z
// Retail STLport inserts a single weapon-trail entry.

#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
template Trail::iterator std::list<Entry>::insert(Trail::iterator, const Entry&);
