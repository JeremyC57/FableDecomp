// CGroundNavigatorExternalInterface::~CGroundNavigatorExternalInterface() -- removes the creature's navigation obstacle record from the global obstacle list, then the CNavigatorExternalInterface base destructor (its vtable store)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CDD50, length 158 bytes (padded to 160).
// Callees: the component-map LowerBound @ 0x0040F020 (kind 7), free @ 0x00BFEA14 (each removed list node).
// Globals: the obstacle list @ 0x013D2834 (STLport list<CNavigatorObstacles*>, its sentinel pointer).
// Vtables: CGroundNavigatorExternalInterface 0x0125EC9C (first), CNavigatorExternalInterface 0x01241D74 (the inline base
// destructor, last).
// Shape: the inline GetPNavigatorObstacles (out-parameter lookup, null without a kind-7 component) guarded by a null test,
// then a find-based duplicate sweep: `next` is the node after the FIRST match (std::find; when there is none, the list
// head), and every later match found from that fixed `next` is unlinked and freed (the first match itself stays; the
// sentinel is re-read after each free). This is what retail does, odd as it reads.
// Model: local polymorphic classes (engine/CGroundNavigatorExternalInterface.h flattens the vptr; Creature +4, Radius +8).
// Leaf: ??1CGroundNavigatorExternalInterface@@UAE@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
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
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_DTOR
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_AGENTLISTS
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
// The base's deleting destructor 0x004DF532 is the size form in Fable.exe; this file writes a copy of it beside the class table.
#pragma optimize("s", on)
#include "engine/CNavigatorExternalInterface.h"
#pragma optimize("", on)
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

typedef std::list<std::vector<const CSteeringAgent*>*>::iterator AgentListIterator;
FABLE_FORCEINLINE AgentListIterator Find(AgentListIterator first, AgentListIterator last, std::vector<const CSteeringAgent*>* const& value)   // std::find over the list
{
    while (first != last && *first != value)
        ++first;
    return first;
}

CGroundNavigatorExternalInterface::~CGroundNavigatorExternalInterface()
{
    std::vector<const CSteeringAgent*>* agents = GetPNavigatorObstacles();
    if (agents) {
        AgentListIterator it = Find(AgentLists.begin(), AgentLists.end(), agents);
        AgentListIterator next = it;
        ++next;
        for (;;) {
            AgentListIterator found = Find(next, AgentLists.end(), agents);
            if (found == AgentLists.end())
                break;
            AgentLists.erase(found);
        }
    }
}
