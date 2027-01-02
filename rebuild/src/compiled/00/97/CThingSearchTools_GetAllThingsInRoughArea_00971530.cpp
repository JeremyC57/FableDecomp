// CThingSearchTools::GetAllThingsInRoughArea(const C2DBoxI& area, const CFilter_Bind2& filter, std::vector& result) -- collect the CThing things in the rough area that pass CThingFilter_CanBeUsedAsCover and CThingFilter_MakesLineWithPosInDirectionOfLine
// Leaf: ??$GetAllThingsInRoughArea@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_CanBeUsedAsCover@@VCThingFilter_MakesLineWithPosInDirectionOfLine@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind2@VCThingFilter_CanBeUsedAsCover@@VCThingFilter_MakesLineWithPosInDirectionOfLine@@@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00971530, 602 bytes, thiscall, `ret 0xc`.
// Identity (proven): GetAllThingsInRoughArea<CThing, std::vector<CThing*>, CFilter_Bind2<CThingFilter_CanBeUsedAsCover, CThingFilter_MakesLineWithPosInDirectionOfLine> >: the template arguments are the filter callees in its own bytes (CThingFilter_CanBeUsedAsCover 0x006A7AB0 then CThingFilter_MakesLineWithPosInDirectionOfLine 0x006A7AD0, each `QBE_NABVCThing@@@Z`, and the vector growth callee 0x00436AC0 for CThing*); its caller is CAIStateGroup_CreatureUseCoverBase::GetCoverThingList 0x00970DF0 (call at 0x00970F14); the same instantiation is in the FableWin.pdb symbol set (ghidra_out/_fablewin_api.tsv) carries ??$GetAllThingsInRoughArea@VCThing@@.
// Callees: CThingSearchTools::GetAllThingMapsInArea 0x0049C6F0 and ClipAndConvertWorldMapAreaToLocalArea 0x0049C700
//   (Ego_r.pdb spellings, protected const); the two filter operator()s; std::vector<CThing*>::_M_insert_overflow 0x00436AC0;
//   memmove 0x00BFEAE6 (AreaMaps.clear()).
// Shape (family L060): twin of the landed GetAllThingsInRoughArea 0x00746560 (Bind3 over const CThing, 619 bytes): the
//   search stamp bump, the inlined protected GetMapwhoArea (layer shift from the layer table at 0x0137DAD8 + 4, stride 0x10),
//   the per-layer row offsets hoisted under the first row test, IsThingOfType<CThing> (mask 0, folds to `xor dl,dl; jne`),
//   the filter chain, the inline STLport push_back (null-tested placement copy, out-of-line overflow with __true_type).
// Source: the instance of the template in engine/CThingSearchTools.h, with the switches of its twins 0x0095DB90 and 0x009793D0. The row had a model of its own of
//   the whole search before, with a vector whose growth function was strong; that function is pick-any now and equal to 0x00436AC0.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CAISTATEGROUP_TESTTESTTEST_PASS27
#include <stddef.h>
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_CanBeUsedAsCover.h"
#include "engine/C3DVector.h"
// No shared header has this class.
class CThingFilter_MakesLineWithPosInDirectionOfLine {
public:
    bool operator()(const CThing&) const;                          // 0x006A7AD0
    C3DVector Pos;                                                 // +0x00
    C3DVector Line;                                                // +0x0c
};
#include "stlport/fable_containers.h"
template void CThingSearchTools::GetAllThingsInRoughArea<CThing,std::vector<CThing*>,CFilter_Bind2<CThingFilter_CanBeUsedAsCover,CThingFilter_MakesLineWithPosInDirectionOfLine> >(
    const C2DBoxI&,const CFilter_Bind2<CThingFilter_CanBeUsedAsCover,CThingFilter_MakesLineWithPosInDirectionOfLine>&,std::vector<CThing*>&) const;
