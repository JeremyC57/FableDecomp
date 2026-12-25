exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/oth3.py').read().split("put('009e43b0'")[0])
H='''#define FABLE_RETAIL_VT_CNAVIGATORASTAR
#define FABLE_RETAIL_CNAVIGATORASTAR_CTOR_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#include "engine/C3DVector.h"
#include "engine/CNavigatorAStar.h"

'''
put('00a1ca70','??0CNavigatorAStar@@AAE@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z',H+'''CNavigatorAStar::CNavigatorAStar(CNavigatorManager& manager, const CNavigatorExternalInterface& external_interface)
    : CNavigatorBase(manager, 3, external_interface)
    , BlockedStartNode(0, 0)
    , BlockedEndNode(0, 0)
    , BlockedNodeAskedToGetTo(0, 0)
    , LastNavigableNodeVisited(0)
    , LastKnownNavPos(-1.0f, -1.0f, -1.0f)
    , LastKnownNavSpeed(-1.0f)
    , LastKnownNavLayer(-1)
    , Initialised(false)
{
}
''')
put('00a1bfc0','?CreateLineList@CNavigatorAStar@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z',H.replace('_CTOR_PASS23','_X').replace('#define FABLE_RETAIL_CNAVIGATORASTAR_X','#define FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST')+'''void CNavigatorAStar::CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >& lines)
{
    SteeringAgent->CreateLineList(lines);
}
''')
h=open('rebuild/include/engine/CSteeringAgent.h').read(); m='#ifdef FABLE_RETAIL_CSTEERINGAGENT_MOVETOWARD_PASS26\n'; assert h.count(m)==1
h=h.replace(m,'''#ifdef FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST
 // Opt-in (row 0x00A1BFC0): Ego_r.pdb and FableWin.pdb ?CreateLineList@CSteeringAgent@@QAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z.
 void CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >& lines);   // 0x00A1B470
#endif
'''+m)
open(K+'hdr/CSteeringAgent.h','w').write(h)
put('00a1cb40','??1CNavigatorAStar@@UAE@XZ',H.replace('_CTOR_PASS23','_DTOR').replace('#define FABLE_RETAIL_STLP_LIST\n','#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_CNAVIGATORMANAGER\n#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23\n#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL\n#define FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30\n#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR\n#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS\n#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23\n').replace('#define FABLE_RETAIL_CNAVIGATORASTAR_DTOR\n','').replace('C3DVector.h"\n','C3DVector.h"\n#include "stlport/fable_map.h"\n')+'''CNavigatorAStar::~CNavigatorAStar()
{
    NavigationManager->GetNavigatorQueueManager().RemoveNavigatorFromQueue(*this);
}
''')
put('00a17590','?AddNewClassType@CNavigatorManager@@UAEXABVCClassTypeInit@@@Z','''#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#include "engine/CNavigatorManager.h"

void CNavigatorManager::AddNewClassType(const CClassTypeInit& init)
{
    CClassFactory::AddNewClassType(init);
}
''')
put('00a15670','??0CNavigatorManager@@QAE@KPAKABVCNavigatorManagerExternalInterface@@@Z','''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER_MEMBERS
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CNavQuadTreeMap.h"
#include "engine/CGameNavigatorManagerExternalInterface.h"
#include "engine/CNavigatorManager.h"

CNavigatorManager::CNavigatorManager(unsigned long number_of_layers, unsigned long* seed, const CNavigatorManagerExternalInterface& external_interface)
    : CClassFactory(5), Seed(seed), NumberOfNodeExaminationsLeftThisFrame(800)
{
    PInterface = external_interface.Clone();
}
''')
LE['00a175a0']='??_GCNavigatorManager@@UAEPAXI@Z'; thin('00a175a0','00a15670')
