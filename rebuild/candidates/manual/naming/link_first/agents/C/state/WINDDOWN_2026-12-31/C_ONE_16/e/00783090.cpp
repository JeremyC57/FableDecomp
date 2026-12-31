// CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, const CThingMarker>(const CThingFilter_HasScriptName&, const CThingMarker**) const -- first scan-visible marker with the script name
// Leaf: ??$GetPFirstThing@VCThingFilter_HasScriptName@@$$CBVCThingMarker@@@CThingSearchTools@@QBE_NABVCThingFilter_HasScriptName@@PAPBVCThingMarker@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00783090, 119 bytes.
// Callees: PeekClassList 0x0049C770, CThingFilter_HasScriptName::operator() 0x006A7E30.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingMarker.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
template bool CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName, const CThingMarker>(const CThingFilter_HasScriptName&, const CThingMarker**) const;
