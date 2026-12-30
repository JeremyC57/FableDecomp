// CThingSearchTools::GetPFirstLeafThing<CThingFilter_AICreatureHasProperty, CThingAICreature>(const CThingFilter_AICreatureHasProperty&, CThingAICreature**) const -- first scan-visible AI creature (type list 1) that has the property
// Leaf: ??$GetPFirstLeafThing@VCThingFilter_AICreatureHasProperty@@VCThingAICreature@@@CThingSearchTools@@QBE_NABVCThingFilter_AICreatureHasProperty@@PAPAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00685EE0, 104 bytes (`ret 8`).
// Callees: PeekTypeList 0x0049C780, CThingFilter_AICreatureHasProperty::operator() 0x006A75D0.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#include "engine/CThingAICreature.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_AICreatureHasProperty.h"
template bool CThingSearchTools::GetPFirstLeafThing<CThingFilter_AICreatureHasProperty, CThingAICreature>(const CThingFilter_AICreatureHasProperty&, CThingAICreature**) const;
