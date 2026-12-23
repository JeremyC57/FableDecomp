# group P6: rows of 00CD2xxx-00CD3xxx, _M_clear, _Destroy: the STLport member itself, instantiated from the shared stlport headers
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];o=[]
def body(a,new):
    t=open(I[a],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n');L=t.split('\n');i=next(k for k,l in enumerate(L) if l.strip() and not l.startswith('//'))
    o.append(dict(file=rel(a),row=a,old='\n'.join(L[i:]),new=new,count=1))
PS='#pragma optimize("s", on)\n'
STR='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n'
EN='enum EScriptActiveStatus { };                         // PDB enum: only its size is needed here\n'
TH='class CScriptGameResourceObjectScriptedThingBase { public:   // vtable 0x0127094C, 0x10 bytes\n    CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& other);\n    virtual ~CScriptGameResourceObjectScriptedThingBase();    // 0x007E74D0\n    unsigned char _body[0xc];\n};\n'
MP='#include "stlport/fable_map.h"\n'
def fam(k,v,enum):
    P='pair<%s const, %s>'%(k,v);A='allocator<%s >'%P;return P,A,'%s, %s, _Select1st<%s >, less<%s>, %s '%(k,P,P,k,A)
for base,tree,mp,k,v,pre,odd in(('00cd283c','00cd2d37','00cd3640','CCharString','EScriptActiveStatus',STR+EN,''),('00cd2860','00cd2d61','00cd365e','int','CCharString',STR,'#pragma optimize("y", off)\n')):
    P,A,T=fam(k,v,1)
    body(base,PS+pre+MP+'namespace std {\ntemplate _Rb_tree_base<%s, %s >::_Rb_tree_base(const %s&);\n}\n'%(P,A,A))
    body(tree,PS+pre+MP+'namespace std {\ntemplate _Rb_tree<%s>::_Rb_tree(const less<%s>&, const %s&);\n}\n'%(T,k,A))
    body(mp,PS+odd+'#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n'+pre+MP+'\ntemplate std::map<%s, %s>::map();\n'%(k,v)+('#pragma optimize("y", on)\n' if odd else ''))
P,A,T=fam('CCharString','EScriptActiveStatus',1);O='CScriptGameResourceObjectScriptedThingBase';P2,A2,T2=fam('CCharString',O,0)
body('00cd2c3a',PS+STR+EN+MP+'namespace std {\ntemplate _Rb_tree<%s>::_Link_type _Rb_tree<%s>::_M_create_node(const %s&);\n}\n'%(T,T,P))
body('00cd3604',PS+STR+TH+MP+'namespace std {\ntemplate _Rb_tree<%s>::_Link_type _Rb_tree<%s>::_M_create_node(const %s&);\n}\n'%(T2,T2,P2))
body('00cd237a',PS+STR+EN+MP+'\ntemplate std::pair<const CCharString, EScriptActiveStatus>::pair(const std::pair<const CCharString, EScriptActiveStatus>&);\n')
body('00cd27b4',STR+TH+MP+'''
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the implicit destructor
typedef std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> Emitted;
void EmitDestructor(Emitted* object) { object->Emitted::~Emitted(); }
}
''')
M='std::map<CCharString, %s>'%O
body('00cd2790',PS+STR+TH+MP+'\ntemplate %s::iterator %s::begin();\n'%(M,M))
body('00cd3187',PS+STR+'#define FABLE_RETAIL_STLP_TREE_MFIND_DECL\n#define FABLE_RETAIL_STLP_TREE_CONSTFIND\n'+TH+MP+'\ntemplate %s::iterator %s::find(const CCharString&);\n'%(M,M))
body('00cdbf70','#define FABLE_RETAIL_STLP_MAP\n#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY\n'+STR+TH+MP+'\ntemplate %s::map();\n'%M)
for a,c,n in(('00d34e80','CFireHeartPatternDef','0x34'),('00e54c10','CConversation','0x5c'),('00f27d10','CHeroSoulsWaveDef','0x38'),('00f2d1c0','CFeatDef','0x64')):
    body(a,'#include "stlport/fable_containers.h"\nclass %s { public:                      // only the size and the virtual destructor matter here\n    virtual ~%s();\n    unsigned char _body[%s - 4];\n};\n\ntemplate void std::vector<%s, std::allocator<%s> >::_M_clear();\n'%(c,c,n,c,c))
for a,c,n in(('00cdb790','CConversation','0x5c'),('00cdb7c0','CFireHeartPatternDef','0x34'),('00cdb7f0','CArenaRoundDef','0x38')):
    body(a,'#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE\n#include "stlport/fable_containers.h"\nclass %s { public:                      // only the size and the virtual destructor matter here\n    virtual ~%s();\n    unsigned char _body[%s - 4];\n};\n\ntemplate void __fastcall std::_Destroy<%s*>(%s*, %s*);\n'%(c,c,n,c,c,c))
with open(ME+'/edits/P6.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
