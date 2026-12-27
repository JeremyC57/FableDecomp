"""second statics kit, containers: std::set<char> of CAFile::DebugReadOnlyDrives and std::map<long,NProfileTimer::CProfilingInfo>"""
import os,sys; sys.path.insert(0,os.environ['L']+'/tools'); from edlib import *
SE="std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >"; SM="?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@"
WS="the set is CAFile::DebugReadOnlyDrives 0x013BCA04 (Ego_r.pdb and FableWin.pdb name the variable; FableWin.pdb ?SetDebugUseReadOnlyDrives@CAFile@@SIXPBV?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@@Z gives the type)"
ME="std::_Rb_tree<long, TProfilingMap::value_type, std::_Select1st<TProfilingMap::value_type>, std::less<long>, std::allocator<TProfilingMap::value_type> >"
WM="the map is NProfileTimer::ProfilingInfo 0x013CA86C (Ego_r.pdb and FableWin.pdb name the variable; map<long, NProfileTimer::CProfilingInfo>; the class layout is in both: bool, CCharString, double, 16 bytes)"
HS='#define FABLE_RETAIL_STLP_MAP\n%s#include "stlport/fable_map.h"\n\n'
HM='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#define FABLE_RETAIL_STLP_MAP\n#include "stlport/fable_map.h"\n\nnamespace NProfileTimer {\nclass CProfilingInfo {                     // Ego_r.pdb: 16 bytes\npublic:\n    bool        Profiling;                 // +0x00\n    CCharString CurrentProfileName;        // +0x04\n    double      ProfileStartTime;          // +0x08\n};\n}\ntypedef std::map<long, NProfileTimer::CProfilingInfo> TProfilingMap;\n'
#  row, what, size, evidence, header switches, instantiation, extra note
T=[('00999e50','_M_erase(_Rb_tree_node<char>* x) -- frees a subtree without rebalancing',51,'s','','template void %s::_M_erase(std::_Rb_tree_node<char>* x);\n'%SE,''),
('00999f50','clear() -- frees all nodes and resets the header',51,'s','','template void %s::clear();\n'%SE,''),
('00999f90','_Rb_tree_base(const allocator<char>&) -- allocates the header node',27,'s','','template class std::_Rb_tree_base<char, std::allocator<char> >;\n',''),
('0099a020','~_Rb_tree() -- frees all nodes, then the header node',66,'s','','template %s::~_Rb_tree();\n'%SE,'order: the functions of ~set 0x0099A0F0 and this one have the same bytes; this one stands next to the constructor of _Rb_tree 0x00999FE0, the other next to the one of set 0x0099A0B0'),
('0099a0f0','~set() -- frees all nodes, then the header node',66,'s','','namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline destructor out of line; never called)\nvoid DestroySet(std::set<char>* s) { s->~set(); }\nvoid (*ReferenceDestroySet())(std::set<char>*) { return &DestroySet; }\n}\n','see 0x0099A020 for the order of the two equal functions'),
('00999fe0','_Rb_tree(const less<char>&, const allocator<char>&) -- an empty tree',56,'s','','template %s::_Rb_tree(const std::less<char>&, const std::allocator<char>&);\n'%SE,''),
('0099a0b0','set() -- an empty set',54,'s','','namespace {   // Fidelity: scaffolding, not retail (makes the compiler write the inline constructor out of line; never called)\nstd::set<char>* ConstructSet(void* p) { return new (p) std::set<char>; }\nstd::set<char>* (*ReferenceConstructSet())(void*) { return &ConstructSet; }\n}\n',''),
('0099a140','_M_copy(_Rb_tree_node<char>* x, _Rb_tree_node<char>* p) -- copies a subtree',169,'s','#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY\n','template std::_Rb_tree_node<char>* %s::_M_copy(std::_Rb_tree_node<char>* x, std::_Rb_tree_node<char>* p);\n'%SE,'called by operator= 0x0099A1F0'),
('0099a1f0','operator=(const _Rb_tree& other) -- replaces the content by a copy',178,'s','#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY\n','template %s& %s::operator=(const %s& other);\n'%(SE,SE,SE),'called at 0x00999968, where 0x013BCA04 is the target'),
('009d8460','_M_erase(_Rb_tree_node<value_type>* x) -- destroys and frees a subtree without rebalancing',59,'m','','template void %s::_M_erase(std::_Rb_tree_node<TProfilingMap::value_type>* x);\n'%ME,''),
('009d84a0','clear() -- frees all nodes and resets the header',51,'m','','template void %s::clear();\n'%ME,''),
('009d84e0','~_Rb_tree() -- frees all nodes, then the header node',66,'m','','template %s::~_Rb_tree();\n'%ME,'')]
if __name__=='__main__':
    LEAF=dict(l.split(None,1) for l in open(os.environ['KEEP']+'/STATICS_1/k1_leaf.txt')) if os.path.exists(os.environ['KEEP']+'/STATICS_1/k1_leaf.txt') else {}
    for a,w,n,k,sw,ins,note in T:
        fresh(a); t,nl=rd(path(a)); cont='std::set<char>' if k=='s' else 'std::map<long, NProfileTimer::CProfilingInfo>'
        wr(path(a),'// %s: %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.\n// Name: STLport 4.6; %s.\n%s// Model: the shared stlport/fable_map.h; the explicit instantiation makes the compiler write this one member.\n'%(cont,w,LEAF.get(a,'?').strip(),a.upper(),n,WS if k=='s' else WM,'// Evidence: %s.\n'%note if note else '')+(HS%sw if k=='s' else HM)+ins,nl)
