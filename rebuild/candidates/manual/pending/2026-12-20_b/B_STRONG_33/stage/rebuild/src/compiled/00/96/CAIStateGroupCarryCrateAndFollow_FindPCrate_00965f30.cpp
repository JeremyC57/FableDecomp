// CAIStateGroup_CarryCrateAndFollow::FindPCrate() -- the nearest crate object (object property 0x08000000, a free action point, interface 0x47) to the creature, through the thing search tools
// Leaf: ?FindPCrate@CAIStateGroup_CarryCrateAndFollow@@ABEPAVCThing@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00965F30, length 115 bytes (+ int3 padding).
// Callees: CThing::GetPosition @ 0x004C73D0 (const C3DVector*; the manifest's DoSizeof label is propagated),
// CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000 (landed), CThingSearchTools::GetPBestThing<CFilter_Bind3<
// CThingFilter_ObjectHasProperty, CThingFilter_HasFreeActionPoint, CThingFilter_HasTC>, CThingCompare_Nearest,
// CThingObject> @ 0x00965E80 (manifest name; thiscall, three pointer arguments, bool result unused).
// Shape: the filter is the landed message-filter expression chain (0x00939D70 / 0x00919A70) over thing filters:
// `ObjectHasProperty(0x08000000) && HasFreeActionPoint() && HasTC(0x47)` -> CFilter_Bind3 of three pointers at
// frame +0x1c over the temporaries at +4, +3 (the empty filter, a user constructor so no store: the high byte of
// the first slot) and +8; the comparator holds a copy of the creature position at +0x10 (three dword moves);
// the result pointer at +0xc is returned. The search tools are fetched last (the object expression after the
// argument pushes).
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

CThing* CAIStateGroup_CarryCrateAndFollow::FindPCrate() const
{
    CThingObject* pcrate;
    PeekThingSearchTools().GetPBestThing(
        GFFilter_Bind3(CThingFilter_ObjectHasProperty(static_cast<EObjectProperty>(0x08000000)), CThingFilter_HasFreeActionPoint(), CThingFilter_HasTC(TCI_CARRYABLE)),
        CThingCompare_Nearest(GetCreature().GetPos()), &pcrate);
    return pcrate;
}
