// Flags: /O2 /Oy /W3
// Leaf: ??$GetPFirstLeafThing@V?$CFilter_Bind2@VCThingFilter_HasDefName@@VCThingFilter_HasScriptData@@@@VCThingMarker@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_HasDefName@@VCThingFilter_HasScriptData@@@@PAPAVCThingMarker@@@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_LEAFBODY
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#include "fable_compiler.h"
#include "engine/CThingManager.h"
#include "engine/CThingMarker.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasDefName.h"
#include "engine/CThingFilter_HasScriptData.h"

inline __declspec(noinline) const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    return ThingManager.GetTypeList(static_cast<unsigned char>(type));
}

#pragma optimize("s",on)
template bool CThingSearchTools::GetPFirstLeafThing<CFilter_Bind2<CThingFilter_HasDefName, CThingFilter_HasScriptData>, CThingMarker>(const CFilter_Bind2<CThingFilter_HasDefName, CThingFilter_HasScriptData>& filter,CThingMarker** out) const;
