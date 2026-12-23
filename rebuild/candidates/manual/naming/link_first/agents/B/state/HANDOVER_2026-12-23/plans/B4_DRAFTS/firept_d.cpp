// CAIStateGroup_RangedCombatUsePreferredFirePoint::GetFirePointList(std::vector<CThing*>&) -- collect unoccupied preferred fire points near the creature
// Leaf: ?GetFirePointList@CAIStateGroup_RangedCombatUsePreferredFirePoint@@IAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: 0x0095D4C0,130 bytes,thiscall
// Option S unit: owner 0x0095D4C0 GetFirePointList, thin row 0x0095D590 IsRunnable (one class, one object: Ego_r.pdb order).
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT
#define FABLE_RETAIL_CAISTATEGROUP_RANGEDCOMBATUSEPREFERREDFIREPOINT_ISRUNNABLE
#define FABLE_RETAIL_CTCSINGLEPERSONOCCUPIABLE_ISOCCUPIED
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)
class CThingCreatureBase;
#pragma pack(push,1)
template<> class CIntelligentPointer<CThingCreatureBase> : public CBaseIntelligentPointer {
public:
    CIntelligentPointer() { }
    CIntelligentPointer(CThingCreatureBase* pointer);
    CThingCreatureBase* Get() const;
    CThingCreatureBase* operator->() const;
    CIntelligentPointer& operator=(const CIntelligentPointer& other);
};
#pragma pack(pop)
#pragma optimize("", on)
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCSinglePersonOccupiable.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DBoxF.h"
inline CIntelligentPointer<CThingCreatureBase>::CIntelligentPointer(CThingCreatureBase* pointer) { SetPItem(pointer); }
inline CThingCreatureBase* CIntelligentPointer<CThingCreatureBase>::Get() const { return static_cast<CThingCreatureBase*>(GetPItem()); }
inline CThingCreatureBase* CIntelligentPointer<CThingCreatureBase>::operator->() const { return static_cast<CThingCreatureBase*>(GetPItem()); }
inline CIntelligentPointer<CThingCreatureBase>& CIntelligentPointer<CThingCreatureBase>::operator=(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); return *this; }
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFirePointFilters.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CAIStateGroup_RangedCombatUsePreferredFirePoint.h"

void CAIStateGroup_RangedCombatUsePreferredFirePoint::GetFirePointList(std::vector<CThing*>& fire_points)
{
    PeekThingSearchTools().GetAllThingsInRoughArea<CThing>(C2DBoxF(GetCreature().GetPos(), 30.0f).ToC2DBoxI(),
        GFFilter_Bind2(CThingFilter_IsPreferredFirePoint(), std::not1(CThingFilter_IsOccupiableOccupied())), fire_points);
}

bool CAIStateGroup_RangedCombatUsePreferredFirePoint::IsRunnable()
{
    if (!CanUseRangedCombat())
        return false;
    const CTCTargetingBase* ptc_targeting;
    GetCreature().PeekTC(&ptc_targeting);
    PEnemy = CIntelligentPointer<CThingCreatureBase>(ptc_targeting->GetPBestEnemyCreatureForAttack());
    PFirePoint = CIntelligentPointer<CThing>(0);
    TimeOutCounter = 0;
    if (IS_THING_ALIVE(PEnemy)) {
        std::vector<CThing*> fire_points;
        GetFirePointList(fire_points);
        std::sort(fire_points.begin(), fire_points.end(), CThingCompare_Nearest(GetCreature().GetPos()));
        if (fire_points.size() > 0) {
            PFirePoint = CIntelligentPointer<CThing>(fire_points[0]);
            CTCSinglePersonOccupiable* ptc_occupiable;
            PFirePoint->GetTC(&ptc_occupiable);
            ptc_occupiable->SetOccupier(&GetCreature());
            return true;
        }
    }
    return false;
}
