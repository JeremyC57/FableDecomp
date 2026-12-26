// CGroundNavigatorExternalInterface::CGroundNavigatorExternalInterface(const CGroundNavigatorExternalInterface& other) -- the copy constructor: copies the creature and radius, then registers the creature navigation's agent vector in CNavigatorExternalInterface::AgentLists unless it is already there
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CE670, length 151 bytes (padded to 160).
// Callees: the component-map LowerBound @ 0x0040F020 (kind 7), malloc @ 0x00BFEA0E (the 12-byte list node).
// Globals: CNavigatorExternalInterface::AgentLists @ 0x013D2834 (STLport list<vector<const CSteeringAgent*>*>, its sentinel
// pointer; Ego_r.pdb `dynamic initializer for 'CNavigatorExternalInterface::AgentLists'`).
// Vtable: CGroundNavigatorExternalInterface 0x0125EC9C (the base CNavigatorExternalInterface store is dead and removed).
// Shape: the vector pointer is the inline GetPNavigatorObstacles (0x006CD7B0, Ego_r.pdb returns
// vector<const CSteeringAgent*>*: &CTCCreatureNavigation::Agents, null without a kind-7 component); an inlined
// `find` over the list then `push_back` (node from malloc, null-checked placement copy of the value, linked before the
// sentinel).
// Model: local polymorphic classes (engine/CGroundNavigatorExternalInterface.h flattens the vptr; Creature +4, Radius +8).
// Leaf: ??0CGroundNavigatorExternalInterface@@QAE@ABV0@@Z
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
#define FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_COPY_CTOR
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

CGroundNavigatorExternalInterface::CGroundNavigatorExternalInterface(const CGroundNavigatorExternalInterface& other)
    : Creature(other.Creature), Radius(other.Radius)
{
    std::vector<const CSteeringAgent*>* agents = GetPNavigatorObstacles();
    std::list<std::vector<const CSteeringAgent*>*>::iterator it = AgentLists.begin();
    while (it != AgentLists.end() && *it != agents)
        ++it;
    if (it == AgentLists.end())
        AgentLists.push_back(agents);
}
