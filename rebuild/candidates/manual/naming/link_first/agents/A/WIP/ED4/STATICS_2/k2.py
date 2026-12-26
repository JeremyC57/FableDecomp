"""second statics kit, lists: LSocketServer::ListOfSocketContainers 0x013BB664 and CNavigatorExternalInterface::AgentLists 0x013D2834"""
import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
def h(w,leaf,a,n,ev): return '// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.\n%s'%(w,leaf,a.upper(),n,''.join('// %s\n'%x for x in ev))
def exitrow(d,i,n,ad,o,src):
    fresh(d); t,nl=rd(path(d)); wr(path(d),h("`dynamic atexit destructor for '%s'' (0x%s) -- destroys the static at exit"%(n,ad),'_$E2',d,10,["Name: Ego_r.pdb %s and FableWin.pdb have `dynamic atexit destructor for '%s''; second source: %s."%(o,n,src),'Shape: the variable is defined in the row of its initializer 0x%s; the compiler writes both functions from that definition.'%i.upper()])+'#include "../src/compiled/%s"\n'%path(i).split('src/compiled/')[1],nl)
fresh('01221840','0122a230','0090b750','01224320','0122aaa0','00a47ef0')
LS="LHNetworkLib::LSocketServer::ListOfSocketContainers"; s1='the landed 0x0090AA40 ~LSocketServer removes the server from this list'
t,nl=rd(path('01221840')); wr(path('01221840'),h("`dynamic initializer for '%s'' (0x013BB664) -- builds the empty STLport list; registers the exit destructor 0x0122A230 with atexit"%LS,'_$E1','01221840',31,["Name: Ego_r.pdb LServerSocket.obj and FableWin.pdb have `dynamic initializer for '%s''; second source: %s."%(LS,s1)])+'''#define FABLE_RETAIL_STLP_LIST
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

namespace LHNetworkLib {
class LSocketServer {
public:
    static std::list<LSocketServer*> ListOfSocketContainers;    // 0x013BB664
};
std::list<LSocketServer*> LSocketServer::ListOfSocketContainers;
}
''',nl); exitrow('0122a230','01221840',LS,'013BB664','LServerSocket.obj',s1)
AG='CNavigatorExternalInterface::AgentLists'; s2='the landed 0x00A47D80 RemoveAgentListFromLists erases from it'
t,nl=rd(path('01224320')); wr(path('01224320'),h("`dynamic initializer for '%s'' (0x013D2834) -- builds the empty STLport list; registers the exit destructor 0x0122AAA0 with atexit"%AG,'_$E1','01224320',31,["Name: Ego_r.pdb lib_navigator_base.obj and FableWin.pdb have `dynamic initializer for '%s''; second source: %s."%(AG,s2)])+'''#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CNAVIGATOREXTERNALINTERFACE_AGENTLISTS
#include "engine/CNavigatorExternalInterface.h"

std::list<std::vector<const CSteeringAgent*>*> CNavigatorExternalInterface::AgentLists;    // 0x013D2834
''',nl); exitrow('0122aaa0','01224320',AG,'013D2834','lib_navigator_base.obj',s2)
def base(a,ty,decl,who,call):
    t,nl=rd(path(a)); wr(path(a),h('std::_List_base<%s>::~_List_base() -- frees all nodes, then the sentinel node'%ty,LEAF.get(a,'?'),a,62,['Name: STLport 4.6; the exit destructor %s jumps here for the static std::list<%s> %s.'%(call,ty,who),'Model: the shared stlport/fable_containers.h; the explicit instantiation makes the compiler write this one member.'])+'#define FABLE_RETAIL_STLP_LIST\n#include "fable_compiler.h"\n#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n\n%stemplate std::_List_base<%s, std::allocator<%s> >::~_List_base();\n'%(decl,ty,ty),nl)
p=os.environ['KEEP']+'/STATICS_2/k2_leaf.txt'; LEAF=dict(l.strip().split(None,1) for l in open(p)) if os.path.exists(p) else {}
base('0090b750','LHNetworkLib::LSocketServer*','namespace LHNetworkLib { class LSocketServer; }\n',LS+' 0x013BB664','0x0122A230')
base('00a47ef0','std::vector<const CSteeringAgent*>*','class CSteeringAgent;\n',AG+' 0x013D2834','0x0122AAA0')
