// CThingSearchTools::GetPFirstLeafThing<CThingFilter_HasTC, CThingBuilding>(const CThingFilter_HasTC&, CThingBuilding**) const -- first scan-visible building (type list 3) that has the filter's thing component
// Leaf: ??$GetPFirstLeafThing@VCThingFilter_HasTC@@VCThingBuilding@@@CThingSearchTools@@QBE_NABVCThingFilter_HasTC@@PAPAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C0D9D, 72 bytes.
// Callees: PeekTypeList 0x0049C780, CThing::IsIncludedInThingScans 0x0048BC40, CThingFilter_HasTC::operator() 0x006A80A0, all out of line.
// Shape: a size-optimised unit (unaligned loop head; the found path shares the epilogue with a `jmp`), like 0x005800D6.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_SCANINCLUSION_OUTOFLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasTC.h"
#pragma optimize("s", on)
template bool CThingSearchTools::GetPFirstLeafThing<CThingFilter_HasTC, CThingBuilding>(const CThingFilter_HasTC&, CThingBuilding**) const;
