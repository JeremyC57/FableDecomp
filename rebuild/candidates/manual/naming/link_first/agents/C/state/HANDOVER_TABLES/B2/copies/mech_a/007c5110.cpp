// CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, std::list<CIntelligentPointer<CThingCreatureBase> >, CFilter_Bind2<CThingFilter_IsNot, CThingFilter_In2DRange> >(const C2DBoxI& area, const CFilter_Bind2<...>& filter, std::list<CIntelligentPointer<CThingCreatureBase> >& things) -- the heal-life range search: every creature in the mapwho cells under the area that is not the target and is in 2D range, appended to the list
// Grade: RELOCATION_MATCH -- the engine/CThingSearchTools.h template (EGOD body) on the landed 0x0091A750 define set, explicitly instantiated for the list<CIntelligentPointer<CThingCreatureBase> > / IsNot + In2DRange instance.
// Leaf: ??$GetAllThingsInRoughArea@VCThingCreatureBase@@V?$list@V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$allocator@V?$CIntelligentPointer@VCThingCreatureBase@@@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_IsNot@@VCThingFilter_In2DRange@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind2@VCThingFilter_IsNot@@VCThingFilter_In2DRange@@@@AAV?$list@V?$CIntelligentPointer@VCThingCreatureBase@@@@V?$allocator@V?$CIntelligentPointer@VCThingCreatureBase@@@@@std@@@std@@@Z
// Flags: /Gr -- the translation unit's flag: the only caller CTCHealLife::StartHealingEffect 0x007C4430 (landed, /Gr) is in the same address block; graded RELOCATION_MATCH both with /Gr and without (the member template is thiscall either way).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C5110, 697 bytes (704 with padding), `ret 0xc`, `and esp,-8` frame; one caller 0x007C4935 (CTCHealLife::StartHealingEffect 0x007C4430, landed).
// Callees: GetAllThingMapsInArea 0x0049C6F0, ClipAndConvertWorldMapAreaToLocalArea 0x0049C700, CThingFilter_IsNot 0x006A76A0, CThingFilter_In2DRange 0x006A76B0,
//   CBaseIntelligentPointer ctor 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10, malloc 0x00BFEA0E, memmove 0x00BFEAE6.
// Pick-any: debt (not leaf-bound, bound at HEAD): this TU also emits list<CIntelligentPointer<CThingCreatureBase> >::push_back 0x007C5080, NEQ by register choice (retail keeps the sentinel in ebx, ours edi); FABLE_RETAIL_STLP_LIST_CONSTRUCT_HELPER / FABLE_RETAIL_BUY_FROM_SELLER_LIST_INSERT_PASS30 leave it NEQ.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // 0x004D6915 as in Fable.exe
#include <stddef.h>
#include "engine/C2DExtentsI.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_In2DRange.h"
#include "engine/CThingFilter_IsNot.h"
#include "stlport/fable_containers.h"
template void CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase,std::list<CIntelligentPointer<CThingCreatureBase> >,CFilter_Bind2<CThingFilter_IsNot,CThingFilter_In2DRange> >(const C2DBoxI&,const CFilter_Bind2<CThingFilter_IsNot,CThingFilter_In2DRange>&,std::list<CIntelligentPointer<CThingCreatureBase> >&) const;