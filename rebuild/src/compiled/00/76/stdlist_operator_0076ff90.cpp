// Leaf: ??4?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEAAV01@ABV01@@Z
// STLport assigns the common prefix of its weapon-trail list, then erases the tail or inserts the remaining entries.
#define FABLE_RETAIL_STLP_LIST_ASSIGN_BODY
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
template std::list<Entry>& std::list<Entry>::operator=(const std::list<Entry>&);
