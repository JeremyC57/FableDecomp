"""gen_hdr.py : group Q = the rows of P6/P8 again with the shared headers in place of the local stand-ins (rule: shared headers first). prove.py Q decides; merge_hdr.py takes the proven ones over."""
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];o=[];leaf={}
old={}
for g in('P6','P8'):
    for l in open(ME+'/edits/%s.jsonl'%g):
        e=json.loads(l);old.setdefault(e['row'],[]).append(e)
def body(a,new):
    t=open(I[a],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n');L=t.split('\n');i=next(k for k,l in enumerate(L) if l.strip() and not l.startswith('//'))
    o.append(dict(file=rel(a),row=a,old='\n'.join(L[i:]),new=new,count=1));o.extend(e for e in old[a] if e.get('leaf'))
def cur(a):return next(e['new'] for e in old[a] if not e.get('leaf'))
DEF='#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "rebuild_abi.h"\n#include "stlport/fable_containers.h"\n'
for a,c in(('00d34e80','CFireHeartPatternDef'),('00e54c10','CConversation'),('00f27d10','CHeroSoulsWaveDef'),('00f2d1c0','CFeatDef')):
    body(a,DEF+'#include "engine/%s.h"\n\ntemplate void std::vector<%s >::_M_clear();\n'%(c,c))
for a,c in(('00cdb790','CConversation'),('00cdb7c0','CFireHeartPatternDef'),('00cdb7f0','CArenaRoundDef')):
    body(a,'#define FABLE_RETAIL_STLP_DESTROY_RANGE_NOINLINE\n'+DEF+'#include "engine/%s.h"\n\ntemplate void __fastcall std::_Destroy<%s*>(%s*, %s*);\n'%(c,c,c,c))
TH=re.compile(r'class CScriptGameResourceObjectScriptedThingBase \{ public:[^\n]*\n(?:.*\n)*?\};\n')
THN='#define FABLE_RETAIL_NSCRIPT\n#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR\n#include "fable_compiler.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptThing.h"\n#include "engine/CScriptGameResourceObjectScriptedThingBase.h"\n'
for a in('00cd2790','00cd3187','00cd3604','00cdbf70'):
    n,k=TH.subn(lambda m:THN,cur(a));assert k==1,a;body(a,n)
body('00cd3ef0','#define FABLE_RETAIL_CSCRIPTDEFINITIONMANAGER_PCLASS\n#include "engine/CCountedPointer.h"\n#include "engine/CScriptDefinitionManager.h"\n\nCScriptDefinitionManager& CScriptDefinitionManager::Get() { return *PClass.Data; }\n')
ESB='class CCPPointerInfo;\n#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_NSCRIPT\n#include "engine/CScriptThing.h"\n#include "engine/CEntityScriptBase.h"                   // ~CEntityScriptBase 0x00F35B40\n'
for a in('00ea5130','00ecca10'):
    for e in old[a]:
        if 'class CEntityScriptBase { public: virtual' in e['new']:
            n,k=re.subn(r'class CEntityScriptBase \{ public: virtual[^\n]*\n?',lambda m:ESB,e['new']);assert k==1;e=dict(e,new=n)
        o.append(e)
body('00f25cb0','#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL\n#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE\n#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR\n#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n#include "engine/CArenaWaveDef.h"\n\ninline CArenaWaveDef::CArenaWaveDef() { }\n\nCArenaWaveDef* MakeDef_00f25cb0() { return new CArenaWaveDef; }   // makes this file emit the scalar deleting destructor\n')
for a,c,x in(('00f28100','CArenaWaveDef','#define FABLE_RETAIL_PASS22_CPSCLIGHT_DATABASE_SERIALISE\n'),('00f34c50','CArenaRoundDef',''),('00f35450','CHeroSoulsRoundDef','')):
    body(a,'#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY\n'+x+DEF+'#include "engine/%s.h"\n\ntemplate void std::vector<%s >::resize(unsigned int, const %s&);\n'%(c,c,c))
open(ME+'/edits/Q.jsonl','w').write(''.join(json.dumps(e)+'\n' for e in o))
for g in('P6','P8'):pass
json.dump(json.load(open(ME+'/tmp/P8.names.json')),open(ME+'/tmp/Q.names.json','w'));print(len(o))
