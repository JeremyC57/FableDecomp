// CAIStateGroup_RecoverStealableItem::FindPStealableItemOutsideTargetPointRange(const C3DVector&, float) -- the nearest
// Leaf: ?FindPStealableItemOutsideTargetPointRange@CAIStateGroup_RecoverStealableItem@@ABEPAVCThing@@ABVC3DVector@@M@Z
// Naming kit P4A_C7A (PLAN4 C7, PDB-hint; ruling R11 tier B + caller match): the spelling ...@@ABEPAVCThing@@ABVC3DVector@@M@Z (private, const,
//   returns CThing*) is in the Ego_r and FableWin name sets. Placement: Ego_r object order, name-blind, and the caller match: the landed
//   CAIStateGroup_RecoverStealableItem::IsRunnable 0x00965320 calls this address, and its FableWin proc calls the hint at the same position (1 of 2).
//   Was ...@@QAEPAVCThingObject@@ABVC3DVector@@M@Z (public, non-const, CThingObject*); the search still fills a CThingObject*, returned as
//   the CThing it is (engine/CThingObject.h: CThingObject : CThingGameObject : CThingPhysical : CThing, single inheritance at offset 0; this
//   row's CThing model has no complete CThingObject, so the conversion is spelt as a cast).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// stealable object (property 0x8000000, a free action point, interface 0x47) that lies OUTSIDE `range` of the target point.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00965210, length 154 bytes (+ int3 padding), `ret 8`.
// Callees: the creature position getter @ 0x004C73D0, CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000,
// CThingSearchTools::GetPBestThing<CFilter_Bind4<ObjectHasProperty, HasFreeActionPoint, HasTC, unary_negate<In3DRange>>,
// CThingCompare_Nearest, CThingObject> @ 0x009650C0 (filter, compare, out).
// Shape: four filter objects + the Bind4 pointer block in the 0x38 frame, the nearest-compare holding a copy of the
// creature position; the out object lands in the dead first-argument slot. Engine header names (base modelled locally).
// ---- shared AI state-group model (same shapes as the landed CAIStateGroup_* sources) ----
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

CThing* CAIStateGroup_RecoverStealableItem::FindPStealableItemOutsideTargetPointRange(const C3DVector& target_point, float range) const
{
    CThingObject* item;
    PeekThingSearchTools().GetPBestThing(
        GFFilter_Bind4(CThingFilter_ObjectHasProperty(static_cast<EObjectProperty>(0x08000000)), CThingFilter_HasFreeActionPoint(),
                       CThingFilter_HasTC(TCI_CARRYABLE), std::not1(CThingFilter_In3DRange(target_point, range))),
        CThingCompare_Nearest(GetCreature().GetPos()), &item);
    return item;
}
