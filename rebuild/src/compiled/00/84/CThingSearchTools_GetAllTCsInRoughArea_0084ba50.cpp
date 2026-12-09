// CThingSearchTools::GetAllTCsInRoughArea<CTCPerceiveThing, CFilter_Bind2<CThingFilter_IsPerceivingThing, CThingFilter_IsNot>, std::vector<CTCPerceiveThing*> >(const C2DBoxI&, const CFilter_Bind2<..>&, std::vector<CTCPerceiveThing*>&) const -- every thing in the mapwho cells under the area (each once per search) that has the perceive-thing component and passes both filters, its CTCPerceiveThing appended to result
// Grade: RELOCATION_MATCH
// Leaf: ??$GetAllTCsInRoughArea@VCTCPerceiveThing@@V?$CFilter_Bind2@VCThingFilter_IsPerceivingThing@@VCThingFilter_IsNot@@@@V?$vector@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind2@VCThingFilter_IsPerceivingThing@@VCThingFilter_IsNot@@@@AAV?$vector@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084BA50, 702 bytes (+ padding to 704), thiscall `ret 0Ch`; one caller 0x0084A7A9 (CCreatureAction_AlertAllNearbyToThing::AlertAllNearby 0x0084A720, landed).
// Identity: Ego_r.pdb 0x00526D20 + FableWin.pdb 0x01DE7CC0 name this vector instance (the list twin is landed 0x0091BA40).
// Shape: the landed 0x0091BA40 list instance's define / include set and an explicit instantiation of the engine/CThingSearchTools.h
//   TCSINROUGHAREA_EGOD template with the vector container; push_back's growth path calls vector<CTCPerceiveThing*>::_M_insert_overflow 0x0084B6E0.
// Callees: GetAllThingMapsInArea 0x0049C6F0, ClipAndConvertWorldMapAreaToLocalArea 0x0049C700, CThingFilter_IsPerceivingThing::operator() 0x006A80E0,
//   CThingFilter_IsNot::operator() 0x006A76A0, vector<CTCPerceiveThing*>::_M_insert_overflow 0x0084B6E0, memmove 0x00BFEAE6 (the AreaMaps clear).
// Overflow: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE (existing fable_containers.h opt-in): STLport's stl/_vector.c body is visible in the
//   retail TU but called out of line (0x0084BA50 calls 0x0084B6E0 at 0x0084BC48); without it c2 expands the growth body (262 v 225 instructions).
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_TCSINROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHINGFILTER_ISPERCEIVINGTHING
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_IsPerceivingThing.h"
#include "engine/CThingFilter_IsNot.h"
template void CThingSearchTools::GetAllTCsInRoughArea<CTCPerceiveThing,CFilter_Bind2<CThingFilter_IsPerceivingThing,CThingFilter_IsNot>,std::vector<CTCPerceiveThing*> >(const C2DBoxI&,const CFilter_Bind2<CThingFilter_IsPerceivingThing,CThingFilter_IsNot>&,std::vector<CTCPerceiveThing*>&)const;