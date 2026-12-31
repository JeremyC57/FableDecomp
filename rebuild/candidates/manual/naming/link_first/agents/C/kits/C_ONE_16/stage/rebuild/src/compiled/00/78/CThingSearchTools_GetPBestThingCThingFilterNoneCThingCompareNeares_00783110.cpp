// CThingSearchTools::GetPBestThing<CThingFilter_None, CThingCompare_Nearest, CThingVillage>(const CThingFilter_None&, const CThingCompare_Nearest&, CThingVillage**) const -- nearest scan-visible village (no filter)
// Leaf: ??$GetPBestThing@VCThingFilter_None@@VCThingCompare_Nearest@@VCThingVillage@@@CThingSearchTools@@QBE_NABVCThingFilter_None@@ABVCThingCompare_Nearest@@PAPAVCThingVillage@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00783110, 295 bytes.
// Callees: PeekClassList 0x0049C770, CThingCompare_Nearest::operator()<CThingVillage>.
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
#define FABLE_RETAIL_CTHINGVILLAGE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingVillage.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingCompare_Nearest.h"
template bool CThingSearchTools::GetPBestThing<CThingFilter_None, CThingCompare_Nearest, CThingVillage>(const CThingFilter_None&, const CThingCompare_Nearest&, CThingVillage**) const;
