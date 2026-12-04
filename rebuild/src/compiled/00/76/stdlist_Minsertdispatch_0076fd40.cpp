// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@U?$_Const_traits@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEXU?$_List_iterator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@U?$_Nonconst_traits@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@U?$_List_iterator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@U?$_Const_traits@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@1@1ABU__false_type@1@@Z
// STLport inserts the full range of weapon-trail entries at the requested iterator.
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_LIST
#include "engine/CEnginePrimitiveWeaponTrail.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Trail;
typedef Trail::const_iterator Const;
typedef Trail::iterator Iter;
template void std::list<Entry>::_M_insert_dispatch<Const>(Iter,Const,Const,const std::__false_type&);
