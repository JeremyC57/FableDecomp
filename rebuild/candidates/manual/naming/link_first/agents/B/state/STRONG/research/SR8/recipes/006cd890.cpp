// Leaf: ??0CGroundNavigatorExternalInterface@@QAE@AAVCThingCreatureBase@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_FRAMEUPDATE
#define FABLE_RETAIL_CTCCREATURENAVIGATION_ACCESSORS
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_CTOR
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_AGENTLISTS
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureNavigationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/CGroundNavigatorExternalInterface.h"

inline std::vector<const CSteeringAgent*>* CGroundNavigatorExternalInterface::GetPNavigatorObstacles()
{
    CTCCreatureNavigation* navigation;
    if (Creature->GetTC(TCI_NAVIGATION, &navigation))
        return &navigation->GetAgents();
    return 0;
}

CGroundNavigatorExternalInterface::CGroundNavigatorExternalInterface(CThingCreatureBase& creature)
    : Creature(&creature), Radius(0.0f)
{
    std::vector<const CSteeringAgent*>* agents = GetPNavigatorObstacles();
    std::list<std::vector<const CSteeringAgent*>*>::iterator it = AgentLists.begin();
    while (it != AgentLists.end() && *it != agents)
        ++it;
    if (it == AgentLists.end())
        AgentLists.push_back(agents);
    CDefPointer<const CCreatureNavigationDef> def;
    Creature->PeekBaseDef().GetSubDef(&def);
    Radius = def->Radius;
    if (Creature->GetType() == 2)
        Radius += 0.1f;
}
