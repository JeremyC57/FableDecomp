// CThingSearchTools::GetPBestThing<CFilter_Bind3<CThingFilter_ObjectHasProperty, CThingFilter_HasFreeActionPoint, CThingFilter_HasTC>, CThingCompare_Nearest, CThingObject>(const CFilter_Bind3<...>&, const CThingCompare_Nearest&, CThingObject**) -- nearest scan-visible object passing all three bound filters
// Leaf: ??$GetPBestThing@V?$CFilter_Bind3@VCThingFilter_ObjectHasProperty@@VCThingFilter_HasFreeActionPoint@@VCThingFilter_HasTC@@@@VCThingCompare_Nearest@@VCThingObject@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind3@VCThingFilter_ObjectHasProperty@@VCThingFilter_HasFreeActionPoint@@VCThingFilter_HasTC@@@@ABVCThingCompare_Nearest@@PAPAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00965E80, length 166 bytes (`ret 0Ch`; 176 with padding).
// Callees: PeekClassList() 0x0049C770, CThingFilter_ObjectHasProperty::operator() 0x006A7590,
// CThingFilter_HasFreeActionPoint::operator() 0x006A8B40, CThingFilter_HasTC::operator() 0x006A80A0,
// CThingCompare_Nearest::operator()<CThingObject> 0x00916B10.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_STEALSTEALABLEITEM_FINDPSTEALABLEITEM
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_GOTOWELL_PASS29
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW
#define FABLE_RETAIL_CAISTATEGROUP_CARRYCRATEANDFOLLOW_FINDPCRATE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CWorld.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_ObjectHasProperty.h"
#include "engine/CThingFilter_HasFreeActionPoint.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CAIStateGroup_CarryCrateAndFollow.h"

template bool CThingSearchTools::GetPBestThing<CFilter_Bind3<CThingFilter_ObjectHasProperty,CThingFilter_HasFreeActionPoint,CThingFilter_HasTC>,CThingCompare_Nearest,CThingObject>(const CFilter_Bind3<CThingFilter_ObjectHasProperty,CThingFilter_HasFreeActionPoint,CThingFilter_HasTC>&,const CThingCompare_Nearest&,CThingObject**) const;
