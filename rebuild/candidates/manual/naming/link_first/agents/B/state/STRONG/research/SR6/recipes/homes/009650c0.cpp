// CThingSearchTools::GetPBestThing(const TFilter& filter, const TCompare& compare, TThing** out) [TFilter = CFilter_Bind4<CThingFilter_ObjectHasProperty, CThingFilter_HasFreeActionPoint, CThingFilter_HasTC, std::unary_negate<CThingFilter_In3DRange> >, TCompare = CThingCompare_Nearest, TThing = CThingObject] -- the nearest scan-visible object (mask 0x807) with the property, a free action point and the component, outside the 3D range
// Leaf: GetPBestThing
// Naming (NF448, 2026-11-25): callee-only rebind of the list getter 0x0049C770 from the stand-in CThingSearchToolsMethods::PeekAllThings
// to its PDB spelling (Ego_r.pdb / FableWin.pdb) CThingSearchTools::PeekClassList() const (protected; this row's caller derives from
// CThingSearchTools), declared by the engine/CThingSearchTools.h add-only opt-in FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST; the row
// keeps its CThingList view of the returned std::list<CClass*>. Leaf bytes and relocation offsets unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x009650C0, 178 bytes (+ int3 padding to 192) (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_ObjectHasProperty 0x006A7590, CThingFilter_HasFreeActionPoint 0x006A8B40, CThingFilter_HasTC 0x006A80A0, CThingFilter_In3DRange 0x006A7780 (negated), CThingCompare_Nearest::operator()<CThingObject> 0x00916B10.
// Model: CThingSearchTools from engine/CThingSearchTools.h (`this` is only passed through to the list getter);
// CThing is a local retail-layout model; the filters and comparators are local models (Ego_r.pdb members),
// called out of line with the thing by reference; the CFilter_BindN / CFilter_Not hold their filters by reference.
// Shape: the template body of the landed siblings (0x00936950 GetPBestLeafThing, GetPBestThing re-reading `*it`).
#define FABLE_RETAIL_CFILTER_BIND4_FORCEINLINE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE_BODY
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
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_GOTOWELL_PASS29
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM
#define FABLE_RETAIL_CAISTATEGROUP_RECOVERSTEALABLEITEM_FINDPSTEALABLEITEM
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
#include "engine/CThingFilter_ObjectHasProperty.h"
#include "engine/CThingFilter_HasFreeActionPoint.h"
#include "engine/CThingFilter_HasTC.h"
#include "engine/CFilter_Bind4.h"
#include "engine/CThingFilter_In3DRange.h"
#include "engine/CAIStateGroup_RecoverStealableItem.h"

template bool CThingSearchTools::GetPBestThing<CFilter_Bind4<CThingFilter_ObjectHasProperty,CThingFilter_HasFreeActionPoint,CThingFilter_HasTC,std::unary_negate<CThingFilter_In3DRange> >,CThingCompare_Nearest,CThingObject>(const CFilter_Bind4<CThingFilter_ObjectHasProperty,CThingFilter_HasFreeActionPoint,CThingFilter_HasTC,std::unary_negate<CThingFilter_In3DRange> >&,const CThingCompare_Nearest&,CThingObject**) const;
