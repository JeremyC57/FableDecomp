import os,sys; sys.path.insert(0,os.environ['KEEP']+'/used2'); from trial import *
S1['0053cef6']=next(n for n in OWN('0053cef6') if n.startswith('?_M_insert_overflow@')); t=R('0053cef6')
t2=rep(t,('    _Rb_tree(const _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>& __x);   // 0x0053CB9B\n',''),('typedef pair<const _Key, _Tp> value_type;\n','typedef pair<const _Key, _Tp> value_type;\n    map(const map<_Key, _Tp, _Compare, _Alloc>& __x);    // 0x0053CB9B\n'))
go('0053cef6',t2,'map(const map&) declared'); k=H(S1['0053cef6'])
h='#pragma optimize("s", on)\n%s#include "fable_compiler.h"\n#include "engine/NUISystem_CUIState.h"\n#include "stlport/fable_map.h"\n#include "stlport/fable_containers.h"\ntypedef std::map<unsigned long, NUISystem::CUIState> StateMap;\ntemplate void std::vector<StateMap>::_M_insert_overflow(StateMap*, const StateMap&, const std::__false_type&, unsigned int, bool);\n'
tr='#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_BODY\n#define FABLE_RETAIL_STLP_TREE_COPY_CTOR_SMINMAX\n#define FABLE_RETAIL_STLP_MAP_COPY_CTOR_BODY\n'
go('0053cef6',h%tr,'whole shared STLport')
go('0053cef6','#pragma optimize("y", off)\n'+h%tr,'whole shared STLport, y off')
