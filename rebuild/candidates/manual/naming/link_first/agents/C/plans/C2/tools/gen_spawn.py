# group P3: row-local CSpawnedFunc0<T> / CSpawnedFunc1<..> -> engine/CSpawnedFunc.h / CSpawnedFunc1.h; 00e1cac0's own class; CTestTheInventoryScript in NScript
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];D=inp();o=[];M=[]
def E(a,old,new,c=1):o.append(dict(file=rel(a),row=a,old=old,new=new,count=c))
def R(a,pat,new,c=1):o.append({'file':rel(a),'row':a,'re':pat,'new':new,'count':c})
calls=collections.OrderedDict()
rows=['00d3ad60','00e39540','00e76920','00e7f030','00eeed20','00eeea90']
for a in rows:
    R(a,r'template <class T> struct CSpawnedFunc0 : CSpawnedFuncBase \{[^\n]*\n(?:    [^\n]*\n)+\};\n','#include "engine/CSpawnedFunc.h"                         // vtable per instantiation; ctor inline, slot 4 SuspendableProcess\n')
    R(a,r'new CSpawnedFunc0<','new CSpawnedFunc<')
a='00eeed20'
E(a,'struct CTestTheInventoryScript : CScriptBase {\n','namespace NScript {\nclass CTestTheInventoryScript : public CScriptBase {\npublic:\n')
E(a,'''                       CCharString("", -1));
}''','''                       CCharString("", -1));
}
}   // namespace NScript''')
a='00e1c580'
R(a,r'template <class T, class A> struct CSpawnedFunc1 : CSpawnedFuncBase \{\n(?:    [^\n]*\n)+\};\n','#include "engine/CSpawnedFunc1.h"                        // vtable per instantiation; ctor inline, slot 4 SuspendableProcess\n')
E(a,'new CSpawnedFunc1<CQ_WizardBattleScript, CScriptThing>(','new CSpawnedFunc1<CQ_WizardBattleScript, CScriptThing&>(')
a='00e1cac0'
t=open(I[a]).read();k=t.index('#include "rebuild_abi.h"')
E(a,t[k:],'''#include "fable_string.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CSpawnedFunc1.h"
namespace NScript {
class CQ_WizardBattleScript : public CScriptBase { };
}

template void CSpawnedFunc1<NScript::CQ_WizardBattleScript, CScriptThing&>::SuspendableProcess();
''')
WZ='?SuspendableProcess@?$CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@AAVCScriptThing@@@@UAEXXZ'
sf=[('00e1cac0',WZ),('00eeed20',D[139]['used'])];hand=[]
for a,s in sf:M.append((a,own(a),s))
for i in(65,66,98,99,107,108,114,115,134,135,136,137,138,91,90):
    d=D[i];t=WZ if i==90 else d['landed'];calls.setdefault((d['addr'],t),[]).extend(d['rows'].split());M.append(('-',d['used'],t))
B=bindings()
for a,(x,y) in {'00d3ad60':('CSpawnedFunc0@VCQ_FireHeartScript@NScript@@',)*2,'00e39540':('CSpawnedFunc0@VCV_AssassinAttacksScript@NScript@@',)*2,'00e76920':('CSpawnedFunc0@VCV_ExposeMayorScript@NScript@@',)*2,
  '00e7f030':('CSpawnedFunc0@VCV_FishingCompetitionScript@NScript@@',)*2,'00eeed20':('CSpawnedFunc0@UCTestTheInventoryScript@@','CSpawnedFunc0@VCTestTheInventoryScript@NScript@@'),'00eeea90':('CSpawnedFunc0@VCTestTheInventoryScript@NScript@@',)*2,
  '00e1c580':('CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@VCScriptThing@@','CSpawnedFunc1@VCQ_WizardBattleScript@NScript@@AAVCScriptThing@@')}.items():
    old='??_7?$%s@@6B@'%x;new='??_7?$%s@@6B@'%y.replace('CSpawnedFunc0','CSpawnedFunc');v=B.get(old,set());print(a,old,v,'->',new,B.get(new))
    M.append(('-',old,new))
    for q in sorted(v):hand.append((a,old,new,q))
kit('P3',sf,[(t,s,r) for (t,s),r in calls.items()],hand)
json.dump(M,open(ME+'/tmp/P3.names.json','w'))
with open(ME+'/edits/P3.jsonl','w') as f:
    for e in o:f.write(json.dumps(e)+'\n')
