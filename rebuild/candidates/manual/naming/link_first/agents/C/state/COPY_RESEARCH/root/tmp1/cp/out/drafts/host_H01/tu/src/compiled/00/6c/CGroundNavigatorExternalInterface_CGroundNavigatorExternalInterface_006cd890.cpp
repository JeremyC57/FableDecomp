// CGroundNavigatorExternalInterface::CGroundNavigatorExternalInterface(CThingCreatureBase& creature) -- the ground navigator's view of a creature: register the creature's navigation obstacle record in the global obstacle list (once), then take the radius from the creature's CCreatureNavigationDef sub-def, padded by 0.1 for creatures of kind 2
// Leaf: ??0CGroundNavigatorExternalInterface@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CD890, 221 bytes, `ret 4`.
// Callees: the component-map LowerBound @ 0x0040F020 (kind 7), malloc @ 0x00BFEA0E (the 12-byte list node),
//   CDefClassBase::GetSubDef<CCreatureNavigationDef>(CDefPointer*) @ 0x006CD2F0 (on the creature's def, +0x70), the
//   def's virtual slot 1 (+4, Delete) when its count drops to zero. Float pool 0x0122EE58 = 0.1f.
// Globals: the obstacle list @ 0x013D2834 (STLport list<CNavigatorObstacles*>, its sentinel pointer).
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (the base CNavigatorExternalInterface store is dead and removed).
// Shape: Radius cleared in the initialiser list (immediate float zero); the record pointer is the inline
//   GetPNavigatorObstacles (null without a kind-7 component) followed by the inlined find / push_back of the copy ctor;
//   the sub-def out pointer is zeroed after the def fetch, then copied into a holder whose destructor releases it with
//   no null test (`dec [ecx+4] ; jne`), so the def stays in ecx for the radius read; the radius stays on the FPU for
//   the conditional 0.1 pad.
// B_GETDEF_1 (2026-12-22): the constructor takes CThingCreatureBase&, as in Ego_r.pdb and FableWin.pdb. Bytes unchanged.
// B_NAVIF_2 (2026-12-22): on the shared engine headers; the row-local creature, component-map, navigation and list models are gone. Bytes unchanged.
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
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_DTOR
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_AGENTLISTS
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureNavigationDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("s", on)      // the deleting destructor of CNavigatorExternalInterface (0x004DF532) is a size copy in Fable.exe; VC7.1 gives it the mode at the class
#endif
#include "engine/CNavigatorExternalInterface.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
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
