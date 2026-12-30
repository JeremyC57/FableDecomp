#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
// Leaf: ?_M_fill_insert@?$vector@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@V?$allocator@V?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@@2@@std@@QAEXPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@2@IABV32@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // ~_List_base<CWeaponTrailEntry> is called at 0x004DB5BB (size code)
#include "fable_string.h"
#include "engine/CEnginePrimitiveWeaponTrail.h"
#include "stlport/fable_containers.h"
typedef CEnginePrimitiveWeaponTrail::CWeaponTrailEntry Entry;
typedef std::list<Entry> Geometry;
namespace std { template<> void FABLE_FASTCALL __destroy_aux<Geometry*>(Geometry*,Geometry*,const __false_type&);
template<> void FABLE_FASTCALL fill<Geometry*,Geometry>(Geometry*,Geometry*,const Geometry&);
template<> Geometry* FABLE_FASTCALL __copy_backward_ptrs<Geometry*,Geometry*>(Geometry*,Geometry*,Geometry*,const __false_type&); }
// VC7.1 /Gr keeps the original fastcall helper ABI.
template void std::vector<Geometry>::_M_fill_insert(Geometry*, unsigned int, const Geometry&);
