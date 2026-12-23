# group P7: the row's CCutsceneCastMap stand-in -> std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> of stlport/fable_map.h
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];o=[]
def T(a):return open(I[a],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
HD='''// map<CCharString, CScriptGameResourceObjectScriptedThingBase>: the shared STLport map (operator[] 0x00CD3D2E and _Rb_tree::_M_erase 0x00CD344A stay out of line)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
%s#include "stlport/fable_map.h"
'''
DD='#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n';SZ='#define FABLE_RETAIL_CAST_TREE_CLEAR_SIZE_PASS33                // the copy of clear() here equals 0x00CD3699\n';FI='#define FABLE_RETAIL_STLP_MAP_FORCEINLINE_DTOR\n'+SZ
X={'00e12f20':SZ,'00e1cd40':SZ,'00e292c0':SZ,'00f01480':FI,'00f02210':FI,'00f0bb10':FI,'00ddd030':'#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE\n'+DD}
RAW='typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> TCastMap;'
for a in X:
    b=re.search(r'^struct CCutsceneCastMap[^\n]*\{[^\n]*\n(?:.*\n)*?\};',T(a),re.M).group(0)
    o.append(dict(file=rel(a),row=a,old=b,new=HD%X[a]+(RAW if a=='00ddd030' else 'typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> CCutsceneCastMap;'),count=1))
o.append({'file':rel('00e292c0'),'row':'00e292c0','re':r'^int __cdecl rand\(\);','new':'extern "C" int __cdecl rand();','count':1})
a='00ddd030'
o.append(dict(file=rel(a),row=a,old='        CCutsceneCastMap cast;\n        cast.Construct();\n',new='        void* castStorage[3];                          // the map is built and destroyed by explicit calls in this row\n        TCastMap& cast = *(TCastMap*)castStorage;\n        cast.TCastMap::map();                          // 0x00CDBF70\n',count=1))
o.append(dict(file=rel(a),row=a,old='cast.Destroy();',new='cast.~TCastMap();',count=3))
with open(ME+'/edits/P7.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
