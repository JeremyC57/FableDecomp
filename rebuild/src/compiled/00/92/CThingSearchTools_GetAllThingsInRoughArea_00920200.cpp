// CThingSearchTools::GetAllThingsInRoughArea<const CThingObject, std::vector<const CThingObject*>, CFilter_Bind2<CThingFilter_CanBeUsedAsCover, CIsNotInList> >(const C2DBoxI& area, const CFilter_Bind2<...>& filter, std::vector<const CThingObject*>& result) -- the cover search of CAIStateGroup_TestTestTest::Update: every thing in the mapwho cells under the area that is a CThingObject, can be used as cover and is not in the visited list, appended to result
// Grade: RELOCATION_MATCH
// Leaf: ??$GetAllThingsInRoughArea@$$CBVCThingObject@@V?$vector@PBVCThingObject@@V?$allocator@PBVCThingObject@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_CanBeUsedAsCover@@VCIsNotInList@?A0x5d4d3bfa@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind2@VCThingFilter_CanBeUsedAsCover@@VCIsNotInList@?A0x5d4d3bfa@@@@AAV?$vector@PBVCThingObject@@V?$allocator@PBVCThingObject@@@std@@@std@@@Z
// Flags: /d2inlT68
// Inline-budget: /d2inlT68 -- the flag of this translation unit (the landed caller row 0x0091F140 records it, and its Inline-budget line names this instance's call to the 0x0091FFE0 growth body at 0x009203C2); retail compiled the TU once, so N is that row's, not a per-row choice. Stock flags: DIFFER(774v640), 52 hunks.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00920200, 640 bytes (incl. padding), `ret 0xc`; one caller 0x0091F2A5 (CAIStateGroup_TestTestTest::Update 0x0091F140, landed).
// TU: CIsNotInList lives in an anonymous namespace (the bound leaf's ?A0x5d4d3bfa), so this instance is emitted by Update's own translation unit;
//   this row is that TU's define / include set (the landed 0x0091F140 row, /d2inlT68) with the filter's operator() and an explicit instantiation
//   of the engine/CThingSearchTools.h template in place of Update.
// Callees: CThingSearchTools::GetAllThingMapsInArea 0x0049C6F0, ClipAndConvertWorldMapAreaToLocalArea 0x0049C700, CThingFilter_CanBeUsedAsCover 0x006A7AB0,
//   std::find 0x0091F680 (CIsNotInList::operator() inline), vector<const CThingObject*>::_M_insert_overflow 0x0091FFE0.
// Filter: CIsNotInList::operator() is defined here as in the caller row; it is in an anonymous namespace (internal linkage, per-TU ?A0x name), so it is no strong duplicate across objects (R3), and retail inlines it into this instance (only std::find 0x0091F680 is called).
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_CTHINGMAP_LAYERINFO
#define FABLE_RETAIL_CTCMAPWHO_PASS22_SHARED_NODE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_STATTYPE
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_MAP_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_STLP_VECTOR_INDEX_START
#define FABLE_RETAIL_CAISTATEGROUP_TESTTESTTEST_PASS27
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEALACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_DIAMETER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIStateGroup_TestTestTest.h"
#include "engine/CAIBrain.h"
#include "engine/EAIAction.h"
#include "engine/EMovementType.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DBoxF.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_CanBeUsedAsCover.h"
#include "engine/CFilter_Bind2.h"
#include "stlport/fable_algorithm.h"
#include "engine/CIsNotInList.h"
#include "engine/CThingCompare_Nearest.h"

namespace {
bool CIsNotInList::operator()(const CThingObject& thing) const {
    return std::find(Things.begin(),Things.end(),&thing)==Things.end();
}
}
template void CThingSearchTools::GetAllThingsInRoughArea<const CThingObject,std::vector<const CThingObject*>,CFilter_Bind2<CThingFilter_CanBeUsedAsCover,CIsNotInList> >(const C2DBoxI&,const CFilter_Bind2<CThingFilter_CanBeUsedAsCover,CIsNotInList>&,std::vector<const CThingObject*>&) const;