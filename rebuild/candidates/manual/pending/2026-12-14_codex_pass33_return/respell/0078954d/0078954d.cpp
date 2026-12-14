#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
// Leaf: ??$GetAllThingsInRoughArea@VCThingCreatureBase@@V?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_None@@VCThingFilter_IsThingAbleToBeEngagedInCombat@@@@@CThingSearchTools@@QBEXABVC2DBoxI@@ABV?$CFilter_Bind2@VCThingFilter_None@@VCThingFilter_IsThingAbleToBeEngagedInCombat@@@@AAV?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@@Z
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_MELEE_TRAP_SEARCH_COPIES_PASS33
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
// Flags: /Gr /Os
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
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY

#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE

#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_GETTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI

#include "fable_string.h"
namespace NThingMap {class CThingMap;}
class CThing;
#include "stlport/fable_containers.h"

// Fidelity: the original POD copy, map erase, cell lookup and layer transform COMDATs use speed optimization.
// Other members in tc_trap.obj use the translation unit's size optimization.
#pragma optimize("s", off)
#pragma optimize("ty", on)
namespace std {
inline void* __fastcall __copy_trivial(const void* first, const void* last, void* result)
{
    return last == first ? result :
        static_cast<char*>(memmove(result, first, static_cast<const char*>(last) - static_cast<const char*>(first)))
            + (static_cast<const char*>(last) - static_cast<const char*>(first));
}
template<> inline vector<NThingMap::CThingMap*>::iterator
vector<NThingMap::CThingMap*>::erase(iterator first, iterator last)
{
    iterator result = static_cast<iterator>(__copy_trivial(last, this->_M_finish, first));
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
}
#pragma optimize("", on)
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThingGameObject.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CTCMapwho.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingFilter_None.h"
#include "engine/CThingFilter_IsThingAbleToBeEngagedInCombat.h"
#include "engine/CFilter_Bind2.h"
#include "engine/C2DBoxI.h"
#pragma optimize("s", off)
#pragma optimize("ty", on)
inline C2DBoxI CThingSearchTools::GetMapwhoArea(const NThingMap::CThingMap& map,long layer,const C2DBoxI& area) const{
        const NThingMap::CLayerInfo& layer_info=NThingMap::LayerInfo[layer];
        C2DBoxI clipped_area;
        clipped_area.TLX=area.TLX>>layer_info.ScaleShift;
        clipped_area.TLY=area.TLY>>layer_info.ScaleShift;
        clipped_area.BRX=((area.BRX-1)>>layer_info.ScaleShift)+1;
        clipped_area.BRY=((area.BRY-1)>>layer_info.ScaleShift)+1;
        return clipped_area;
    }
inline const NThingMap::CThingMapCell& NThingMap::CThingMap::PeekCell(unsigned char layer, unsigned long x, unsigned long y) const{ return Cells[layer][MapwhoLevelInfo[layer].Extents.X*y+x]; }
#pragma optimize("",on)
typedef CFilter_Bind2<CThingFilter_None,CThingFilter_IsThingAbleToBeEngagedInCombat> CombatFilter;
typedef std::vector<CIntelligentPointer<CThing> > Results;
template void CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase,Results,CombatFilter>(
    const C2DBoxI&,const CombatFilter&,Results&) const;
