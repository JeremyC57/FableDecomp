// Leaf: ??$GetAllThings@VCThingAICreature@@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@VCThingFilter_HasBuildingAsHomeOrWork@@@CThingSearchTools@@QBEXABVCThingFilter_HasBuildingAsHomeOrWork@@AAV?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_BUILDING_GETTERS_PASS26
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_VILLAGER_INTERACTION_EVENT
#define FABLE_RETAIL_TRESPASSER_ACCESSORS
#define FABLE_RETAIL_UPDATE_CURFEW_PASS29
#ifdef _DEBUG
#include <cassert>
#endif
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_CLASSLIST
#define FABLE_RETAIL_CCLASSFACTORY_GETCLASSLIST
#define FABLE_RETAIL_SEARCH_CLASS_LIST_OWNER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_SIMPLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCTRESPASSER
#define FABLE_RETAIL_CTCTRESPASSER_FRAMEUPDATE
#define FABLE_RETAIL_CTCTRESPASSABLE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_GETFRAMESPERSECOND
#define FABLE_RETAIL_CWORLD_OPINIONREACTIONMANAGER
#define FABLE_RETAIL_COPINIONREACTIONMANAGER_ATTACHOPINIONSOURCE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCVolumeContainmentTracker.h"
#include "engine/CTCTrespasser.h"
#include "engine/CTCTrespassable.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CWorld.h"
#include "engine/COpinionReactionManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CMainGameComponent.h"
#include "engine/ThingAlive.h"

#include "engine/EOpinionDeedType.h"
#include "engine/EOpinionPostDeedType.h"

#include "engine/CThingFilter_HasBuildingAsHomeOrWork.h"

#ifndef FABLE_TEST_TRESPASSER_DECLARATIONS
inline bool CThingFilter_HasBuildingAsHomeOrWork::operator()(const CThingAICreature& creature) const
{
    return creature.GetWorkBuilding() == &Building || creature.GetHomeBuilding() == &Building;
}

typedef std::list<CIntelligentPointer<CThingAICreature> > CreatureList;
template void CThingSearchTools::GetAllThings<CThingAICreature,CreatureList,CThingFilter_HasBuildingAsHomeOrWork>(
    const CThingFilter_HasBuildingAsHomeOrWork&, CreatureList&) const;

#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
#include "engine/CBaseObject.h"
__declspec(noinline) inline void CBaseIntelligentPointer::SetPItem(CBaseObject* item)
{
    if (PData != 0 && PData->object == item && item != 0)
        return;
    ClearData();
    if (item != 0) {
        CBaseObjectPointer* data = item->IntelligentPointer;
        if (data != 0) {
            PData = data;
            data->refcount++;
            return;
        }
        PData = new CBaseObjectPointer;
        PData->object = item;
        PData->refcount = 1;
        item->IntelligentPointer = PData;
    }
}
#include "engine/CThingManager.h"
__declspec(noinline) inline const std::list<CClass*>& CThingSearchTools::PeekClassList() const { return ThingManager.GetClassList(); }

#endif
