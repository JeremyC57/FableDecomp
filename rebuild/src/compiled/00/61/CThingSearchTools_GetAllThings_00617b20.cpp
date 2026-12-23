// CThingSearchTools::GetAllThings(const TFilter& filter, TContainer& result) [TThing = CThingCreatureBase, TContainer = std::list<const CThingCreatureBase*>, TFilter = std::const_mem_fun_ref_t<bool, CThingCreatureBase>] -- append every scan-visible creature for which the bound const member predicate holds to the result list
// Leaf: ??$GetAllThings@VCThingCreatureBase@@V?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@V?$const_mem_fun_ref_t@_NVCThingCreatureBase@@@3@@CThingSearchTools@@QBEXABV?$const_mem_fun_ref_t@_NVCThingCreatureBase@@@std@@AAV?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617B20, 138 bytes (+ int3 padding to 144) (`ret 8`).
// Callees: PeekClassList() 0x0049C770, malloc 0x00BFEA0E (list node); the predicate is called through the member pointer (`mov ecx,edi ; call [eax]`).
// Form: explicit instantiation of the shared body in engine/CThingSearchTools.h on the real element and filter types.
#define FABLE_RETAIL_STLP_MEM_FUN
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_TYPEMASK
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCreatureBase.h"
#include "stlport/member_binders.h"
typedef std::const_mem_fun_ref_t<bool, CThingCreatureBase> TFilter;
template void CThingSearchTools::GetAllThings<CThingCreatureBase, std::list<const CThingCreatureBase*>, TFilter>(const TFilter&, std::list<const CThingCreatureBase*>&) const;
