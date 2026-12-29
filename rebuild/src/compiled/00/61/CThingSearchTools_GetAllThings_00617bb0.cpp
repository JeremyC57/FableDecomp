// CThingSearchTools::GetAllThings<CThingCreatureBase>(const TFilter& filter, TContainer& result) const [TContainer = std::list<const CThingCreatureBase*>, TFilter = CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>] -- append every scan-visible creature passing both filters to the result list
// Leaf: ??$GetAllThings@VCThingCreatureBase@@V?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@AAV?$list@PBVCThingCreatureBase@@V?$allocator@PBVCThingCreatureBase@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00617BB0, 155 bytes (`ret 8`).
// Callees: PeekClassList() 0x0049C770, malloc 0x00BFEA0E (list node), CThingFilter_HasTC 0x006A80A0, CThingFilter_InMap 0x006A7930.
// Form: explicit instantiation of the shared body in engine/CThingSearchTools.h on the real element and filter types, as the landed sibling 0x00617B20.
// Name: as in the PDB name sets.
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
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
#include "engine/CFilter_Bind2.h"

typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> TFilter;
template void CThingSearchTools::GetAllThings<CThingCreatureBase, std::list<const CThingCreatureBase*>, TFilter>(const TFilter&, std::list<const CThingCreatureBase*>&) const;
