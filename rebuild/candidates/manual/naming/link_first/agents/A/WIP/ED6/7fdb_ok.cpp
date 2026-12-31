// CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, vector<CThingCreatureBase*>, CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea,
//   (unnamed)::CThingFilter_IsAffectedByObstructions> >(const C2DBoxI&, const Filter&, Container&) const -- every creature of the maps under the area that passes the three filters
// Leaf: @LEAF@
// Retail: Fable.exe (TLC, VC7.1) @ 0x007FDB10, 688 bytes; its one caller is CTCDPhysicalObstruction::UpdateAdditionalImpulse 0x007FD580.
// Name: Ego_r.pdb and FableWin.pdb, unit of CTCDPhysicalObstruction (the last filter is of an unnamed namespace).
// Callees: GetAllThingMapsInArea 0x0049C6F0, ClipAndConvertWorldMapAreaToLocalArea 0x0049C700, CThingFilter_IsNotList 0x006A7EB0, CThingFilter_IsWithinArea 0x007FD830,
//   CVectorMap LowerBound 0x004365B0, CTCCreatureModeManager::GetCurrentMode 0x0073A6E0, vector<CThing*>::_M_insert_overflow 0x0049C370.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_NAVIGATION_FILTERS_PASS33
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#include <stddef.h>
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_IsWithinArea.h"
namespace {
class CThingFilter_IsAffectedByObstructions {
public:
    FABLE_FORCEINLINE bool operator()(const CThing& thing) const      // 0x007FDA20, expanded here
    {
        if (thing.HasTC(TCI_ENTITY_MODE_MANAGER)
            && static_cast<const CTCCreatureModeManager&>(thing.GetTC(TCI_ENTITY_MODE_MANAGER)).GetCurrentMode().GetType() == 0x5f)
            return false;
        return true;
    }
};
}
template void CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase, std::vector<CThingCreatureBase*>,
    CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea, CThingFilter_IsAffectedByObstructions> >(const C2DBoxI&,
    const CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea, CThingFilter_IsAffectedByObstructions>&, std::vector<CThingCreatureBase*>&) const;
