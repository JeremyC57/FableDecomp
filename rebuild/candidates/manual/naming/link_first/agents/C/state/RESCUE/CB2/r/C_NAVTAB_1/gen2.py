exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_NAVTAB_1/gen.py').read().split("BASE=(")[0])
GD=('CCHARSTRING','CCLASS','DEF_CLASS_BASE','STLP_LIST','CTCBASE','CTHING','BASE_OBJECT','CTHINGPHYSICAL','CTHINGGAMEOBJECT','CTHINGCREATUREBASE','CTHING_GETTC_EXPANDED','C3DVECTOR','CTCCREATURENAVIGATION','CTCCREATURENAVIGATION_FRAMEUPDATE','CTCCREATURENAVIGATION_ACCESSORS','CGROUNDNAVIGATOREXTERNALINTERFACE_VIRTUAL_MODEL')
INC='''#include "fable_string.h"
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

'''
TL=('CNAVIGATOREXTERNALINTERFACE_AGENTLISTS','CNAVIGATOREXTERNALINTERFACE_INLINE_DTOR')
w('006cdd50',cm('006cdd50')+D(*GD,'CGROUNDNAVIGATOREXTERNALINTERFACE_DTOR',*TL)+INC+'''typedef std::list<std::vector<const CSteeringAgent*>*>::iterator AgentListIterator;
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
''')
w('006ce670',cm('006ce670')+D(*GD,'CGROUNDNAVIGATOREXTERNALINTERFACE_COPY_CTOR','CGROUNDNAVIGATOREXTERNALINTERFACE_DTOR',*TL)+INC+'''CGroundNavigatorExternalInterface::CGroundNavigatorExternalInterface(const CGroundNavigatorExternalInterface& other)
    : Creature(other.Creature), Radius(other.Radius)
{
    std::vector<const CSteeringAgent*>* agents = GetPNavigatorObstacles();
    std::list<std::vector<const CSteeringAgent*>*>::iterator it = AgentLists.begin();
    while (it != AgentLists.end() && *it != agents)
        ++it;
    if (it == AgentLists.end())
        AgentLists.push_back(agents);
}
''')
O='''#pragma optimize("s", on)
#include "engine/CObstacleNavigatorExternalInterface.h"
'''
for a,s,b,sl in (('004df3d4','float CObstacleNavigatorExternalInterface::GetTerrainHeightAt(const C3DVector&) const','0.0f',2),('004df46e','float CObstacleNavigatorExternalInterface::PeekNavigatorMaxSpeed(const C3DVector&) const','0.0f',10),('004df47f','std::vector<const CSteeringAgent*>* CObstacleNavigatorExternalInterface::GetPNavigatorObstacles()','0',13)):
    q={'004df3d4':'?GetTerrainHeightAt@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z','004df46e':'?PeekNavigatorMaxSpeed@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z','004df47f':'?GetPNavigatorObstacles@CObstacleNavigatorExternalInterface@@UAEPAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ'}[a]
    w(a,'// %s -- %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, slot %d of the class table 0x01241D04.\n// Both PDBs have the name (tc_register.obj).\n'%(s.split(' ',1)[1] if not s.startswith('std') else s.split('* ',2)[-1],'returns 0.0f' if b!='0' else 'none: a null pointer',q,a.upper(),sl)+O+'\n%s\n{\n    return %s;\n}\n'%(s,b))
