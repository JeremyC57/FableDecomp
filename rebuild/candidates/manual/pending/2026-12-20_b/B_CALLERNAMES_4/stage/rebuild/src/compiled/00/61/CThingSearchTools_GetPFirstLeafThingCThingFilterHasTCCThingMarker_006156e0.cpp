// CThingSearchTools::GetPFirstLeafThing<CThingFilter_HasTC, CThingMarker>(const CThingFilter_HasTC&, CThingMarker**) -- first scan-visible thing of type list 0xb passing the filter
// Leaf: ??$GetPFirstLeafThing@VCThingFilter_HasTC@@VCThingMarker@@@CThingSearchTools@@QBE_NABVCThingFilter_HasTC@@PAPAVCThingMarker@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006156E0, length 112 bytes (`ret 8`).
// Callees: PeekTypeList(long) 0x0049C780, CThingFilter_HasTC::operator() (Identity, naming wave 24: was CThingFilter_AICreatureHasProperty; FableWin.pdb instantiates this template on CThingFilter_HasTC and the callee label names it) 0x006A80A0 (the HasTC bitset test).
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
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingMarker.h"
#include "engine/CThingFilter_HasTC.h"
template bool CThingSearchTools::GetPFirstLeafThing<CThingFilter_HasTC, CThingMarker>(const CThingFilter_HasTC&, CThingMarker**) const;
