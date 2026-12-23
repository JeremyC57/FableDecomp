// CThingSearchTools::GetPFirstThing<CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap >, CThing>(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap >&, CThing**) -- first scan-visible thing passing both bound filters
// Leaf: ??$GetPFirstThing@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@VCThing@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InMap@@@@PAPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00615750, length 114 bytes (`ret 8`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0, CThingFilter_InMap::operator() 0x006A7930.
// Form: explicit instantiation of the shared body in engine/CThingSearchTools.h on the real element and filter types.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CThingFilter_InMap.h"
typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> TFilter;
template bool CThingSearchTools::GetPFirstThing<TFilter, CThing>(const TFilter&, CThing**) const;
